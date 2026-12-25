# Phase3H-R3 — Trajectory / ACF CMC 兼容性（只读）

- JSON：`Evidence/Trajectory_Input_Map.json`。官方 `Update_Trajectory.dsl` 来自 Phase3H-R2 原始导出；Hyper `HyperMotionMatchingAnimInstance.cpp` `Update_Trajectory` 第189-212行（只读）。
- 官方注释明确：“uses motion model from default character movement component. Custom character movement components may need a custom Generate Trajectory function”；这是官方对风险的自述 VERIFIED。

| 官方轨迹输入 | 官方来源 | ACF CMC 对应 | 当前适配 | 风险/状态 |
|---|---|---|---|---|
| AnimInstance/Owner | GetOwningComponent.GetAnimInstance | Hyper AnimInstance=`this` | Hyper 调用 `PoseSearchGenerateTransformTrajectory(this, ...)` | 已用；直接复用（VERIFIED） |
| TrajectoryGenerationData | Speed2D>0？Moving:Idle | C++ Speed2D 来自 CMC Velocity.Size2D | Hyper `Update_Trajectory` 同逻辑选择 Idle/Moving | 已适配；生成数据已配置（Phase3G 46 samples） |
| DeltaSeconds | GetDeltaSeconds | Hyper LastDeltaSeconds | 传 LastDeltaSeconds | 已适配 |
| previous Trajectory | self.Trajectory | Hyper Trajectory | 同一 C++ 传 Trajectory | 已适配 |
| Controller yaw | self.PreviousDesiredControllerYaw | Hyper PreviousDesiredControllerYaw=C++ ControlRotation.Yaw (updated only when !IsMoving) | Hyper C++ Update_Trajectory 传入 | **ControlRotation 未更新→yaw 0 风险；UNRESOLVED** |
| Speed2D | 官方 Speed2D | Hyper Speed2D | 同源 CMC Velocity | 已适配（Phase3G PIE 180/350/550 实测） |
| 世界碰撞参数 | HandleTransformTrajectoryWorldCollisions(bApplyGravity true, offset .01, max obstacle 150) | Hyper C++ 以 CharacterOwner,this,... TraceTypeQuery1, false,...150 调用 `HandleTransformTrajectoryWorldCollisions` | Phase3G 未报 no-trajectory；46 samples all | 参数略不同（需核对最大障碍/查询通道）；PARTIAL |

- 官方 PoseSearch 库内部直接读取标准 CharacterMovementComponent 的具体属性（Velocity/Acceleration/Gravity/MaxAcceleration/ControllerRotation等）无法从 Blueprint DSL 看见；本轮未读引擎库源码，标记 **NOT_VERIFIED**，未猜测。
- ACF CMC 是否提供等价数据：HyperAnimationSystem C++ 已有适配：`Update_EssentialValues` 读 CharacterOwner/CharacterMovement：Velocity/Acceleration/IsFalling/IsMovingOnGround/旋转/CharacterTransform；`Update_States` 读 ACF CMC/MotionComp->GetGait；Phase3G ACF PIE 实测 Walk/Run/Sprint速度180/350/550、Trajectory 46 样本，所以基本数据可复用（VERIFIED 运行层）。
- 风险：官方使用 CharacterProperties（ActorTransform, Velocity, InputAcceleration, OrientationIntent=ActorRotation, AimingRotation from ControlRotation/GetBaseAimRotation, GroundNormal）而 Hyper 直接 CMC；ACF CMC 的语义/坐标（IsCharacterStrafing, gait 等）差异需在后续适配逐项验证；若 PoseSearch 内部需要标准 CMC 字段，则 ACF 自定义 CMC 可能需验证/自定义生成—**风险 NOT_VERIFIED**。本轮未改 CMC/C++。
