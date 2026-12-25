# Phase3H-4C — Strafe / MovementDirection Report

- 状态：**NOT IMPLEMENTED / PARTIAL diagnostic**。未实施 Strafe 或 Bias 代码。
- 现有实现根据本地代码读得：`EHyperDirection` 仅 Front/Right/Left/Back 四项；`HyperMotionMatchingAnimInstance` 有 `MovementDirection`、`MovementDirectionLastFrame`、`MovementDirectionThresholds`，`Update_MovementDirection` 用 `CalculateDirection(FutureVelocity 或 Velocity, OrientationIntent)`；Sprint 下强制 Forward 的官方逻辑尚未实现/核对；`MovementDirectionBias` 字段不存在。
- `RotationMode` 由 `MovementComp->IsCharacterStrafing()` 决定；但本轮配置审计显示 CMC `bOrientRotationToMovement=false` 且 controller-rotation flags=false，默认实际旋转行为未实现 Orient/Strafe 的完整入口。
- 官方可用 Dense 数据库中是否存在 8 向/LL LR RL RR 等 strafe 动画资产、StrafeOffsetCurveContainer 是否存在：本轮未检索（UNRESOLVED）；未修改/虚构 PDB/曲线。
- 下一步：先修 RotationMode/配置；再基于现有 `MovementDirection` 实现官方方向角分类与稳定 Bias（无随机每帧切换）；确认 Dense PSD 真实支持后验证，缺动画/曲线如实报 PARTIAL。
