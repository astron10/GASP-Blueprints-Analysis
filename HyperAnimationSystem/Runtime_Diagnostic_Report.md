# Hyper Animation System — 运行时诊断总报告

> 生成时间：2026-12-24 10:15（本地，UTC+8）｜引擎：UE 5.9.0-61469031+++UE5+Release-5.9
> 会话：MCP 连接的运行中编辑器（UnrealEditor pid 55056，D3D12 SM6 真实 RHI）

---

## 1. 测试环境（全部实测）

| 项 | 值 |
|---|---|
| 测试地图 | `/Game/HyperAnimation/MMRuntimeTest_Character`（通过 `LevelToolset.LoadLevel` 打开；打开前确认 `/Game/Maps/Level0` 无未保存修改） |
| 角色 | `HyperCharacter_0`（标签 MMRuntimeTest_HyperCharacter，`/Script/HyperCombatFramework.HyperCharacter`，网格 SKM_UEFN_Mannequin，组件含 HyperCharacterMovementComponent + HyperMotionMatchingComponent + MotionWarpingComponent 等） |
| AnimBP | `/Game/HyperAnimation/HyperMM_AnimBP_UEFN_Test`（PIE 中实例 `HyperMM_AnimBP_UEFN_Test_C_0`，父类 `UHyperMotionMatchingAnimInstance`） |
| RHI | **D3D12 / SM6（真实 RHI）**，PIE 视口模式（`bSimulate=false`），非 `-nullrhi`（日志证据：`LogRHI: Using Default RHI: D3D12`） |
| 驱动方式 | Editor Python：`PlayerController0.possess(HyperCharacter_0)` + 每编辑器 tick `Pawn.AddMovementInput`（标准 CMC 输入路径）；数据以 `HyperCharacter.get_hyper_anim_instance()` 只读轮询（约 0.25s）采集 |

## 2. 实际完成的动作测试

| 阶段 | 时长 | 动作 | 结果 |
|---|---|---|---|
| A2_idle | 2.5s | 静止 | Speed2D=0，state=IDLE，轨迹 46 点，db 选中 ✅ |
| B_forward | 5.0s | 起步 + 持续前进（Run 全输入） | 0→500 uu/s（~1s 内加速完成，maxAccel=2048），位移 2440.6 uu ✅ |
| C_turn_right | 2.5s | 改变方向（向右） | OrientToMovement 生效：yaw 73°→167° 扫转，速度保持 500，轨迹预测弯曲提前于朝向 ✅ |
| D_stop | 3.0s | 停止移动 | CMC 制动至 0，静止 ✅ |
| E_full_dump | 2.0s | 移动中完整导出轨迹 | 46 采样点全量（位置+朝向+时间）落盘 ✅ |

## 3. 日志覆盖的函数

- `UHyperMotionMatchingAnimInstance::NativeThreadSafeUpdateAnimation` 及其更新链：`Update_EssentialValues / Update_States / Update_Trajectory / Update_MovementDirection / Update_TargetRotation / Update_CVarDrivenVariables / Update_Logic`（运行时数据流验证）
- `Update_MotionMatching`（MotionMatching 节点 Update 回调）：**运行时日志确认执行**，`databases=1`
- `Update_MotionMatching_PostSelection`（状态更新后回调）：**运行时日志确认执行**，`valid=true selected=PSD_Dense_Stand_Run_Loops`
- `UHyperMotionMatchingComponent::BeginPlay / TickComponent`（限次日志：CMC=CharMoveComp、Mesh=CharacterMesh0 接线正确）
- `UPoseSearchTrajectoryLibrary::PoseSearchGenerateTransformTrajectory / HandleTransformTrajectoryWorldCollisions / GetTransformTrajectoryVelocity`（UE5.9 API 已在引擎头文件核对存在；轨迹数据逐帧验证）

## 4. 发现的问题（实测，按严重度）

1. **[Bug] `MovementState` 永远停在 IDLE**：以 500 uu/s 移动时 state=IDLE（B/C 阶段全程）。根因（源码只读分析）：`Update_States()` 中 `MovementState = IsMoving() ? Moving : Idle`，而 `IsMoving()` 返回 `MovementState == Moving` —— 自引用导致 Idle→Moving 迁移死锁。连带 `Update_MovementDirection()` 因 `!IsMoving()` 提前返回，`MovementDirection` 恒为 FRONT（转向期间实测 dir=FRONT）。
2. **[观察] `Gait` 移动中保持 WALK**：组件未收到 sprint/walk 输入事件，AnimInstance 每帧从 `MotionComp->GetGait()` 复制（组件 Tick 日志 gait=0）。
3. **[引擎错误，非 HyperMM] 同目录两个未使用数据库构建失败**：`PSD_SM_LocoLoops`、`PSD_SM_LocoTransitions` → `BuildIndex Failed because of invalid Schema`（LogPoseSearch Error）。`PSD_Dense_Stand_Run_Loops` 从缓存构建成功，运行不受影响。
4. **[未观察到] 无 `PoseHistory has no trajectory` 警告**：整个 PIE 会话 collector 每帧收到 46 点非空轨迹。

## 5. C++ 修改披露（重要）

- 本会话曾按原任务的"可添加临时限次日志"条款对 `HyperMotionMatchingAnimInstance.cpp`、`HyperMotionMatchingComponent.cpp` 追加过诊断代码（CVar `hyper.MMDiag.*` 门控、限次 UE_LOG）。
- **Live Coding 编译两次均失败**（LiveCodingConsole 中 patch 创建后无编译输出；错误未落盘），**编辑器始终运行原始二进制，修改从未生效**。
- 随后按用户新指令（不得修改任何 C++/蓝图代码）**全部回滚**：两文件已从备份恢复，SHA-256 与修改前备份及 `02_CPP` 文档快照逐字节一致（`HyperMotionMatchingAnimInstance.cpp` 17071B / `HyperMotionMatchingComponent.cpp` 31972B）。回滚在所有运行时采集**之前**完成。
- 备份与恢复记录：`Docs/HyperAnimationSystem/_CodeBackup_20261224/*.bak`。
- **最终代码状态 = 原始代码（未修改）**；本报告中的所有运行时数据均来自原始二进制 + 只读轮询。
- 环境备注（非项目代码）：为恢复 unreal MCP 连接，曾在 DSH profile 的 `cordis.patch.yml` 中为 `mcp-server-unreal` 行追加 `startupTimeoutMs: 60000`（触发该行重连；备份于同目录 `.bak-20261224`）。

## 6. 无法读取的数据（如实标注）

| 项 | 原因 |
|---|---|
| `SearchCost` | C++ 从未写入该属性，全程 0.0（unavailable，未伪造） |
| FMemberReference / FAnimNodeFunctionRef 序列化字段精确值 | Editor Python 反射保护（folded/protected）；以 uasset 名称表 + 运行时回调日志替代确认 |
| PropertyAccess 绑定内部路径字符串 | PropertyAccess 编译库内部数据；以运行时数据流确认绑定有效 |
| PSD 数据库内部 Schema 细节 | 未做数据库内部结构导出 |
| `MovementDirection` / `ShouldTurnInPlace` / `IsStarting` / `IsPivoting` 等依赖 MovementState 的派生状态的有效值 | 因 §4.1 的 Bug，这些状态在移动时不可信（Bug 本身即发现之一） |

## 7. 交付文件

| 文件 | 说明 |
|---|---|
| `Docs/HyperAnimationSystem/03_RuntimeLogs/MotionMatching_Runtime.log` | 调用链与 API 验证、既有日志证据、185 条运行时快照（4 阶段）、发现清单 |
| `Docs/HyperAnimationSystem/03_RuntimeLogs/Trajectory_Runtime.log` | 轨迹实现与 API 参数、分阶段轨迹快照、46 采样点全量转储、轨迹发现清单 |
| `Docs/HyperAnimationSystem/04_AnimBP/HyperMM_AnimBP_UEFN_Test.md` | AnimBP 完整结构（图/节点/绑定/ClassDefaults/数据库/功能核查/受限项） |
| `Docs/HyperAnimationSystem/_CodeBackup_20261224/` | C++ 修改前备份（回滚凭证） |
| `Docs/HyperAnimationSystem/03_RuntimeLogs/_raw_collect.jsonl` | 原始采集数据（186 条 + 全量转储，支撑上述日志的原始证据） |

**未修改任何 C++ / 蓝图 / 动画资产；未保存关卡；PIE 已停止。**
