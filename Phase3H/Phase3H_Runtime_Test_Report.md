# Phase3H — Runtime Test Report

- 日期：2026-12-25
- 阶段判定：**FAIL / 未完成（无 Phase3H 新运行验证）**
- 环境：ProjectA UE5.9 编辑器，最终以 `-unattended` 重启（pid 17084，log `_analysis/phase3h_projecta_restart.log`）；当前无 PIE。
- 重要：Phase3H 官方完整 AnimGraph/StateMachine/BlendStack 迁移被事务校验拒绝，**没有可运行的 Phase3H 图可测**。因此本报告没有用 Phase3G 的结果冒充 Phase3H 的 StateMachine/BlendStack 结果。

## 1. 本轮实际执行的验证

| 行为 | 结果 |
|---|---|
| 读取官方 `SandboxCharacter_CMC_ABP` 整资产 DSL（40,297 字符、324 行、含 AnimGraph/State Controller/MotionMatching 内部 BlendStack/BlendStack_3） | 完成（Evidence `phase3h_official_whole.dsl`、read JSON） |
| 抽取官方 `self.*` 依赖 | 22 个中 16 个 C++ 父类已有，6 个缺失 + LocomotionSetup 缺失 |
| 官方整图 `Write` 到现有 ABP（未加变量） | 事务拒绝：BlendStackInputs/LocomotionSetup 绑定不存在 |
| 在内存中补 BlendStackInputs 等成员变量后重写 | 事务拒绝：MovementMode pin NewEnumerator4/5 在 EHyperMMMovementMode 无效；IsAnimationAlmostComplete、NotifyTransition_Re-Transition 等缺失 |
| 最终 ABP 处理 | 从 Phase3H 备份恢复，SHA256 与 Phase3G 备份一致（4FBBC8…9E383）；新增临时变量未保存 |
| Phase3H 新 PIE | **未执行**（无成功迁移图；不产生虚假运行结果） |

## 2. 要求的 Phase3H 测试矩阵

以下要求的状态在本轮都无法归因于新官方 StateMachine/BlendStack（图未迁移）：

| 要求测试 | Phase3H 状态 |
|---|---|
| Idle / Walk / Walk Start / Stop / Run / Run Start / Stop / Sprint / Sprint Start / Stop / Walk↔Run / Run↔Sprint / Pivot / Direction Change / Jump / Fall / Land | **NOT TESTED under Phase3H**（仅 Phase3G 的最小图结果仍成立，见 Phase3G 报告/证据） |
| TurnInPlace（ControlRotation 数据路径恢复后） | **NOT VERIFIED**；ControlRotation 未更新，官方数据更新未恢复；仍需标记 |
| 当前 StateMachine State / BlendStack 状态 / LocomotionSetup | **NO DATA**（官方 State Controller/BlendStack 未应用；当前 ABP 无 StateMachine） |
| Steering / OrientationWarping | **NOT TESTED / 未实现**（官方 MotionMatching 内部 BlendStack/Warp 未恢复） |
| 官方完整 StateMachine + BlendStack 实际运行 | **FAIL/NOT TESTED**（官方整图未应用，无运行） |
| ACF CMC 唯一/无 Mover/无双 Mesh/无 Retarget | 仍然成立：本轮未改 Character/CMC/Mesh/Skeleton/C++/Mover；最终恢复后资产同 Phase3G 备份 |

## 3. 仍有效的 Phase3G 结果（不是 Phase3H 验收）

Phase3G 已通过验证并保留：
- `ABP_HyperUEFN_Player` 父类仍 `HyperMotionMatchingAnimInstance`，91 骨 Skeleton；Phase3G 4 节点最小图 + 项目副本 Dense CHT(retarget context) + fallback=[]。
- Phase3G 最终 PIE 220 采样：Idle→Stand_Idles、Walk_Starts→Walk_Loops、Run_Loops、Sprint_Starts→Sprint_Loops、Run_Stops、Jumps→Idle_Lands_Light→Stand_Idles；Trajectory 46/46，LogChooser Error 0，no trajectory 0；未见 Mover/双 Mesh/第二 CMC。
- 这些是 Phase3G 的验证，不覆盖 Phase3H 的官方 StateMachine/BlendStack/Steering/Warping 要求；TurnInPlace 依然 NOT VERIFIED。

## 4. 未完成事项 / 下一步

1. 解决官方 StateMachine 的枚举值域冲突（等价映射计划或经授权改 C++；本阶段禁止改 C++）。
2. 恢复官方 EventGraph/函数/事件（BlendStackInputs 字段更新、LocomotionSetup 计算、ControlRotation、DesiredFacing、NotifyTransition 系列、IsAnimationAlmostComplete、Get_DynamicPlayRate、NoValidAnim），并迁移 State Controller 过渡规则与 BlendStack 内部图（OrientationWarping/Steering/ResetRootTransform）。
3. 完成后再在 ACF 角色上执行 Phase3H 全状态 PIE 矩阵（自动 AddMovementInput 可；明确不是真实键鼠），记录每个状态的实际 DB/Anim/State/BlendStack/Trajectory/PoseHistory/ControlRotation。
4. 当前不要宣称 Phase3H PASS；最终整体集成未完成。

## 5. 证据

`Evidence/`：`phase3h_official_whole.dsl`、`phase3h_official_whole_read.json`、`phase3h_ours_whole.dsl`、`phase3h_ours_whole_read.json`、`phase3h_try_official_write.out`、`phase3h_compile_official_attempt.out`、`phase3h_add_vars_try_write.out`、`phase3h_read_whole_dsl.out`、`phase3h_official_deps.out`、`Phase3H_ABP_Restore_Verification.txt`。以及 `Phase3H_Asset_Change_Log.csv`。
