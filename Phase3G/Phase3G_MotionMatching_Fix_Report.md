# Phase3G — Motion Matching 数据库选择/状态门控修复报告

- 日期：2026-12-25
- 阶段判定：**Phase3G PASS（数据库选择/状态门控修复目标；完成标准 1–12 均满足）**
- 附注：TurnInPlace 主动子项 **NOT VERIFIED**（ControlRotation 未被现有最小 ABP 更新；不属本阶段 12 条完成标准，未修改 C++ 父类）。不是对 Phase3C 全量官方 AnimGraph/BlendStack/PostProcess 完成的声明。
- 证据：`Evidence/`（最终 PIE JSON/Summary/Log、CHT dump、Context 修复日志）。

## 1. 根因

Phase3C 配置为 `bUseStateDrivenFallbackDatabases=False`、`DenseDatabaseChooser=None`、`fallback_databases=18 个官方 UEFN Dense PSD`。现有 C++ `Update_MotionMatching` 在 Chooser 为空时会把 **FallbackDatabases 全部**加入 `SetDatabasesToSearch` 搜索池，因此绕过官方 Gait/State 门控；18 库包含 TurnInPlace/Land/Spin 等，导致 Idle→TurnInPlace、Walk/Run→Walk_Land、Sprint→Land_Run 等错误。

官方 GASP 机制（见 Analysis 报告）：`Update_MotionMatching` 评估 **CHT_PoseSearchDatabases_Dense**，该表有 4 个 enum 列绑定 Context 属性 `MovementMode / Stance / MovementState / Gait`，7 行结果为 NestedChooser（Stand Sprint / InAir / Stand Idles / Stand Runs / Stand Walks / Crouch Moving / Crouch Idle；无 fallback）。它期望 Context Object 类型是 **`SandboxCharacter_CMC_ABP_C`**，不是任意 AnimInstance。

## 2. 实际修改

### 2.1 不改官方原始 CHT；复制并 retarget 根 Context

- 官方原资产：`/Game/Characters/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases_Dense` — **完全未修改**，仍为 `SandboxCharacter_CMC_ABP_C`。
- 新建项目副本：`/Game/HyperAnimation/Animation/CHT_PoseSearchDatabases_Dense_HyperUEFN`（`EditorAssetLibrary.duplicate_asset` 复制官方 Dense，连同 7 个嵌套 Chooser；列/行/输出/嵌套逻辑全部保持原样）。
- 只改副本根 `context_data[0]` 的实际 InstancedStruct：通过 `get_value()` 取得 `FContextObjectTypeClass`，`set_editor_property("Class", ABP_HyperUEFN_Player_C)`，`set_value()`；保存前 `new.modify()`，`save_loaded_asset(new, only_if_is_dirty=False)`。
  - 重要：第一次仅 `save_loaded_asset(new)` 默认 dirty-only 返回 True 但未落盘；重启后 context 回退为 Sandbox。第二次显式 `only_if_is_dirty=False` 后，文件 mtime 更新；重启后 `export_text` 仍为我们的 `ABP_HyperUEFN_Player_C`。
  - 修改后根 context 实测文本：`/Script/Chooser.ContextObjectTypeClass(Class="/Script/Engine.AnimBlueprintGeneratedClass'/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player.ABP_HyperUEFN_Player_C'",Direction=ReadWrite)`。
- 七个嵌套 Chooser 的 `context_data` 均为空（len=0）——继承根 Context；未单独修改它们、未改其列/行/输出。
- 没有修改 Skeleton，没有对 UEFN Mesh/动画执行 Retarget，没有改 C++ 父类，没有启用 Mover/第二 Mesh/CMC。

### 2.2 ABP CDO 从 18 库全量 Fallback 切换为官方 Dense Chooser

`/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player` CDO（Editor Python 设置并 compile/save，重载/重启后确认）：

| 属性 | 修复前 | 修复后 |
|---|---|---|
| `dense_database_chooser` | None | `CHT_PoseSearchDatabases_Dense_HyperUEFN`（项目副本） |
| `bUseDenseDB` | True | True |
| `bUseStateDrivenFallbackDatabases` | False | False |
| `fallback_databases` | 18 个官方 Dense PSD | **[]（空）** |
| parent / target skeleton / AnimGraph 4 节点 | HyperMotionMatchingAnimInstance / SK_UEFN_Mannequin 91骨 / 原链 | **未改** |

- C++ 代码：`Update_MotionMatching` 在 `Chooser != null` 时执行 `EvaluateChooserMulti(this, Chooser, UPoseSearchDatabase::StaticClass())`；本阶段利用现有 Chooser 接口，**没有 C++ 修改，没有重建 AnimBP/角色**。

### 2.3 测试地图清理（只为纯化状态数据，不改动画资产）

`/Game/HyperAnimation/Maps/L_HyperUEFN_CMC_Test` 上轮布置的大型 Cube 与自动直行测试走廊重叠，导致 Sprint 期间从高台落下（falling）被官方 Chooser 正确识别成 Jumps/SprintLands；并一度把 PlayerStart 调 z400 造成开场 falling。本轮只调整地图布局并保存：
- Ramp：(900,0,10) → (1200,1500,10)
- Platform：(1300,0,80) → (1300,2000,80)
- FallPlatform：(500,-600,250) → (500,-2000,250)
- PlayerStart：z=400 → **z=120**（地面走廊清空后恢复正常 spawn，Idle 采样 z=90.1、无 falling）
- 不修改 Mesh/Skeleton/Animation，不执行 Retarget。

## 3. 修复前后数据库/动画对比（最终 220 样本干净 PIE；自动 CMC 输入）

| 状态 | Phase3C（修复前，18库全搜） | Phase3G（修复后，官方 Dense Chooser） |
|---|---|---|
| Idle | `Stand_Turn_045_R/L` / `PSD_Dense_Stand_TurnInPlace` | **9/9 `M_Neutral_Stand_Idle_Loop` / `PSD_Dense_Stand_Idles`**，z=90.1，grounded |
| Walk | 20/21 `Jump_F_Land_Walk_Light_Rfoot` / Walk_Lands_Light | **`M_Neutral_Walk_Start_F_Rfoot` / `PSD_Dense_Stand_Walk_Starts`（21）→ `M_Neutral_Walk_Loop_F` / `PSD_Dense_Stand_Walk_Loops`（7）**；1 个切换帧 Idle |
| Run | 18/19 Land_Walk_Light；短暂 1 次 Transition | **`PSD_Dense_Stand_Run_Loops`（29/29）**，实际 `M_Neutral_Transition_Walk_to_Run_Lfoot`（该库内过渡，Gait=RUN、speed up to 350）；没有 Land_Walk/TurnInPlace |
| Sprint | Land_Run_Light/Land_Walk/Run_Loop_F（受地图坠落污染） | 落地走廊干净后 **`PSD_Dense_Stand_Sprint_Starts`（17）→ `PSD_Dense_Stand_Sprint_Loops`（11）**；Gait=SPRINT 28/29，无 falling、无 Land/Jump 库 |
| Sprint off | (污染) | **`PSD_Dense_Stand_Run_Loops` 18**（Gait RUN 18/20；2 个过渡采样有延迟）；回 Run_Loop_F |
| Stop | TurnInPlace 13/17 / Walk_Land 4 | **`M_Neutral_Run_Stop_F_Lfoot` / `PSD_Dense_Stand_Run_Stops` 21/22** → IDLE；1 个仍 MOVING 的过渡采样在 Run_Loops |
| Jump / Fall | TurnInPlace 16/16 | **`PSD_Dense_Jumps` 12**（`M_Neutral_Jump_F_Start_Stand_Rfoot` 12）→ `PSD_Dense_Stand_Idle_Lands_Light` 5；CMC MOVE_FALLING 12 采样、z 90.1→177.8→90.2；1 个过渡 Sample 仍 Run_Stops |
| Land | TurnInPlace 19/19 | **`PSD_Dense_Stand_Idle_Lands_Light` 15**（`M_Neutral_Jump_F_Land_Stand_Light_Lfoot`）→ **`PSD_Dense_Stand_Idles` 6**（`M_Neutral_Stand_Idle_Loop`）；IDLE 21/21 |
| 方向变化（+右键 3s） | 未测 | Gait WALK→RUN、actor_yaw 随输入变化；DB 序列 **Walk_Starts 9→Run_Starts 2→Run_Loops 3→Run_SpinTransition 8→Run_Loops 3**；实际选 `Walk_Reface_Start_F_R_090` / `Run_Reface_Start_F_R_090/R_180` / `Run_SpinTransition` / `Run_Loop_RL` / `Run_Shuffle_RR_to_RL_Lfoot`，无 Land/Turn 误选 |
| Turn In Place | 未测 | **NOT VERIFIED**：停止后 Control yaw 未变化（control_yaw=0）；Chooser 曾未触发 TurnInPlace；Turn 阶段 20/20 仍 `PSD_Dense_Stand_Idles`/Idle_Loop。原因是 ControlRotation 不由现有 C++ 更新且最小 ABP 无赋值（非 Chooser bug）。 |

- 最终 PIE logs：`LogChooser: Error` **0**；`no trajectory` **0**；所有 220 采样 `traj_samples=46`；PIE error=None，10 个阶段全部完成。
- 最终本次第一次正式 Chooser retarget 之前的直接原表测试错误（保留证据）：`LogChooser: Error: Chooser Table: CHT_PoseSearchDatabases_Dense ContextData entry 0 expects an object of type SandboxCharacter_CMC_ABP_C, but an object of type ABP_HyperUEFN_Player_C was passed in.` → 通过项目副本 context retarget 消除。
- 此前因测试地图几何导致 Sprint 采样 falling/选 Jumps 的数据是环境污染，已通过移动测试几何+恢复 PlayerStart 清理；最终表只采用清理后的 220 样本。

## 4. 完成标准逐项

| # | 标准 | 结果 |
|---|---|---|
| 1 | 官方数据库选择机制恢复/等价适配 | **PASS**：复制官方 Dense CHT，根 Context 改为我们的 ABP；官方原资产未改；No LogChooser errors；C++ 现有 Chooser 路径实际调用 |
| 2 | 不再 18 PSD 无条件全 fallback | **PASS**：fallback_databases=[]；dense_database_chooser=项目副本；实际启用了 Chooser 门控 |
| 3 | Idle/Walk/Run/Sprint 数据库正确 | **PASS**：Stand_Idles / Walk_Starts→Walk_Loops / Run_Loops / Sprint_Starts→Sprint_Loops |
| 4 | Start/Stop 合理对应动画 | **PASS（数据库选择层面）**：Walk_Start、Run transition、Sprint start、Run_Stop_F；Stop 后转 Idle DB；Run 阶段仍主要是库内 Walk_to_Run 过渡，Sprint 主要是 Starts/过渡（同库内有效，不改动画文件） |
| 5 | Jump/Fall/Land 不被 Idle/Walk DB 错误占用 | **PASS**：Jumps 12 → Idle_Lands_Light 5 → Stand_Idles 6；CMC falling 12 采样（Jump 内 Fall） |
| 6 | ACF Gait 与数据库选择一致 | **PASS**：WALK→Walk_Starts/Loops；RUN→Run_Loops；SPRINT→Sprint_Starts/Loops；恢复 RUN 后回 Run_Loops；Idle 时 Gait=WALK 但 MovementState=Idle→Stand_Idles（官方 CHT 根表以 MovementState 路由） |
| 7 | Motion Matching 实际执行 | **PASS**：与 Phase3C 相同实际 MotionMatching/回调/官方 UEFN 选中；有真实选择的 AnimSequence |
| 8 | Trajectory 正常 | **PASS（证据层面）**：220/220 traj_samples=46，无 no-trajectory 警告；未测轨迹坐标连续性的高级指标 |
| 9 | Pose History 正常 | **PASS（功能证据）**：History 节点保持与旧可用 ABP 相同设置；MotionMatching 正常选中；最终 PIE 无相关警告；未独立验证内部计数 |
| 10 | ACF CMC 仍是唯一移动驱动 | **PASS**：未改角色/CMC；实例仍唯一 HyperCharacterMovementComponent；Walk/Run/Sprint 速度 180/350/550 由 ACF CMC 给出 |
| 11 | 不启用 Mover | **PASS**：无 Mover/NetworkPrediction 启用、无 C++/uproject 修改 |
| 12 | 不使用双 Mesh | **PASS**：未改 Mesh；角色仍单一 CharacterMesh0=SKM_UEFN_Mannequin；无 Retarget |

## 5. 未完成/限制（不掩盖）

- **TurnInPlace 主动验证未完成**：现有最小 ABP 无 `ControlRotation` 数据输入；C++ 只读 ControlRotation；即使 `pc.set_control_rotation(...)`，anim.control_rotation 仍 0。Turn 阶段保持 Idle_Loop；未报告 TurnInPlace 已通过。这是后续需补的 Blueprint/AnimGraph 数据接口，不应改 C++ 或 Skeleton 来绕过。
- 官方完整 StateMachine/BlendStack/Inertialization/Warping/PostProcess/Overlay/Moveset 仍未接入（Phase3C 既有缺口，不在本次 Chooser 门控范围）；本阶段 PASS 仅针对 Phase3G 的数据库选择/门控目标与 12 项完成标准。
- 本阶段输入仍是自动 `AddMovementInput`/`SetWantsWalk`/`Sprint`，**不是真实键鼠**，不是 Phase3D 的通过声明；没有视觉/录屏验收。

## 6. 回滚

- 修改前的 ABP 备份：`_backup/Phase3G_20261225_PreWork/ABP_HyperUEFN_Player.PrePhase3G.uasset`（123796 bytes；Phase3C Phase3G 前 18 PSD fallback 版本）。
- 如需回滚 Phase3G Chooser：把 ABP 备份覆盖回 `/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player.uasset`；删除项目副本 `CHT_PoseSearchDatabases_Dense_HyperUEFN.uasset`；地图可从 `_backup/Phase3C-3F_20261225_PreWork` 恢复。
- 官方 `CHT_PoseSearchDatabases_Dense` 和官方 Sandbox ABP 从未修改。
