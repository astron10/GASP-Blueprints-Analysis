# Phase3H-4A — CharacterProperties 字段映射

官方 struct `/Game/Blueprints/Data/S_CharacterPropertiesForAnimation` 15 字段来自 `SandboxCharacter_CMC.Get_PropertiesForAnimation` 本地导出（Evidence phase3hr3_cmc_Get_PropertiesForAnimation.dsl）。JSON：`Evidence/Field_Mapping.json`。

| 官方字段 | 官方来源 | Hyper 现有/新增 | 状态 |
|---|---|---|---|
| InputState | self.CharacterInputState | 无完全等价 Hyper 字段（ACF 输入另管理）；未新增 | UNRESOLVED / 未实现 |
| MovementMode | CMC.MovementMode → E_MovementMode（ON_GROUND/IN_AIR/SLIDING/TRAVERSING/RAGDOLL/FLYING） | 现有 EHyperMMMovementMode OnGround/InAir/None（Phase3G Chooser 使用）；无非法转换 | PARTIALLY_VERIFIED |
| Stance | CMC.IsCrouching → E_Stance | 现有 Stance 从 CharacterOwner->bIsCrouched 更新 | VERIFIED（现有映射） |
| RotationMode | CMC.bOrientRotationToMovement → E_RotationMode | 现有 RotationMode 基于 ACF CMC IsCharacterStrafing()，与官方原始 boolean 语义不同 | PARTIALLY_VERIFIED |
| Gait | self.Gait | 现有 Gait=MotionComp->GetGait() else ACF CMC GetCurrentLocomotionState；未用速度阈值 | VERIFIED（现有来源） |
| ActorTransform | self.GetTransform() | CharacterTransform=CharacterOwner->GetActorTransform() | VERIFIED |
| Velocity | CMC.Velocity | Velocity=MovementComp->Velocity | VERIFIED |
| InputAcceleration | CMC.GetCurrentAcceleration() | AccelerationVector=MovementComp->GetCurrentAcceleration() | VERIFIED |
| CurrentMaxAcceleration | CMC.GetMaxAcceleration() | 用作现有 AccelerationAmount 的 MaxAccel；无专用成员 | PARTIALLY_VERIFIED |
| CurrentMaxDeceleration | CMC.BrakingDecelerationWalking | 未保存成员；CMC 可读；未改 | PARTIALLY_VERIFIED |
| OrientationIntent | self.K2_GetActorRotation() | **NEW** FRotator OrientationIntent=CharacterOwner->GetActorRotation() | VERIFIED implemented |
| AimingRotation | IsLocallyControlled ? GetControlRotation : GetBaseAimRotation | **NEW** FRotator AimingRotation 每次 EssentialValues 赋值；与 ControlRotation 分离 | VERIFIED implemented |
| JustLanded | self.JustLanded（官方写入者 UNRESOLVED） | 现有 bJustLanded=bWasInAirLastUpdate&&!bInAirNow | PARTIALLY_VERIFIED |
| LandVelocity | self.LandVelocity（官方写入者 UNRESOLVED） | 现有 LandVelocity=Velocity_LastFrame or MotionComp->LandVelocity on bJustLanded | PARTIALLY_VERIFIED |
| GroundNormal | Floor HitResult.ImpactNormal | **NEW** GroundNormal=MovementComp->CurrentFloor.HitResult.ImpactNormal；PIE ground normal (0,0,1) | VERIFIED implemented |

- 未新增 USTRUCT 仅为了相同形状；复用现有 C++ 变量/获取方式，只对既有结构无法表达/语义不同的 OrientationIntent、AimingRotation、GroundNormal 新增字段。
- 未读取/改写官方结构体字段默认值或其它来源的字段。
