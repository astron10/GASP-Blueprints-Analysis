# Phase3H-R3 — Rotation / OrientationIntent 数据流

- JSON：`Evidence/Rotation_DataFlow.json`。来源全部是已导出官方函数节点；“未找到赋值”按 UNRESOLVED。

## 已验证（VERIFIED）

1. **OrientationIntent** = `SandboxCharacter_CMC`: `Get_PropertiesForAnimation` 的返回字段，其真实节点值为 `self.K2_GetActorRotation()`（Actor Transform/Rotation）。见 `Evidence/phase3hr3_cmc_Get_PropertiesForAnimation.dsl`。**不是 ControlRotation**，未发现控制器角度偏移或插值节点在这个 make 表达式中。
2. **AimingRotation** 在同一函数：`IsLocallyControlled ? self.GetControlRotation() : self.GetBaseAimRotation()`。
3. SandboxCharacter_CMC 的 `MovementMode/Stance/RotationMode/Gait` 也由 Get_PropertiesForAnimation 从 CMC/self 提供；官方 RotationMode 由 `bOrientRotationToMovement` 布尔选 enum 值。
4. `Get_DesiredFacing()`（phase3hr2 exports）：UseExperimentalStateMachine=false → TransformerTrajectory sample at +0.5s 的 `.Facing`；true → Quat(ComposeRotators(TargetRotation,(Yaw=-90)))。

## UNRESOLVED

- **ControlRotation 更新位置**：68 个官方导出函数 DSL 中唯一 `ControlRotation` 文本出现在 Debug_ExperimentalStateMachine 的 `Controller.GetControlRotation` 调试画线读取；没有发现赋值。官方 ABP 的 EventGraph 无法导出（12 AnimNotify_Transition unresolved）。因此 ControlRotation 数据来源/更新链 UNRESOLVED，不把 OrientationIntent 等同于 ControlRotation。
- `UseControllerRotationYaw` 等 Character 配置与 OrientToMovement/Strafe 两模式的官方计算方法：未完成源码/资产验证（本轮未改 ACF，也无源码验证）。OrientationIntent=actor rotation 的事实与模式无关；其它分支未验证。
- 结论：官方 Player/Character 侧可确认 Action Rotation → CharacterProperties.OrientationIntent；ControlRotation 只作为 AimingRotation 的 locally-controlled 来源出现，但 AnimBP 的 ControlRotation 自身赋值/与 TargetRotation 的关系未证实。
