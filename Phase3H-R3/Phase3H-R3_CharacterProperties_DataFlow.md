# Phase3H-R3 — CharacterProperties 数据流

- Struct 真实名：`/Game/Blueprints/Data/S_CharacterPropertiesForAnimation`（任务所谓 S_CharacterProperties 不存在；AssetRegistry 实查）。
- 来源函数：`/Game/Blueprints/SandboxCharacter_CMC:Get_PropertiesForAnimation`（BlueprintDslToolset 导出 `Evidence/phase3hr3_cmc_Get_PropertiesForAnimation.dsl`）。
- `Update_PropertiesFromCharacter`:`BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation(self.GetOwningActor)` → set self.CharacterProperties（Phase3H-R2 导出）。调用此函数的调用者在 68 导出函数中未发现；EventGraph 未导出 → 调用时机 UNRESOLVED。

| 字段 | 官方来源（实读 Make 节点） | 写入/使用 | 状态 |
|---|---|---|---|
| InputState | self.CharacterInputState | Make 返回；Update_MovementDirection等引用 CharacterProperties | VERIFIED 来源 |
| MovementMode | CMC.MovementMode: MOVE_Falling/MOVE_Swimming→NewEnumerator5; 否则默认值 (对应 ON_GROUND)；官方 enum E_MovementMode | Update_States reads | VERIFIED |
| Stance | CMC.IsCrouching true→NewEnumerator1 else default NewEnumerator0 | Update_States | VERIFIED |
| RotationMode | CMC.bOrientRotationToMovement false→NewEnumerator1 else default | Update_States | VERIFIED |
| Gait | self.Gait (SandboxCharacter_CMC variable) | Update_States | VERIFIED source is self.Gait; how self.Gait is computed NOT_VERIFIED this phase |
| ActorTransform | self.GetTransform | used in official trajectory etc | VERIFIED |
| Velocity | CMC.Velocity | Motion Matching data | VERIFIED |
| InputAcceleration | CMC.GetCurrentAcceleration | ... | VERIFIED |
| CurrentMaxAcceleration | CMC.GetMaxAcceleration | ... | VERIFIED |
| CurrentMaxDeceleration | CMC.BrakingDecelerationWalking | ... | VERIFIED |
| OrientationIntent | self.K2_GetActorRotation() | Update_TargetRotation/Update_MovementDirection | **VERIFIED actor rotation, not ControlRotation** |
| AimingRotation | IsLocallyControlled ? self.GetControlRotation() : self.GetBaseAimRotation() | rotation/aim | VERIFIED |
| JustLanded | self.JustLanded | land logic | VERIFIED source; variable writer not examined |
| LandVelocity | self.LandVelocity | land logic | VERIFIED source; variable writer not examined |
| GroundNormal | BreakHitResult(FindFloorResult(CMC.CurrentFloor).HitResult).ImpactNormal | trajectory/ground | VERIFIED |

- 这些 15 字段来自实际 `make S_CharacterPropertiesForAnimation` 的 pin 列表；完整字段/来源见 `Evidence/CharacterProperties_Field_Map.json`。
- 没有在官方 ABP 导出的 68 函数中找到 `Update_PropertiesFromCharacter` 的调用者；此链的调用频率/是否每帧/GameThread 条件为 **UNRESOLVED**。
- 未发现 CharacterProperties 在同一帧被其他函数覆盖的证据；未验证=UNRESOLVED。
