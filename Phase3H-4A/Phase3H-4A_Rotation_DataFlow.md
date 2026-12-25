# Phase3H-4A — Rotation DataFlow

| 语义 | 实际 C++ 位置 | 数据来源 | 状态 |
|---|---|---|---|
| ActorRotation | CharacterOwner->GetActorRotation()/CharacterTransform | ACF Character | VERIFIED |
| OrientationIntent | HyperMotionMatchingAnimInstance.cpp `RefreshMMEssentialValues`（新增） | `CharacterOwner->GetActorRotation()` | VERIFIED implemented + PIE |
| AimingRotation | 同上新增 | `IsLocallyControlled()? GetControlRotation(): GetBaseAimRotation()` | VERIFIED implemented + PIE（原生 PC 无鼠标→0） |
| ControlRotation | 继承/既有变量，本阶段未写入 | 无 C++ 写入；Phase3G PIE 为0；官方 AnimBP 内更新源 UNRESOLVED | UNRESOLVED（未修复） |
| TargetRotation | `Update_TargetRotation` | `OrientationIntent` +（Strafe 时 `Get_StrafeYawRotationOffset()`，当前返回0）；独立 Locomotion 语义 | VERIFIED（依据 R2 官方 DSL） |
| TargetRotationDelta | 同上 | `NormalizeAxis(TargetRotation.Yaw - RootTransform.Rotator().Yaw)` | VERIFIED（依据 R2 官方 NormalizedDeltaRotator(TargetRotation, RootTransform.Rotation)） |
| PreviousDesiredControllerYaw | `RefreshMMEssentialValues` | `ControlRotation.Yaw` 仅在 !IsMoving 时更新（原逻辑未改） | 保留现状；风险：ControlRotation 仍 0 |
| Get_DesiredFacing | 现有 C++ | 非SM：Trajectory +0.5s Facing；SM：TargetRotation + Yaw -90 | VERIFIED（R2 DSL 已有） |
| Get_AOValue | 现改为 FromRotatorToAimOffset(AimingRotation) | AimingRotation | VERIFIED implemented |

- Data flow: Controller/Aim → AimingRotation（本地控制时 GetControlRotation）; Actor → OrientationIntent; OrientationIntent → TargetRotation（Strafe 加偏移）; OrientationIntent → MovementDirection CalculateDirection; TargetRotation → Get_DesiredFacing (SM branch) . ControlRotation 仅保留原 PreviousDesiredControllerYaw/Trajectory 路径；**OrientationIntent ≠ ControlRotation**。
- 运行时验证（214 samples，自动 CMC 输入）：Direction 阶段 Actor yaw 从 0→±~140°，OrientationIntent 同值；TargetRotation 同值（非 SM）；AimingRotation/ControlRotation 均 0（无鼠标输入/原生 PlayerController）；GroundNormal=(0,0,1)。未完成真实键鼠/鼠标 Look 验证；TurnInPlace 仍未通过（未修复 ControlRotation）。
- 未修改 Controller Rotation 更新逻辑；未将 OrientationIntent 写成 ControlRotation。
