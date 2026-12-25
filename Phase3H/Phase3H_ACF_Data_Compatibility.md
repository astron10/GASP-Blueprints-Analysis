# Phase3H — ACF ↔ 官方 GASP 数据兼容性检查

- 日期：2026-12-25
- 结论：**Phase3G 的根 Chooser 四字段仍可用**；官方完整 StateMachine/BlendStack 还依赖一批当前父类/最小 ABP 没有的函数、事件与枚举值，导致完整图无法原样迁移。未改 C++ 父类/ACF Runtime/Skeleton/Mesh。

## 1. 官方整图 self.* 依赖与当前父类对比

从官方整资产 DSL 抽取到 22 个 `self.*` 属性/函数：

**当前 C++ 父类已有（16）**：
`CurrentDatabaseTags, EnableSteering, Gait, Gait_LastFrame, Get_DesiredFacing, IsMoving, IsPivoting, LastNonZeroVelocity, MovementDirection, MovementDirectionLastFrame, MovementMode, ShouldTurnInPlace, Stance, Stance_LastFrame, TargetRotation, TargetRotationOnTransitionStart`

**当前 `UHyperMotionMatchingAnimInstance` 头文件中没有（6）**：
`BlendStackInputs, Get_DynamicPlayRate, IsAnimationAlmostComplete, NotifyTransition_Re, NotifyTransition_ToLoop, NoValidAnim`

此外官方图通过 PropertyAccess 使用 `LocomotionSetup`（BlendListByInt ActiveChildIndex），当前父类头文件中亦不存在。

## 2. 缺口的实际表现（来自事务写失败日志）

| 缺口 | 官方用法 | 当前结果 |
|---|---|---|
| MovementMode 枚举值域 | 官方 StateMachine Transition pin：`NewEnumerator4`（Grounded→Conduit）、`NewEnumerator5`（In Air→Transition to In Air）等 | 当前 C++ 父类为 `EHyperMMMovementMode`（当前只有 OnGround/InAir/None 对应值）；DSL 写入被 `pin-value-rejected` 拒绝。不能在 Phase3H 改 C++ 父类 |
| `IsAnimationAlmostComplete` | Idle Break→Idle Loop、Transition to Idle→Idle Loop、Transition to In Air→In Air Loop、Transition to Locomotion→Locomotion Loop 的规则 | 当前 ABP/父类没有该函数；DSL `node-create-failed` |
| `NotifyTransition_Re-Transition` | Re-Enter→Transition to Locomotion 的规则 | 当前继承链没有该函数/事件；DSL `node-create-failed` |
| `NotifyTransition_ToLoop` / `NotifyTransition_Re` / `NoValidAnim` / `BlendStackInputs` / `LocomotionSetup` | 官方 ABP 的 EventGraph 动画通知、StateMachine 过渡、BlendStack 分支 | 不在当前 C++ 父类；Phase3H 仅在内存临时加为变量试写，**EventGraph 更新逻辑没有恢复，且未保存** |
| `Get_DynamicPlayRate` | 官方 state/blendstack 输出（规则/图） | 当前父类头文件没有；未实现 |
| `ControlRotation` | TurnInPlace/AimOffset 等官方 AnimBP 更新逻辑 | Phase3G 已证实当前最小图/测试中恒为 0；Phase3H 没有恢复官方数据更新路径，仍 NOT VERIFIED |

## 3. 已保留有效的映射

Phase3G 已验证、并继续保留的根 Chooser 字段：
- `MovementMode`（C++ Update_States 从 ACF CMC isFalling/isMovingOnGround 更新）
- `Stance`（CharacterOwner->bIsCrouched）
- `MovementState`（IsMoving() based on Velocity + trajectory）
- `Gait`（MotionComp->GetGait() / ACF CMC）
- `Trajectory`（Update_Trajectory 生成）
- `Pose History`（PoseHistoryCollector 节点 + tag=PoseHistory）
- 项目副本 `CHT_PoseSearchDatabases_Dense_HyperUEFN` 与 `fallback_databases=[]`
- `Update_MotionMatching` / `Update_MotionMatching_PostSelection`

这些是 Phase3G 有效成果；Phase3H 没有覆盖它们。

## 4. 如果要迁移官方 StateMachine 的最小必要工作（尚未做）

1. 先决定枚举适配策略：只能在 Blueprint 等价映射官方状态值到现有 `EHyperMMMovementMode` 值，或经用户另行授权后改 C++ 枚举（本阶段禁止改 C++）。
2. 恢复官方 ABP EventGraph/通知函数/变量更新（`IsAnimationAlmostComplete`、`Get_DynamicPlayRate`、`NotifyTransition_*`、`NoValidAnim`、`BlendStackInputs`、`LocomotionSetup`、`ControlRotation` 等），或者提供等价的 Blueprint Function/Event 实现。
3. 再写入官方 State Controller/BlendStack 内部图（含 OrientationWarping/Steering、ResetRootTransform），编译后在 ACF PIE 验证；不能用编译成功替代运行。

**当前 Phase3H 没有完成这些工作；因此不能声称官方完整 Locomotion AnimGraph 已恢复。**
