# Phase3H-R2 — 官方函数图 Inventory

- 来源：`/Game/Blueprints/SandboxCharacter_CMC_ABP.SandboxCharacter_CMC_ABP`
- 方法：`BlueprintToolsets.BlueprintDslToolset.Read(assetPath, scope=函数名)`；`scope=''` 只覆盖 AnimGraph/state machine/blendstack；普通函数需逐名读取。
- 结果：68 个函数作用域名返回非空 canonical DSL；原始 JSON + DSL 在 Evidence/BlueprintDsl_Exports/。EventGraph / SM Transition Debug Events 返回 unresolved-node 错误，DSL 长度 0。

## 函数清单（名称 | DSL字符数 | 状态）

| 函数名 | DSL 字符数 | 状态 |
|---|---:|---|
| EnableSteering | 566 | ok |
| Update_PropertiesFromCharacter | 214 | ok |
| Update_Trajectory | 1963 | ok |
| Update_EssentialValues | 3288 | ok |
| IsMoving | 389 | ok |
| IsStarting | 689 | ok |
| Update_MotionMatching | 1048 | ok |
| Update_States | 3225 | ok |
| Get_DesiredFacing | 775 | ok |
| IsPivoting | 1583 | ok |
| CalculateRelativeAccelerationAmount | 1658 | ok |
| ShouldTurnInPlace | 1425 | ok |
| ShouldSpinTransition | 1461 | ok |
| JustTraversed | 751 | ok |
| JustLanded_Light | 829 | ok |
| Enable_AO | 666 | ok |
| Get_AOValue | 906 | ok |
| Update_MotionMatching_PostSelection | 1176 | ok |
| Get_MMBlendTime | 1205 | ok |
| Get_MMInterruptMode | 1357 | ok |
| Get_LeanAmount | 676 | ok |
| JustLanded_Heavy | 852 | ok |
| Get_LandVelocity | 212 | ok |
| Get_OffsetRootRotationMode | 864 | ok |
| Get_OffsetRootTranslationMode | 1217 | ok |
| Get_OffsetRootTranslationHalfLife | 564 | ok |
| Get_OffsetRootTranslationRadius | 281 | ok |
| Get_OrientationWarpingWarpingSpace | 430 | ok |
| SetBlendStackAnimFromChooser | 7107 | ok |
| IsAnimationAlmostComplete | 857 | ok |
| Get_DynamicPlayRate | 3718 | ok |
| OnStateEntry_IdleLoop | 238 | ok |
| OnStateEntry_TransitionToIdle | 240 | ok |
| OnStateEntry_LocomotionLoop | 315 | ok |
| OnStateEntry_TransitionToLocomotion | 317 | ok |
| OnUpdate_TransitionToLocomotion | 482 | ok |
| OnStateEntry_InAirLoop | 239 | ok |
| OnStateEntry_TransitionToInAir | 241 | ok |
| OnStateEntry_IdleBreak | 233 | ok |
| Update_MovementDirection | 4382 | ok |
| Get_MovementDirectionThresholds | 1884 | ok |
| Get_FootPlacementPlantSettings | 962 | ok |
| Get_FootPlacementInterpolationSettings | 994 | ok |
| Get_TrajectoryTurnAngle | 406 | ok |
| PlayLand | 225 | ok |
| PlayMovingLand | 301 | ok |
| Update_TargetRotation | 2455 | ok |
| Get_StrafeYawRotationOffset | 1515 | ok |
| Debug_ExperimentalStateMachine | 9557 | ok |
| Get_MMNotifyRecencyTimeOut | 368 | ok |
| Update_CVarDrivenVariables | 1880 | ok |
| BlueprintThreadSafeUpdateAnimation | 199 | ok |
| Update_Logic | 242 | ok |
| Get_AO_Yaw | 460 | ok |
| Get_PoseHistoryReference | 304 | ok |
| OnStateEntry_SlideLoop | 239 | ok |
| OnStateEntry_TransitionToSlide | 241 | ok |
| AllowFootPinning | 209 | ok |
| Get_PoseHistory_Old | 282 | ok |
| GetInteractionTransform_Old | 139 | ok |
| SetInteractionTransform_Old | 154 | ok |
| Get_Trajectory | 116 | ok |
| Get_Gait | 109 | ok |
| Set_NotifyTransition_ToLoop | 115 | ok |
| Set_NotifyTransition_ReTransition | 140 | ok |
| Set_InteractionTransform | 151 | ok |
| Get_InteractionTransform | 127 | ok |
| Get_PoseHistory | 278 | ok |
| EventGraph | 0 | special |
| SM Transition Debug Events | 0 | special |

## 实际 list_functions 全量（69，含 AnimGraph；AnimGraph 由 AnimBlueprintDslToolset 导出见 Phase3H Evidence）

- `AnimGraph`
- `EnableSteering`
- `Update_PropertiesFromCharacter`
- `Update_Trajectory`
- `Update_EssentialValues`
- `IsMoving`
- `IsStarting`
- `Update_MotionMatching`
- `Update_States`
- `Get_DesiredFacing`
- `IsPivoting`
- `CalculateRelativeAccelerationAmount`
- `ShouldTurnInPlace`
- `ShouldSpinTransition`
- `JustTraversed`
- `JustLanded_Light`
- `Enable_AO`
- `Get_AOValue`
- `Update_MotionMatching_PostSelection`
- `Get_MMBlendTime`
- `Get_MMInterruptMode`
- `Get_LeanAmount`
- `JustLanded_Heavy`
- `Get_LandVelocity`
- `Get_OffsetRootRotationMode`
- `Get_OffsetRootTranslationMode`
- `Get_OffsetRootTranslationHalfLife`
- `Get_OffsetRootTranslationRadius`
- `Get_OrientationWarpingWarpingSpace`
- `SetBlendStackAnimFromChooser`
- `IsAnimationAlmostComplete`
- `Get_DynamicPlayRate`
- `OnStateEntry_IdleLoop`
- `OnStateEntry_TransitionToIdle`
- `OnStateEntry_LocomotionLoop`
- `OnStateEntry_TransitionToLocomotion`
- `OnUpdate_TransitionToLocomotion`
- `OnStateEntry_InAirLoop`
- `OnStateEntry_TransitionToInAir`
- `OnStateEntry_IdleBreak`
- `Update_MovementDirection`
- `Get_MovementDirectionThresholds`
- `Get_FootPlacementPlantSettings`
- `Get_FootPlacementInterpolationSettings`
- `Get_TrajectoryTurnAngle`
- `PlayLand`
- `PlayMovingLand`
- `Update_TargetRotation`
- `Get_StrafeYawRotationOffset`
- `Debug_ExperimentalStateMachine`
- `Get_MMNotifyRecencyTimeOut`
- `Update_CVarDrivenVariables`
- `BlueprintThreadSafeUpdateAnimation`
- `Update_Logic`
- `Get_AO_Yaw`
- `Get_PoseHistoryReference`
- `OnStateEntry_SlideLoop`
- `OnStateEntry_TransitionToSlide`
- `AllowFootPinning`
- `Get_PoseHistory_Old`
- `GetInteractionTransform_Old`
- `SetInteractionTransform_Old`
- `Get_Trajectory`
- `Get_Gait`
- `Set_NotifyTransition_ToLoop`
- `Set_NotifyTransition_ReTransition`
- `Set_InteractionTransform`
- `Get_InteractionTransform`
- `Get_PoseHistory`

## 关键函数的官方签名（来自导出 DSL 的 params/returns）

- `Get_DynamicPlayRate(BlendStackInput : AnimNodeReference Structure (by ref)) -> Float (double-precision)`；threadsafe true。
- `IsAnimationAlmostComplete() -> Boolean`；threadsafe true。
- `Set_NotifyTransition_ReTransition(ReTransition : Boolean)`；设置 `NotifyTransition_Re-Transition`。
- `Set_NotifyTransition_ToLoop(ToLoop : Boolean)`；设置 `NotifyTransition_ToLoop`。
- `SetBlendStackAnimFromChooser(StateMachineState : E_ExperimentalStateMachineState = NewEnumerator0, ForceBlend : Boolean = true)`；threadsafe true。
- `Update_CVarDrivenVariables() -> 无返回`（写入 CVar 缓存变量）。
- `Update_PropertiesFromCharacter() -> 无返回`（写 CharacterProperties）。
- `Get_DesiredFacing() -> Quat`；threadsafe true。
- `Update_States() -> 无返回`；threadsafe true。

完整 params/returns/pins/流程图见每个 .dsl / .json（原始导出）。