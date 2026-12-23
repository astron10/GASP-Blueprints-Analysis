# 09 — Graph Connections (全部 Pin 连接)

数据来源:`get_node_infos`(每 Pin 的 `connected_pins`),已按节点对去重。exec = 执行流,data = 数据流。

| 图 | 连接总数 | Exec | Data |
|---|---:|---:|---:|
| OnRep_TraversalResult | 1 | 1 | 0 |
| PlayAudioEvent | 13 | 3 | 10 |
| GetTraversalCheckInputs | 22 | 10 | 12 |
| OnTraversalStart | 4 | 2 | 2 |
| OnTraversalEnd | 4 | 2 | 2 |
| Traversal_ServerImplementation | 3 | 2 | 1 |
| UpdateWarpTargets | 75 | 18 | 57 |
| TryTraversalAction | 326 | 81 | 245 |
| CanSprint | 20 | 1 | 19 |
| HasMovementInputVector | 4 | 1 | 3 |
| UpdatedMovementSimulated | 17 | 7 | 10 |
| UpdateReferences | 21 | 7 | 14 |
| CalculateMaxCrouchSpeed | 24 | 2 | 22 |
| CalculateMaxSpeed | 28 | 2 | 26 |
| CalculateGroundFriction | 7 | 1 | 6 |
| CalculateBrakingFriction | 5 | 1 | 4 |
| CalculateBrakingDeceleration | 3 | 1 | 2 |
| CalculateMaxAcceleration | 7 | 1 | 6 |
| GetDesiredGait | 46 | 21 | 25 |
| UpdateRotation_PreCMC | 23 | 11 | 12 |
| UpdateMovement_PreCMC | 20 | 9 | 11 |
| GetMovementInputScaleValue | 10 | 1 | 9 |
| SyncACFData | 8 | 1 | 7 |
| Int_CalculateObstacleHegiht | 7 | 1 | 6 |
| Int_SelectActionTypeAndMontages | 20 | 2 | 18 |
| GenericTryTravesal | 77 | 18 | 59 |
| SelectActionType | 42 | 8 | 34 |
| EventGraph | 105 | 45 | 60 |

## OnRep_TraversalResult (1 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |

## PlayAudioEvent (13 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`Value` (output[1]) | Gameplay Tag Structure | K2Node_CallFunction_2:`Event` (input[1]) | Gameplay Tag Structure (by ref) |
| 3 | data | K2Node_FunctionEntry_0:`VolumeMultiplier` (output[2]) | Float (single-precision) | K2Node_CallFunction_3:`VolumeMultiplier` (input[4]) | Float (single-precision) |
| 4 | data | K2Node_FunctionEntry_0:`PitchMultiplier` (output[3]) | Float (single-precision) | K2Node_CallFunction_3:`PitchMultiplier` (input[5]) | Float (single-precision) |
| 5 | data | K2Node_CallFunction_2:`self` (input[0]) | DABP Foley Audio Bank Object Reference | K2Node_VariableGet_0:`FoleyAudioBank` (output[0]) | DABP Foley Audio Bank Object Reference |
| 6 | data | K2Node_CallFunction_2:`Sound` (output[0]) | Sound Base Object Reference | K2Node_CallFunction_3:`Sound` (input[1]) | Sound Base Object Reference |
| 7 | exec | K2Node_CallFunction_3:`execute` (input[0]) | Exec | K2Node_CallFunction_4:`then` (output[0]) | Exec |
| 8 | data | K2Node_CallFunction_3:`Location` (input[2]) | Vector | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Vector |
| 9 | data | K2Node_CallFunction_6:`self` (input[0]) | Scene Component Object Reference | K2Node_VariableGet_7:`Mesh` (output[0]) | Skeletal Mesh Component Object Reference |
| 10 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Actor Object Reference | K2Node_CallFunction_1:`self` (input[0]) | Actor Object Reference |
| 11 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | ACFEffects Manager Component BP Object Reference | K2Node_VariableSet_0:`Effects` (input[1]) | ACFEffects Manager Component BP Object Reference |
| 12 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_CallFunction_4:`execute` (input[0]) | Exec |
| 13 | data | K2Node_VariableSet_0:`Output_Get` (output[1]) | ACFEffects Manager Component BP Object Reference | K2Node_CallFunction_4:`self` (input[1]) | ACFEffects Manager Component BP Object Reference |

## GetTraversalCheckInputs (22 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 3 | data | K2Node_FunctionResult_1:`ReturnValue_TraceForwardDirection_5_84E06003419F502C44036B9424B39047` (input[1]) | Vector | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Vector |
| 4 | data | K2Node_FunctionResult_1:`ReturnValue_TraceForwardDistance_2_07F489F3465D510BFC123689985564DC` (input[2]) | Float (double-precision) | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_CallFunction_6:`Value` (input[0]) | Float (double-precision) | K2Node_CallFunction_7:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 6 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_3:`self` (input[0]) | Movement Component Object Reference |
| 7 | data | K2Node_VariableGet_3:`Velocity` (output[0]) | Vector | K2Node_CallFunction_7:`A` (input[0]) | Vector |
| 8 | data | K2Node_CallFunction_7:`B` (input[1]) | Rotator | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Rotator |
| 9 | data | K2Node_CallFunction_8:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_2:`CharOwner` (output[0]) | Character Object Reference |
| 10 | data | K2Node_CallFunction_10:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference |
| 11 | data | K2Node_VariableGet_1:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_5:`self` (input[0]) | Character Movement Component Object Reference |
| 12 | data | K2Node_VariableGet_5:`MovementMode` (output[0]) | EMovementMode Enum | K2Node_SwitchEnum_1:`Selection` (input[1]) | EMovementMode Enum |
| 13 | exec | K2Node_SwitchEnum_1:`MOVE_None` (output[0]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 14 | exec | K2Node_SwitchEnum_1:`MOVE_Walking` (output[1]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 15 | exec | K2Node_SwitchEnum_1:`MOVE_NavWalking` (output[2]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 16 | exec | K2Node_SwitchEnum_1:`MOVE_Falling` (output[3]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 17 | exec | K2Node_SwitchEnum_1:`MOVE_Swimming` (output[4]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 18 | exec | K2Node_SwitchEnum_1:`MOVE_Flying` (output[5]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 19 | exec | K2Node_SwitchEnum_1:`MOVE_Custom` (output[6]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 20 | exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec |
| 21 | data | K2Node_FunctionResult_2:`ReturnValue_TraceForwardDirection_5_84E06003419F502C44036B9424B39047` (input[1]) | Vector | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Vector |
| 22 | data | K2Node_CallFunction_5:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_2:`CharOwner` (output[0]) | Character Object Reference |

## OnTraversalStart (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_0:`self` (input[2]) | Character Movement Component Object Reference |
| 3 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_1:`self` (input[2]) | Character Movement Component Object Reference |
| 4 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |

## OnTraversalEnd (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_0:`self` (input[2]) | Character Movement Component Object Reference |
| 3 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_1:`self` (input[2]) | Character Movement Component Object Reference |
| 4 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |

## Traversal_ServerImplementation (3 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`TraversalRep` (output[1]) | S Traversal Check Result Structure | K2Node_VariableSet_0:`TraversalResult` (input[1]) | S Traversal Check Result Structure |
| 3 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec |

## UpdateWarpTargets (75 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`MotionWarping` (output[0]) | Motion Warping Component Object Reference | K2Node_CallFunction_1:`self` (input[1]) | Motion Warping Component Object Reference |
| 3 | data | K2Node_CallFunction_1:`TargetLocation` (input[3]) | Vector | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Vector |
| 4 | data | K2Node_CallFunction_1:`TargetRotation` (input[4]) | Rotator | K2Node_CallFunction_34:`ReturnValue` (output[0]) | Rotator |
| 5 | exec | K2Node_CallFunction_1:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_1:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_0:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 7 | data | K2Node_BreakStruct_0:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector | K2Node_PromotableOperator_0:`A` (input[0]) | Vector |
| 8 | data | K2Node_BreakStruct_0:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (output[1]) | Vector | K2Node_CallFunction_32:`A` (input[0]) | Vector |
| 9 | data | K2Node_CallFunction_32:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_34:`X` (input[0]) | Vector (by ref) |
| 10 | exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec | K2Node_VariableSet_6:`then` (output[0]) | Exec |
| 11 | data | K2Node_CallFunction_6:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_8:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |
| 12 | data | K2Node_CallFunction_6:`TargetLocation` (input[3]) | Vector | K2Node_BreakStruct_6:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[0]) | Vector |
| 13 | exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec | K2Node_Knot_2:`OutputPin` (output[0]) | Exec |
| 14 | data | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 15 | exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec | K2Node_CallFunction_21:`execute` (input[0]) | Exec |
| 16 | exec | K2Node_IfThenElse_5:`else` (output[1]) | Exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec |
| 17 | data | K2Node_VariableGet_19:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_8:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 18 | data | K2Node_BreakStruct_8:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_EnumEquality_5:`A` (input[0]) | E_TraversalActionType Enum |
| 19 | data | K2Node_BreakStruct_8:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_EnumEquality_6:`A` (input[0]) | E_TraversalActionType Enum |
| 20 | data | K2Node_EnumEquality_5:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean |
| 21 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_2:`InputPin` (input[0]) | Exec |
| 22 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 23 | data | K2Node_EnumEquality_6:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean |
| 24 | data | K2Node_VariableGet_9:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_6:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 25 | exec | K2Node_CallFunction_5:`execute` (input[0]) | Exec | K2Node_VariableSet_4:`then` (output[0]) | Exec |
| 26 | data | K2Node_CallFunction_5:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_4:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |
| 27 | data | K2Node_CallFunction_5:`TargetLocation` (input[3]) | Vector | K2Node_CallFunction_17:`ReturnValue` (output[0]) | Vector |
| 28 | data | K2Node_VariableGet_5:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_2:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 29 | data | K2Node_BreakStruct_2:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[0]) | Vector | K2Node_PromotableOperator_5:`A` (input[0]) | Vector |
| 30 | data | K2Node_BreakStruct_2:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (output[1]) | Vector | K2Node_PromotableOperator_2:`A` (input[0]) | Vector |
| 31 | data | K2Node_BreakStruct_2:`BackFloorLocation_58_0BB660F246B00F3211984E9AC5FE310D` (output[2]) | Vector | K2Node_CallFunction_18:`InVec` (input[0]) | Vector |
| 32 | data | K2Node_CallFunction_2:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_12:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |
| 33 | data | K2Node_CallFunction_21:`Animation` (input[1]) | Anim Sequence Base Object Reference | K2Node_BreakStruct_5:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (output[0]) | Anim Montage Object Reference |
| 34 | exec | K2Node_CallFunction_21:`then` (output[0]) | Exec | K2Node_IfThenElse_6:`execute` (input[0]) | Exec |
| 35 | data | K2Node_CallFunction_21:`OutWindows` (output[1]) | Array of Motion Warping Window Data Structures | K2Node_GetArrayItem_2:`Array` (input[0]) | Array of Motion Warping Window Data Structures |
| 36 | data | K2Node_CallFunction_21:`OutWindows` (output[1]) | Array of Motion Warping Window Data Structures | K2Node_CallArrayFunction_2:`TargetArray` (input[0]) | Array of Motion Warping Window Data Structures |
| 37 | data | K2Node_GetArrayItem_2:`Output` (output[0]) | Motion Warping Window Data Structure (by ref) | K2Node_BreakStruct_9:`MotionWarpingWindowData` (input[0]) | Motion Warping Window Data Structure (by ref) |
| 38 | data | K2Node_BreakStruct_9:`EndTime` (output[0]) | Float (single-precision) | K2Node_CallFunction_22:`Time` (input[2]) | Float (single-precision) |
| 39 | data | K2Node_CallArrayFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_6:`Condition` (input[1]) | Boolean |
| 40 | exec | K2Node_IfThenElse_6:`then` (output[0]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 41 | exec | K2Node_IfThenElse_6:`else` (output[1]) | Exec | K2Node_CallFunction_3:`execute` (input[0]) | Exec |
| 42 | data | K2Node_CallFunction_22:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_BreakStruct_10:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (output[0]) | Anim Montage Object Reference |
| 43 | data | K2Node_CallFunction_22:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_6:`AnimatedDistanceFromFrontLedgeToBackLedge` (input[1]) | Float (double-precision) |
| 44 | data | K2Node_PromotableOperator_2:`B` (input[1]) | Float (double-precision) | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Float (double-precision) |
| 45 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Vector | K2Node_PromotableOperator_5:`B` (input[1]) | Vector |
| 46 | data | K2Node_VariableGet_17:`AnimatedDistanceFromFrontLedgeToBackLedge` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_3:`A` (input[0]) | Float (double-precision) |
| 47 | data | K2Node_VariableGet_18:`AnimatedDistanceFromFrontLedgeToBackFloor` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_3:`B` (input[1]) | Float (double-precision) |
| 48 | data | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_12:`A` (input[0]) | Float (double-precision) |
| 49 | data | K2Node_PromotableOperator_5:`ReturnValue_X` (output[0]) | Float (double-precision) | K2Node_CallFunction_17:`X` (input[0]) | Float (double-precision) |
| 50 | data | K2Node_PromotableOperator_5:`ReturnValue_Y` (output[1]) | Float (double-precision) | K2Node_CallFunction_17:`Y` (input[1]) | Float (double-precision) |
| 51 | data | K2Node_CallFunction_17:`Z` (input[2]) | Float (double-precision) | K2Node_CallFunction_18:`Z` (output[2]) | Float (double-precision) |
| 52 | exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 53 | data | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean | K2Node_EnumEquality_3:`ReturnValue` (output[0]) | Boolean |
| 54 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_CallFunction_10:`execute` (input[0]) | Exec |
| 55 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_CallFunction_7:`execute` (input[0]) | Exec |
| 56 | data | K2Node_VariableGet_2:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_1:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 57 | data | K2Node_BreakStruct_1:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_EnumEquality_3:`A` (input[0]) | E_TraversalActionType Enum |
| 58 | data | K2Node_CallFunction_7:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_11:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |
| 59 | data | K2Node_CallFunction_10:`Animation` (input[1]) | Anim Sequence Base Object Reference | K2Node_BreakStruct_4:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (output[0]) | Anim Montage Object Reference |
| 60 | exec | K2Node_CallFunction_10:`then` (output[0]) | Exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec |
| 61 | data | K2Node_CallFunction_10:`OutWindows` (output[1]) | Array of Motion Warping Window Data Structures | K2Node_GetArrayItem_0:`Array` (input[0]) | Array of Motion Warping Window Data Structures |
| 62 | data | K2Node_CallFunction_10:`OutWindows` (output[1]) | Array of Motion Warping Window Data Structures | K2Node_CallArrayFunction_1:`TargetArray` (input[0]) | Array of Motion Warping Window Data Structures |
| 63 | data | K2Node_GetArrayItem_0:`Output` (output[0]) | Motion Warping Window Data Structure (by ref) | K2Node_BreakStruct_7:`MotionWarpingWindowData` (input[0]) | Motion Warping Window Data Structure (by ref) |
| 64 | data | K2Node_BreakStruct_7:`EndTime` (output[0]) | Float (single-precision) | K2Node_CallFunction_11:`Time` (input[2]) | Float (single-precision) |
| 65 | data | K2Node_CallArrayFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean |
| 66 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 67 | exec | K2Node_IfThenElse_4:`else` (output[1]) | Exec | K2Node_CallFunction_20:`execute` (input[0]) | Exec |
| 68 | data | K2Node_CallFunction_11:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_BreakStruct_3:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (output[0]) | Anim Montage Object Reference |
| 69 | data | K2Node_CallFunction_11:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_4:`AnimatedDistanceFromFrontLedgeToBackFloor` (input[1]) | Float (double-precision) |
| 70 | data | K2Node_VariableGet_6:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_5:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 71 | data | K2Node_VariableGet_7:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_4:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 72 | data | K2Node_VariableGet_10:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_10:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 73 | data | K2Node_VariableGet_3:`TraversalResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_3:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 74 | data | K2Node_CallFunction_3:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_13:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |
| 75 | data | K2Node_CallFunction_20:`self` (input[1]) | Motion Warping Component Object Reference | K2Node_VariableGet_20:`MotionWarping` (output[0]) | Motion Warping Component Object Reference |

## TryTraversalAction (326 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Vector | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Vector |
| 3 | data | K2Node_PromotableOperator_0:`B` (input[1]) | Vector | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Vector |
| 4 | data | K2Node_PromotableOperator_0:`C` (input[2]) | Vector | K2Node_BreakStruct_18:`TraceEndOffset_15_35E488F2478DA8D4D7E69FB93494661B` (output[3]) | Vector |
| 5 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_21:`End` (input[2]) | Vector |
| 6 | data | K2Node_PromotableOperator_1:`A` (input[0]) | Vector | K2Node_BreakStruct_18:`TraceForwardDirection_5_84E06003419F502C44036B9424B39047` (output[0]) | Vector |
| 7 | data | K2Node_PromotableOperator_1:`B` (input[1]) | Float (double-precision) | K2Node_BreakStruct_18:`TraceForwardDistance_2_07F489F3465D510BFC123689985564DC` (output[1]) | Float (double-precision) |
| 8 | exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec | K2Node_CallFunction_21:`then` (output[0]) | Exec |
| 9 | data | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean | K2Node_CallFunction_27:`bBlockingHit` (output[0]) | Boolean |
| 10 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_DynamicCast_2:`execute` (input[0]) | Exec |
| 11 | exec | K2Node_IfThenElse_4:`else` (output[1]) | Exec | K2Node_Knot_7:`InputPin` (input[0]) | Exec |
| 12 | data | K2Node_DynamicCast_2:`Object` (input[1]) | Object Reference | K2Node_CallFunction_27:`HitActor` (output[9]) | Actor Object Reference |
| 13 | exec | K2Node_DynamicCast_2:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_2:`execute` (input[0]) | Exec |
| 14 | exec | K2Node_DynamicCast_2:`CastFailed` (output[1]) | Exec | K2Node_IfThenElse_13:`execute` (input[0]) | Exec |
| 15 | data | K2Node_DynamicCast_2:`AsLevel Block Traversable` (output[2]) | Level Block Traversable Object Reference | K2Node_Knot_8:`InputPin` (input[0]) | Level Block Traversable Object Reference |
| 16 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_3:`InputPin` (input[0]) | Exec |
| 17 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 18 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_Knot_2:`InputPin` (input[0]) | Exec |
| 19 | exec | K2Node_ExecutionSequence_0:`then_3` (output[3]) | Exec | K2Node_Knot_13:`InputPin` (input[0]) | Exec |
| 20 | exec | K2Node_ExecutionSequence_0:`then_4` (output[4]) | Exec | K2Node_Knot_5:`InputPin` (input[0]) | Exec |
| 21 | exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec | K2Node_CallFunction_21:`execute` (input[0]) | Exec |
| 22 | exec | K2Node_CallFunction_11:`execute` (input[0]) | Exec | K2Node_SetFieldsInStruct_2:`then` (output[0]) | Exec |
| 23 | data | K2Node_CallFunction_11:`self` (input[1]) | Level Block Traversable Object Reference | K2Node_Knot_8:`OutputPin` (output[0]) | Level Block Traversable Object Reference |
| 24 | data | K2Node_CallFunction_11:`HitLocation` (input[2]) | Vector | K2Node_Knot_9:`OutputPin` (output[0]) | Vector |
| 25 | data | K2Node_CallFunction_11:`ActorLocation` (input[3]) | Vector | K2Node_VariableGet_25:`ActorLocation` (output[0]) | Vector |
| 26 | data | K2Node_CallFunction_11:`TraversalTraceResultInOut` (input[4]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_31:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure |
| 27 | exec | K2Node_CallFunction_11:`then` (output[0]) | Exec | K2Node_VariableSet_9:`execute` (input[0]) | Exec |
| 28 | exec | K2Node_IfThenElse_12:`execute` (input[0]) | Exec | K2Node_VariableSet_9:`then` (output[0]) | Exec |
| 29 | data | K2Node_IfThenElse_12:`Condition` (input[1]) | Boolean | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean |
| 30 | exec | K2Node_IfThenElse_12:`then` (output[0]) | Exec | K2Node_IfThenElse_3:`execute` (input[0]) | Exec |
| 31 | data | K2Node_VariableGet_3:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_7:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 32 | data | K2Node_BreakStruct_7:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean | K2Node_IfThenElse_3:`Condition` (input[1]) | Boolean |
| 33 | data | K2Node_BreakStruct_7:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[1]) | Vector | K2Node_CallFunction_19:`Center` (input[1]) | Vector |
| 34 | exec | K2Node_IfThenElse_3:`then` (output[0]) | Exec | K2Node_CallFunction_19:`execute` (input[0]) | Exec |
| 35 | data | K2Node_VariableGet_43:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_5:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 36 | data | K2Node_BreakStruct_5:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[0]) | Boolean | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean |
| 37 | data | K2Node_BreakStruct_5:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[1]) | Vector | K2Node_CallFunction_18:`Center` (input[1]) | Vector |
| 38 | exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec | K2Node_CallFunction_19:`then` (output[0]) | Exec |
| 39 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_CallFunction_18:`execute` (input[0]) | Exec |
| 40 | exec | K2Node_IfThenElse_7:`execute` (input[0]) | Exec | K2Node_Knot_2:`OutputPin` (output[0]) | Exec |
| 41 | data | K2Node_IfThenElse_7:`Condition` (input[1]) | Boolean | K2Node_BreakStruct_17:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean |
| 42 | exec | K2Node_IfThenElse_7:`then` (output[0]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 43 | exec | K2Node_IfThenElse_7:`else` (output[1]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 44 | data | K2Node_VariableGet_65:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_17:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 45 | data | K2Node_VariableGet_63:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_11:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 46 | data | K2Node_BreakStruct_11:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector | K2Node_PromotableOperator_21:`A` (input[0]) | Vector |
| 47 | data | K2Node_BreakStruct_11:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (output[1]) | Vector | K2Node_PromotableOperator_22:`A` (input[0]) | Vector |
| 48 | data | K2Node_PromotableOperator_21:`B` (input[1]) | Vector | K2Node_PromotableOperator_22:`ReturnValue` (output[0]) | Vector |
| 49 | data | K2Node_PromotableOperator_21:`C_Z` (input[4]) | Float (double-precision) | K2Node_PromotableOperator_24:`ReturnValue` (output[0]) | Float (double-precision) |
| 50 | data | K2Node_PromotableOperator_21:`ReturnValue` (output[0]) | Vector | K2Node_VariableSet_6:`HasRoomCheck_FrontLedgeLocation` (input[1]) | Vector |
| 51 | data | K2Node_PromotableOperator_22:`B` (input[1]) | Float (double-precision) | K2Node_PromotableOperator_23:`ReturnValue` (output[0]) | Float (double-precision) |
| 52 | exec | K2Node_CallFunction_13:`execute` (input[0]) | Exec | K2Node_IfThenElse_16:`else` (output[1]) | Exec |
| 53 | data | K2Node_CallFunction_13:`Start` (input[1]) | Vector | K2Node_VariableGet_28:`ActorLocation` (output[0]) | Vector |
| 54 | data | K2Node_CallFunction_13:`End` (input[2]) | Vector | K2Node_VariableGet_18:`HasRoomCheck_FrontLedgeLocation` (output[0]) | Vector |
| 55 | data | K2Node_CallFunction_13:`Radius` (input[3]) | Float (single-precision) | K2Node_VariableGet_34:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 56 | data | K2Node_CallFunction_13:`HalfHeight` (input[4]) | Float (single-precision) | K2Node_VariableGet_35:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 57 | data | K2Node_CallFunction_13:`DrawDebugType` (input[8]) | EDrawDebugTrace Enum | K2Node_Select_6:`ReturnValue` (output[0]) | EDrawDebugTrace Enum |
| 58 | data | K2Node_CallFunction_13:`DrawTime` (input[12]) | Float (single-precision) | K2Node_VariableGet_20:`DrawDebugDuration` (output[0]) | Float (double-precision) |
| 59 | exec | K2Node_CallFunction_13:`then` (output[0]) | Exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec |
| 60 | data | K2Node_CallFunction_13:`OutHit_bBlockingHit` (output[1]) | Boolean | K2Node_CallFunction_16:`A` (input[0]) | Boolean |
| 61 | data | K2Node_CallFunction_13:`OutHit_bInitialOverlap` (output[2]) | Boolean | K2Node_CallFunction_16:`B` (input[1]) | Boolean |
| 62 | data | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean | K2Node_CallFunction_16:`ReturnValue` (output[0]) | Boolean |
| 63 | exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec | K2Node_CallFunction_29:`execute` (input[0]) | Exec |
| 64 | exec | K2Node_IfThenElse_5:`else` (output[1]) | Exec | K2Node_SetFieldsInStruct_5:`execute` (input[0]) | Exec |
| 65 | exec | K2Node_CallFunction_48:`execute` (input[0]) | Exec | K2Node_VariableSet_11:`then` (output[0]) | Exec |
| 66 | data | K2Node_CallFunction_48:`Start` (input[1]) | Vector | K2Node_VariableGet_29:`HasRoomCheck_FrontLedgeLocation` (output[0]) | Vector |
| 67 | data | K2Node_CallFunction_48:`End` (input[2]) | Vector | K2Node_VariableGet_33:`HasRoomCheck_BackLedgeLocation` (output[0]) | Vector |
| 68 | data | K2Node_CallFunction_48:`Radius` (input[3]) | Float (single-precision) | K2Node_VariableGet_36:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 69 | data | K2Node_CallFunction_48:`HalfHeight` (input[4]) | Float (single-precision) | K2Node_VariableGet_37:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 70 | data | K2Node_CallFunction_48:`DrawDebugType` (input[8]) | EDrawDebugTrace Enum | K2Node_Select_7:`ReturnValue` (output[0]) | EDrawDebugTrace Enum |
| 71 | data | K2Node_CallFunction_48:`DrawTime` (input[12]) | Float (single-precision) | K2Node_VariableGet_26:`DrawDebugDuration` (output[0]) | Float (double-precision) |
| 72 | exec | K2Node_CallFunction_48:`then` (output[0]) | Exec | K2Node_VariableSet_10:`execute` (input[0]) | Exec |
| 73 | data | K2Node_CallFunction_48:`OutHit` (output[1]) | Hit Result Structure | K2Node_VariableSet_10:`TopSweepResult` (input[1]) | Hit Result Structure |
| 74 | data | K2Node_CallFunction_48:`ReturnValue` (output[2]) | Boolean | K2Node_CallFunction_15:`A` (input[0]) | Boolean |
| 75 | exec | K2Node_IfThenElse_6:`execute` (input[0]) | Exec | K2Node_VariableSet_10:`then` (output[0]) | Exec |
| 76 | data | K2Node_IfThenElse_6:`Condition` (input[1]) | Boolean | K2Node_CallFunction_15:`ReturnValue` (output[0]) | Boolean |
| 77 | exec | K2Node_IfThenElse_6:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_4:`execute` (input[0]) | Exec |
| 78 | exec | K2Node_IfThenElse_6:`else` (output[1]) | Exec | K2Node_Knot_4:`InputPin` (input[0]) | Exec |
| 79 | data | K2Node_VariableGet_45:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_8:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 80 | data | K2Node_BreakStruct_8:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector | K2Node_PromotableOperator_10:`A` (input[0]) | Vector |
| 81 | data | K2Node_BreakStruct_8:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[1]) | Vector | K2Node_PromotableOperator_10:`B` (input[1]) | Vector |
| 82 | data | K2Node_PromotableOperator_10:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_56:`A` (input[0]) | Vector |
| 83 | data | K2Node_VariableGet_5:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_6:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 84 | data | K2Node_BreakStruct_6:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector | K2Node_PromotableOperator_15:`B` (input[1]) | Vector |
| 85 | data | K2Node_PromotableOperator_15:`A` (input[0]) | Vector | K2Node_CallFunction_53:`ImpactPoint` (output[5]) | Vector |
| 86 | data | K2Node_PromotableOperator_15:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_39:`A` (input[0]) | Vector |
| 87 | data | K2Node_CallFunction_39:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_SetFieldsInStruct_3:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (input[2]) | Float (double-precision) |
| 88 | exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec | K2Node_SetFieldsInStruct_4:`then` (output[0]) | Exec |
| 89 | data | K2Node_CallFunction_8:`Start` (input[1]) | Vector | K2Node_VariableGet_50:`HasRoomCheck_BackLedgeLocation` (output[0]) | Vector |
| 90 | data | K2Node_CallFunction_8:`End` (input[2]) | Vector | K2Node_PromotableOperator_35:`ReturnValue` (output[0]) | Vector |
| 91 | data | K2Node_CallFunction_8:`Radius` (input[3]) | Float (single-precision) | K2Node_VariableGet_56:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 92 | data | K2Node_CallFunction_8:`HalfHeight` (input[4]) | Float (single-precision) | K2Node_VariableGet_69:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 93 | data | K2Node_CallFunction_8:`DrawDebugType` (input[8]) | EDrawDebugTrace Enum | K2Node_Select_4:`ReturnValue` (output[0]) | EDrawDebugTrace Enum |
| 94 | data | K2Node_CallFunction_8:`DrawTime` (input[12]) | Float (single-precision) | K2Node_VariableGet_40:`DrawDebugDuration` (output[0]) | Float (double-precision) |
| 95 | exec | K2Node_CallFunction_8:`then` (output[0]) | Exec | K2Node_IfThenElse_8:`execute` (input[0]) | Exec |
| 96 | data | K2Node_CallFunction_8:`OutHit_bBlockingHit` (output[1]) | Boolean | K2Node_IfThenElse_8:`Condition` (input[1]) | Boolean |
| 97 | data | K2Node_CallFunction_8:`OutHit_ImpactPoint` (output[6]) | Vector | K2Node_SetFieldsInStruct_6:`BackFloorLocation_58_0BB660F246B00F3211984E9AC5FE310D` (input[3]) | Vector |
| 98 | data | K2Node_CallFunction_8:`OutHit_ImpactPoint` (output[6]) | Vector | K2Node_PromotableOperator_37:`A` (input[0]) | Vector |
| 99 | data | K2Node_VariableGet_58:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_5:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 100 | exec | K2Node_SetFieldsInStruct_5:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 101 | data | K2Node_PromotableOperator_23:`A` (input[0]) | Float (double-precision) | K2Node_VariableGet_48:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 102 | data | K2Node_PromotableOperator_24:`A` (input[0]) | Float (double-precision) | K2Node_VariableGet_32:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 103 | exec | K2Node_VariableSet_6:`then` (output[0]) | Exec | K2Node_IfThenElse_16:`execute` (input[0]) | Exec |
| 104 | data | K2Node_CallFunction_32:`self` (input[0]) | Capsule Collision Object Reference | K2Node_VariableGet_44:`CapsuleComponent` (output[0]) | Capsule Collision Object Reference |
| 105 | data | K2Node_CallFunction_32:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_2:`CapsuleRadius` (input[1]) | Float (single-precision) |
| 106 | data | K2Node_CallFunction_33:`self` (input[0]) | Capsule Collision Object Reference | K2Node_VariableGet_44:`CapsuleComponent` (output[0]) | Capsule Collision Object Reference |
| 107 | data | K2Node_CallFunction_33:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_3:`CapsuleHalfHeight` (input[1]) | Float (single-precision) |
| 108 | exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec | K2Node_VariableSet_4:`then` (output[0]) | Exec |
| 109 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 110 | exec | K2Node_VariableSet_3:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 111 | data | K2Node_CallFunction_22:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_82:`CharOwner` (output[0]) | Character Object Reference |
| 112 | data | K2Node_CallFunction_22:`ReturnValue` (output[0]) | Vector | K2Node_VariableSet_4:`ActorLocation` (input[1]) | Vector |
| 113 | exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec | K2Node_Knot_3:`OutputPin` (output[0]) | Exec |
| 114 | data | K2Node_VariableGet_23:`ActorLocation` (output[0]) | Vector | K2Node_PromotableOperator_3:`A` (input[0]) | Vector |
| 115 | data | K2Node_VariableGet_52:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_13:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 116 | data | K2Node_BreakStruct_13:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[0]) | Vector | K2Node_PromotableOperator_31:`A` (input[0]) | Vector |
| 117 | data | K2Node_BreakStruct_13:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (output[1]) | Vector | K2Node_PromotableOperator_32:`A` (input[0]) | Vector |
| 118 | data | K2Node_PromotableOperator_31:`B` (input[1]) | Vector | K2Node_PromotableOperator_32:`ReturnValue` (output[0]) | Vector |
| 119 | data | K2Node_PromotableOperator_31:`C_Z` (input[4]) | Float (double-precision) | K2Node_PromotableOperator_34:`ReturnValue` (output[0]) | Float (double-precision) |
| 120 | data | K2Node_PromotableOperator_31:`ReturnValue` (output[0]) | Vector | K2Node_VariableSet_11:`HasRoomCheck_BackLedgeLocation` (input[1]) | Vector |
| 121 | data | K2Node_PromotableOperator_32:`B` (input[1]) | Float (double-precision) | K2Node_PromotableOperator_36:`ReturnValue` (output[0]) | Float (double-precision) |
| 122 | data | K2Node_PromotableOperator_36:`A` (input[0]) | Float (double-precision) | K2Node_VariableGet_57:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 123 | data | K2Node_PromotableOperator_34:`A` (input[0]) | Float (double-precision) | K2Node_VariableGet_53:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 124 | exec | K2Node_VariableSet_11:`execute` (input[0]) | Exec | K2Node_SetFieldsInStruct_8:`then` (output[0]) | Exec |
| 125 | data | K2Node_VariableGet_46:`TopSweepResult` (output[0]) | Hit Result Structure | K2Node_CallFunction_53:`Hit` (input[0]) | Hit Result Structure (by ref) |
| 126 | data | K2Node_VariableGet_47:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_4:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 127 | data | K2Node_SetFieldsInStruct_4:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (input[2]) | Float (double-precision) | K2Node_CallFunction_56:`ReturnValue` (output[0]) | Float (double-precision) |
| 128 | data | K2Node_VariableGet_14:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_3:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 129 | exec | K2Node_SetFieldsInStruct_3:`execute` (input[0]) | Exec | K2Node_Knot_4:`OutputPin` (output[0]) | Exec |
| 130 | exec | K2Node_SetFieldsInStruct_3:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_1:`execute` (input[0]) | Exec |
| 131 | data | K2Node_VariableGet_59:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_14:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 132 | data | K2Node_BreakStruct_14:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[0]) | Vector | K2Node_PromotableOperator_5:`A` (input[0]) | Vector |
| 133 | data | K2Node_BreakStruct_14:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (output[1]) | Vector | K2Node_PromotableOperator_6:`A` (input[0]) | Vector |
| 134 | data | K2Node_BreakStruct_14:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[2]) | Float (double-precision) | K2Node_PromotableOperator_41:`A` (input[0]) | Float (double-precision) |
| 135 | data | K2Node_PromotableOperator_5:`B` (input[1]) | Vector | K2Node_PromotableOperator_6:`ReturnValue` (output[0]) | Vector |
| 136 | data | K2Node_PromotableOperator_5:`ReturnValue` (output[0]) | Vector | K2Node_PromotableOperator_35:`A` (input[0]) | Vector |
| 137 | data | K2Node_PromotableOperator_6:`B` (input[1]) | Float (double-precision) | K2Node_PromotableOperator_33:`ReturnValue` (output[0]) | Float (double-precision) |
| 138 | data | K2Node_PromotableOperator_33:`A` (input[0]) | Float (double-precision) | K2Node_VariableGet_54:`CapsuleRadius` (output[0]) | Float (single-precision) |
| 139 | exec | K2Node_IfThenElse_8:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_6:`execute` (input[0]) | Exec |
| 140 | exec | K2Node_IfThenElse_8:`else` (output[1]) | Exec | K2Node_SetFieldsInStruct_7:`execute` (input[0]) | Exec |
| 141 | data | K2Node_VariableGet_11:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_1:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 142 | data | K2Node_VariableGet_60:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_7:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 143 | data | K2Node_VariableGet_39:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_6:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 144 | data | K2Node_SetFieldsInStruct_6:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (input[4]) | Float (double-precision) | K2Node_CallFunction_62:`ReturnValue` (output[0]) | Float (double-precision) |
| 145 | data | K2Node_VariableGet_61:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_15:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 146 | data | K2Node_BreakStruct_15:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[0]) | Vector | K2Node_PromotableOperator_37:`B` (input[1]) | Vector |
| 147 | data | K2Node_PromotableOperator_37:`ReturnValue_Z` (output[2]) | Float (double-precision) | K2Node_CallFunction_62:`A` (input[0]) | Float (double-precision) |
| 148 | exec | K2Node_CallFunction_80:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 149 | data | K2Node_CallFunction_80:`InString` (input[1]) | String | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | String |
| 150 | exec | K2Node_CallFunction_80:`then` (output[0]) | Exec | K2Node_CallFunction_63:`execute` (input[0]) | Exec |
| 151 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | String | K2Node_CallFunction_66:`ReturnValue` (output[0]) | String |
| 152 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`E` (input[4]) | String | K2Node_CallFunction_67:`ReturnValue` (output[0]) | String |
| 153 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`H` (input[7]) | String | K2Node_CallFunction_68:`ReturnValue` (output[0]) | String |
| 154 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`K` (input[10]) | String | K2Node_CallFunction_69:`ReturnValue` (output[0]) | String |
| 155 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`N` (input[13]) | String | K2Node_CallFunction_70:`ReturnValue` (output[0]) | String |
| 156 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`Q` (input[16]) | String | K2Node_CallFunction_71:`ReturnValue` (output[0]) | String |
| 157 | data | K2Node_VariableGet_62:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_16:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 158 | data | K2Node_BreakStruct_16:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean | K2Node_CallFunction_66:`InBool` (input[0]) | Boolean |
| 159 | data | K2Node_BreakStruct_16:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[1]) | Boolean | K2Node_CallFunction_67:`InBool` (input[0]) | Boolean |
| 160 | data | K2Node_BreakStruct_16:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[2]) | Boolean | K2Node_CallFunction_68:`InBool` (input[0]) | Boolean |
| 161 | data | K2Node_BreakStruct_16:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) | K2Node_CallFunction_69:`InDouble` (input[0]) | Float (double-precision) |
| 162 | data | K2Node_BreakStruct_16:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) | K2Node_CallFunction_70:`InDouble` (input[0]) | Float (double-precision) |
| 163 | data | K2Node_BreakStruct_16:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (output[5]) | Float (double-precision) | K2Node_CallFunction_71:`InDouble` (input[0]) | Float (double-precision) |
| 164 | data | K2Node_VariableGet_41:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_8:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 165 | exec | K2Node_SetFieldsInStruct_8:`execute` (input[0]) | Exec | K2Node_CallFunction_29:`then` (output[0]) | Exec |
| 166 | data | K2Node_SetFieldsInStruct_8:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (input[2]) | Float (double-precision) | K2Node_CallFunction_29:`ReturnValue` (output[1]) | Float (double-precision) |
| 167 | data | K2Node_VariableGet_64:`ActorLocation` (output[0]) | Vector | K2Node_CallFunction_29:`OwnerLocation` (input[2]) | Vector |
| 168 | data | K2Node_VariableGet_15:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_9:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 169 | data | K2Node_BreakStruct_9:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector | K2Node_CallFunction_29:`FrontEdgeLocation` (input[4]) | Vector |
| 170 | exec | K2Node_Knot_5:`OutputPin` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 171 | data | K2Node_VariableGet_66:`CapsuleHalfHeight` (output[0]) | Float (single-precision) | K2Node_CallFunction_29:`CapsuleHalfHeight` (input[3]) | Float (double-precision) |
| 172 | data | K2Node_PromotableOperator_41:`B` (input[1]) | Float (double-precision) | K2Node_VariableGet_55:`CapsuleHalfHeight` (output[0]) | Float (single-precision) |
| 173 | data | K2Node_PromotableOperator_41:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_42:`A` (input[0]) | Float (double-precision) |
| 174 | data | K2Node_IfThenElse_10:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean |
| 175 | exec | K2Node_IfThenElse_10:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_13:`execute` (input[0]) | Exec |
| 176 | exec | K2Node_IfThenElse_10:`else` (output[1]) | Exec | K2Node_IfThenElse_11:`execute` (input[0]) | Exec |
| 177 | data | K2Node_VariableGet_7:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_13:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 178 | data | K2Node_VariableGet_30:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_3:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 179 | data | K2Node_BreakStruct_3:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean |
| 180 | data | K2Node_BreakStruct_3:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean |
| 181 | data | K2Node_BreakStruct_3:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[2]) | Boolean | K2Node_CallFunction_81:`A` (input[0]) | Boolean |
| 182 | data | K2Node_BreakStruct_3:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) | K2Node_CallFunction_82:`Value` (input[0]) | Float (double-precision) |
| 183 | data | K2Node_BreakStruct_3:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) | K2Node_PromotableOperator_46:`A` (input[0]) | Float (double-precision) |
| 184 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`C` (input[2]) | Boolean | K2Node_CallFunction_81:`ReturnValue` (output[0]) | Boolean |
| 185 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`D` (input[3]) | Boolean | K2Node_CallFunction_82:`ReturnValue` (output[0]) | Boolean |
| 186 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`E` (input[4]) | Boolean | K2Node_PromotableOperator_46:`ReturnValue` (output[0]) | Boolean |
| 187 | data | K2Node_CallFunction_63:`InString` (input[1]) | String | K2Node_GetEnumeratorNameAsString_0:`ReturnValue` (output[0]) | String |
| 188 | data | K2Node_VariableGet_70:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_20:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 189 | data | K2Node_BreakStruct_20:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_GetEnumeratorNameAsString_0:`Enumerator` (input[0]) | E_TraversalActionType Enum |
| 190 | data | K2Node_IfThenElse_11:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`ReturnValue` (output[0]) | Boolean |
| 191 | exec | K2Node_IfThenElse_11:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_0:`execute` (input[0]) | Exec |
| 192 | exec | K2Node_IfThenElse_11:`else` (output[1]) | Exec | K2Node_IfThenElse_9:`execute` (input[0]) | Exec |
| 193 | data | K2Node_VariableGet_27:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_0:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 194 | data | K2Node_VariableGet_76:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_22:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 195 | data | K2Node_BreakStruct_22:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`A` (input[0]) | Boolean |
| 196 | data | K2Node_BreakStruct_22:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`B` (input[1]) | Boolean |
| 197 | data | K2Node_BreakStruct_22:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[2]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`C` (input[2]) | Boolean |
| 198 | data | K2Node_BreakStruct_22:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) | K2Node_CallFunction_83:`Value` (input[0]) | Float (double-precision) |
| 199 | data | K2Node_BreakStruct_22:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) | K2Node_PromotableOperator_48:`A` (input[0]) | Float (double-precision) |
| 200 | data | K2Node_BreakStruct_22:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (output[5]) | Float (double-precision) | K2Node_PromotableOperator_51:`A` (input[0]) | Float (double-precision) |
| 201 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`D` (input[3]) | Boolean | K2Node_CallFunction_83:`ReturnValue` (output[0]) | Boolean |
| 202 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`E` (input[4]) | Boolean | K2Node_PromotableOperator_48:`ReturnValue` (output[0]) | Boolean |
| 203 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`F` (input[5]) | Boolean | K2Node_PromotableOperator_51:`ReturnValue` (output[0]) | Boolean |
| 204 | data | K2Node_IfThenElse_9:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 205 | exec | K2Node_IfThenElse_9:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_12:`execute` (input[0]) | Exec |
| 206 | exec | K2Node_IfThenElse_9:`else` (output[1]) | Exec | K2Node_SetFieldsInStruct_9:`execute` (input[0]) | Exec |
| 207 | data | K2Node_VariableGet_77:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_12:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 208 | data | K2Node_VariableGet_71:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_19:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 209 | data | K2Node_BreakStruct_19:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean |
| 210 | data | K2Node_BreakStruct_19:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[1]) | Float (double-precision) | K2Node_CallFunction_78:`Value` (input[0]) | Float (double-precision) |
| 211 | data | K2Node_BreakStruct_19:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[2]) | Float (double-precision) | K2Node_PromotableOperator_50:`A` (input[0]) | Float (double-precision) |
| 212 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean | K2Node_CallFunction_78:`ReturnValue` (output[0]) | Boolean |
| 213 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`C` (input[2]) | Boolean | K2Node_PromotableOperator_50:`ReturnValue` (output[0]) | Boolean |
| 214 | data | K2Node_VariableGet_72:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_9:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 215 | data | K2Node_VariableSet_0:`DrawDebugLevel` (input[1]) | Integer | K2Node_VariableGet_83:`Draw Debug ` (output[0]) | Integer |
| 216 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 217 | data | K2Node_VariableSet_1:`DrawDebugDuration` (input[1]) | Float (double-precision) | K2Node_VariableGet_84:`Debug Duration` (output[0]) | Float (double-precision) |
| 218 | data | K2Node_VariableGet_16:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_8:`A` (input[0]) | Integer |
| 219 | data | K2Node_VariableGet_17:`DrawDebugDuration` (output[0]) | Float (double-precision) | K2Node_CallFunction_21:`DrawTime` (input[12]) | Float (single-precision) |
| 220 | data | K2Node_Select_5:`Option 1` (input[1]) | EDrawDebugTrace Enum | K2Node_VariableGet_88:`DebugType` (output[0]) | EDrawDebugTrace Enum |
| 221 | data | K2Node_Select_5:`Index` (input[2]) | Boolean | K2Node_PromotableOperator_8:`ReturnValue` (output[0]) | Boolean |
| 222 | data | K2Node_Select_5:`ReturnValue` (output[0]) | EDrawDebugTrace Enum | K2Node_CallFunction_21:`DrawDebugType` (input[8]) | EDrawDebugTrace Enum |
| 223 | data | K2Node_VariableGet_79:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_2:`A` (input[0]) | Integer |
| 224 | data | K2Node_VariableGet_13:`DrawDebugDuration` (output[0]) | Float (double-precision) | K2Node_CallFunction_19:`Duration` (input[5]) | Float (single-precision) |
| 225 | data | K2Node_VariableGet_12:`DrawDebugDuration` (output[0]) | Float (double-precision) | K2Node_CallFunction_18:`Duration` (input[5]) | Float (single-precision) |
| 226 | data | K2Node_VariableGet_19:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_9:`A` (input[0]) | Integer |
| 227 | data | K2Node_Select_6:`Option 1` (input[1]) | EDrawDebugTrace Enum | K2Node_VariableGet_38:`DebugType` (output[0]) | EDrawDebugTrace Enum |
| 228 | data | K2Node_Select_6:`Index` (input[2]) | Boolean | K2Node_PromotableOperator_9:`ReturnValue` (output[0]) | Boolean |
| 229 | data | K2Node_VariableGet_21:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_11:`A` (input[0]) | Integer |
| 230 | data | K2Node_Select_7:`Option 1` (input[1]) | EDrawDebugTrace Enum | K2Node_VariableGet_80:`DebugType` (output[0]) | EDrawDebugTrace Enum |
| 231 | data | K2Node_Select_7:`Index` (input[2]) | Boolean | K2Node_PromotableOperator_11:`ReturnValue` (output[0]) | Boolean |
| 232 | data | K2Node_VariableGet_49:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_7:`A` (input[0]) | Integer |
| 233 | data | K2Node_Select_4:`Option 1` (input[1]) | EDrawDebugTrace Enum | K2Node_VariableGet_22:`DebugType` (output[0]) | EDrawDebugTrace Enum |
| 234 | data | K2Node_Select_4:`Index` (input[2]) | Boolean | K2Node_PromotableOperator_7:`ReturnValue` (output[0]) | Boolean |
| 235 | data | K2Node_VariableGet_42:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_2:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 236 | data | K2Node_SetFieldsInStruct_2:`HitComponent_68_EBCBFE6F45F585869177C0B80CF2CBF3` (input[2]) | Primitive Component Object Reference | K2Node_CallFunction_27:`HitComponent` (output[10]) | Primitive Component Object Reference |
| 237 | exec | K2Node_DynamicCast_1:`execute` (input[0]) | Exec | K2Node_CallFunction_24:`then` (output[0]) | Exec |
| 238 | data | K2Node_DynamicCast_1:`Object` (input[1]) | Object Reference | K2Node_BreakStruct_2:`SelectedAnim` (output[0]) | Object Reference |
| 239 | exec | K2Node_DynamicCast_1:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_11:`execute` (input[0]) | Exec |
| 240 | exec | K2Node_DynamicCast_1:`CastFailed` (output[1]) | Exec | K2Node_CallFunction_25:`execute` (input[0]) | Exec |
| 241 | data | K2Node_DynamicCast_1:`AsAnim Montage` (output[2]) | Anim Montage Object Reference | K2Node_SetFieldsInStruct_11:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (input[2]) | Anim Montage Object Reference |
| 242 | data | K2Node_BreakStruct_2:`PoseSearchBlueprintResult` (input[0]) | Pose Search Blueprint Result Structure (by ref) | K2Node_CallFunction_42:`Result` (output[0]) | Pose Search Blueprint Result Structure |
| 243 | data | K2Node_BreakStruct_2:`SelectedTime` (output[1]) | Float (single-precision) | K2Node_SetFieldsInStruct_11:`StartTime_76_4FA49F3344FEA4D96254CDB1FC1F017C` (input[3]) | Float (double-precision) |
| 244 | data | K2Node_BreakStruct_2:`WantedPlayRate` (output[3]) | Float (single-precision) | K2Node_SetFieldsInStruct_11:`PlayRate_74_00E9AF42469278FFB8DE808171FD4ABF` (input[4]) | Float (double-precision) |
| 245 | data | K2Node_CallFunction_23:`self` (input[0]) | Skeletal Mesh Component Object Reference | K2Node_VariableGet_1:`Mesh` (output[0]) | Skeletal Mesh Component Object Reference |
| 246 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Anim Instance Object Reference | K2Node_CallFunction_42:`AnimInstance` (input[0]) | Anim Instance Object Reference |
| 247 | data | K2Node_CallFunction_42:`AssetsToSearch` (input[1]) | Array of Object References | K2Node_VariableGet_51:`ValidMontages` (output[0]) | Array of Anim Montage Object References |
| 248 | data | K2Node_CallFunction_3:`Z` (input[0]) | Vector (by ref) | K2Node_BreakStruct_0:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (output[1]) | Vector |
| 249 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_31:`Rotation` (input[1]) | Rotator |
| 250 | data | K2Node_CallFunction_31:`Location` (input[0]) | Vector | K2Node_BreakStruct_0:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[0]) | Vector |
| 251 | data | K2Node_CallFunction_31:`ReturnValue` (output[0]) | Transform | K2Node_CallFunction_24:`InteractionTransform` (input[2]) | Transform |
| 252 | data | K2Node_BreakStruct_0:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_78:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure |
| 253 | exec | K2Node_CallFunction_24:`execute` (input[0]) | Exec | K2Node_DynamicCast_0:`then` (output[0]) | Exec |
| 254 | data | K2Node_CallFunction_24:`self` (input[1]) | BPI Interaction Transform Interface | K2Node_DynamicCast_0:`AsBPI Interaction Transform` (output[2]) | BPI Interaction Transform Interface |
| 255 | exec | K2Node_DynamicCast_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 256 | data | K2Node_DynamicCast_0:`Object` (input[1]) | Object Reference | K2Node_CallFunction_43:`ReturnValue` (output[0]) | Anim Instance Object Reference |
| 257 | data | K2Node_CallFunction_43:`self` (input[0]) | Skeletal Mesh Component Object Reference | K2Node_VariableGet_10:`Mesh` (output[0]) | Skeletal Mesh Component Object Reference |
| 258 | data | K2Node_VariableGet_4:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_4:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 259 | data | K2Node_BreakStruct_4:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_EnumInequality_0:`A` (input[0]) | E_TraversalActionType Enum |
| 260 | data | K2Node_EnumInequality_0:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 261 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 262 | exec | K2Node_FunctionResult_4:`execute` (input[0]) | Exec | K2Node_CallFunction_25:`then` (output[0]) | Exec |
| 263 | exec | K2Node_CallFunction_20:`execute` (input[0]) | Exec | K2Node_VariableSet_7:`then` (output[0]) | Exec |
| 264 | exec | K2Node_CallFunction_20:`then` (output[0]) | Exec | K2Node_CallFunction_17:`execute` (input[0]) | Exec |
| 265 | data | K2Node_VariableGet_68:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_VariableSet_7:`TraversalResult` (input[1]) | S Traversal Check Result Structure |
| 266 | data | K2Node_VariableGet_74:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_11:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 267 | exec | K2Node_SetFieldsInStruct_11:`then` (output[0]) | Exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec |
| 268 | data | K2Node_VariableGet_75:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_BreakStruct_12:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 269 | exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec | K2Node_VariableSet_8:`then` (output[0]) | Exec |
| 270 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_PromotableOperator_4:`ReturnValue` (output[0]) | Boolean |
| 271 | data | K2Node_VariableGet_81:`DrawDebugLevel` (output[0]) | Integer | K2Node_PromotableOperator_4:`A` (input[0]) | Integer |
| 272 | exec | K2Node_FunctionResult_6:`execute` (input[0]) | Exec | K2Node_Knot_7:`OutputPin` (output[0]) | Exec |
| 273 | data | K2Node_Knot_9:`InputPin` (input[0]) | Vector | K2Node_Knot_10:`OutputPin` (output[0]) | Vector |
| 274 | data | K2Node_Knot_10:`InputPin` (input[0]) | Vector | K2Node_CallFunction_27:`ImpactPoint` (output[5]) | Vector |
| 275 | exec | K2Node_FunctionResult_5:`execute` (input[0]) | Exec | K2Node_CallFunction_17:`then` (output[0]) | Exec |
| 276 | exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec | K2Node_EvaluateChooser2_0:`execute` (output[0]) | Exec |
| 277 | data | K2Node_VariableSet_8:`ValidMontages` (input[1]) | Array of Anim Montage Object References | K2Node_EvaluateChooser2_0:`Result` (output[2]) | Array of Anim Montage Object References |
| 278 | data | K2Node_VariableGet_87:`Inputs` (output[0]) | S Traversal Check Inputs Structure | K2Node_BreakStruct_18:`S_TraversalCheckInputs` (input[0]) | S Traversal Check Inputs Structure (by ref) |
| 279 | data | K2Node_BreakStruct_18:`TraceOriginOffset_7_2757E2FF43A7611D7F46EE9AAA15F8C0` (output[2]) | Vector | K2Node_PromotableOperator_3:`B` (input[1]) | Vector |
| 280 | data | K2Node_BreakStruct_18:`TraceRadius_10_FF044CA546FFD12BAA4D4E93460A273A` (output[4]) | Float (double-precision) | K2Node_CallFunction_21:`Radius` (input[3]) | Float (single-precision) |
| 281 | data | K2Node_BreakStruct_18:`TraceHalfHeight_12_019A16DE47BB8535C3C0CF8AA6E355EB` (output[5]) | Float (double-precision) | K2Node_CallFunction_21:`HalfHeight` (input[4]) | Float (single-precision) |
| 282 | data | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_21:`Start` (input[1]) | Vector |
| 283 | data | K2Node_CallFunction_17:`TraversalRep` (input[2]) | S Traversal Check Result Structure | K2Node_VariableGet_0:`TraversalResult` (output[0]) | S Traversal Check Result Structure |
| 284 | data | K2Node_VariableGet_85:`TryVaultEverything` (output[0]) | Boolean | K2Node_IfThenElse_13:`Condition` (input[1]) | Boolean |
| 285 | exec | K2Node_IfThenElse_13:`then` (output[0]) | Exec | K2Node_CallFunction_34:`execute` (input[0]) | Exec |
| 286 | exec | K2Node_IfThenElse_13:`else` (output[1]) | Exec | K2Node_FunctionResult_7:`execute` (input[0]) | Exec |
| 287 | data | K2Node_CallFunction_21:`OutHit` (output[1]) | Hit Result Structure | K2Node_CallFunction_27:`Hit` (input[0]) | Hit Result Structure (by ref) |
| 288 | exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec | K2Node_IfThenElse_15:`else` (output[1]) | Exec |
| 289 | exec | K2Node_CallFunction_29:`execute` (input[0]) | Exec | K2Node_Knot_14:`OutputPin` (output[0]) | Exec |
| 290 | data | K2Node_CallFunction_34:`StructRef` (input[2]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_89:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure |
| 291 | exec | K2Node_CallFunction_34:`then` (output[0]) | Exec | K2Node_IfThenElse_15:`execute` (input[0]) | Exec |
| 292 | data | K2Node_CallFunction_34:`FinalTraversal` (output[1]) | S Traversal Check Result Structure | K2Node_BreakStruct_10:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 293 | data | K2Node_CallFunction_34:`Success` (output[2]) | Boolean | K2Node_IfThenElse_15:`Condition` (input[1]) | Boolean |
| 294 | exec | K2Node_IfThenElse_15:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_15:`execute` (input[0]) | Exec |
| 295 | exec | K2Node_VariableSet_12:`execute` (input[0]) | Exec | K2Node_SetFieldsInStruct_15:`then` (output[0]) | Exec |
| 296 | data | K2Node_CallFunction_36:`A` (input[0]) | Vector | K2Node_VariableGet_9:`Velocity` (output[0]) | Vector |
| 297 | data | K2Node_CallFunction_36:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_MakeStruct_0:`Speed_12_7B2F6B2946E5852C3FB47E80642F1F46` (input[9]) | Float (double-precision) |
| 298 | data | K2Node_VariableGet_9:`self` (input[0]) | Movement Component Object Reference | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference |
| 299 | data | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_2:`self` (input[0]) | Character Movement Component Object Reference |
| 300 | data | K2Node_VariableGet_6:`Gait` (output[0]) | E_Gait Enum | K2Node_MakeStruct_0:`Gait_15_00BB4D6246CE4D99490807AAB3792C91` (input[8]) | E_Gait Enum |
| 301 | data | K2Node_MakeStruct_0:`ActionType_3_18E96CC94880BFEFDC529CA9084C7794` (input[0]) | E_TraversalActionType Enum | K2Node_BreakStruct_12:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum |
| 302 | data | K2Node_MakeStruct_0:`HasFrontLedge_19_52F8C45A46BED06CD777A5A6EFBB34F4` (input[1]) | Boolean | K2Node_BreakStruct_12:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[1]) | Boolean |
| 303 | data | K2Node_MakeStruct_0:`HasBackLedge_20_9D55861C4948BF48E881ECA3E3805530` (input[2]) | Boolean | K2Node_BreakStruct_12:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[2]) | Boolean |
| 304 | data | K2Node_MakeStruct_0:`HasBackFloor_21_F68D405E481F582DB3E2AA9355C0C405` (input[3]) | Boolean | K2Node_BreakStruct_12:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[3]) | Boolean |
| 305 | data | K2Node_MakeStruct_0:`ObstacleHeight_6_E759F92D423D05AD1DDE4CA66F6F1500` (input[4]) | Float (double-precision) | K2Node_BreakStruct_12:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[4]) | Float (double-precision) |
| 306 | data | K2Node_MakeStruct_0:`ObstacleDepth_14_BD8858FC4AED728E870ED28C69562B88` (input[5]) | Float (double-precision) | K2Node_BreakStruct_12:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[5]) | Float (double-precision) |
| 307 | data | K2Node_MakeStruct_0:`BackLedgeHeight_28_5615150C48092DA79C69C89831F5B95C` (input[6]) | Float (double-precision) | K2Node_BreakStruct_12:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (output[6]) | Float (double-precision) |
| 308 | data | K2Node_MakeStruct_0:`MovementMode_24_44989D3F44E046AE98C6A9BBD4F50600` (input[7]) | EMovementMode Enum | K2Node_VariableGet_2:`MovementMode` (output[0]) | EMovementMode Enum |
| 309 | data | K2Node_MakeStruct_0:`S_TraversalChooserInputs` (output[0]) | S Traversal Chooser Inputs Structure | K2Node_EvaluateChooser2_0:`S_TraversalChooserInputs` (input[1]) | S Traversal Chooser Inputs Structure (by ref) |
| 310 | exec | K2Node_EvaluateChooser2_0:`execute` (input[0]) | Exec | K2Node_SetFieldsInStruct_10:`then` (output[0]) | Exec |
| 311 | data | K2Node_EvaluateChooser2_0:`S_TraversalChooserOutputs` (output[1]) | S Traversal Chooser Outputs Structure | K2Node_BreakStruct_1:`S_TraversalChooserOutputs` (input[0]) | S Traversal Chooser Outputs Structure (by ref) |
| 312 | data | K2Node_VariableGet_73:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_10:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 313 | data | K2Node_VariableGet_73:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_CallFunction_35:`Traversal` (input[2]) | S Traversal Check Result Structure |
| 314 | exec | K2Node_SetFieldsInStruct_10:`execute` (input[0]) | Exec | K2Node_CallFunction_35:`then` (output[0]) | Exec |
| 315 | data | K2Node_SetFieldsInStruct_10:`ActionType_2_96B748004D5339073D1AB49946EAF925` (input[2]) | E_TraversalActionType Enum | K2Node_CallFunction_35:`ActionType` (output[1]) | E_TraversalActionType Enum |
| 316 | exec | K2Node_Knot_13:`OutputPin` (output[0]) | Exec | K2Node_CallFunction_35:`execute` (input[0]) | Exec |
| 317 | exec | K2Node_Knot_14:`InputPin` (input[0]) | Exec | K2Node_Knot_15:`OutputPin` (output[0]) | Exec |
| 318 | data | K2Node_VariableGet_90:`SkipBack` (output[0]) | Boolean | K2Node_IfThenElse_16:`Condition` (input[1]) | Boolean |
| 319 | exec | K2Node_IfThenElse_16:`then` (output[0]) | Exec | K2Node_Knot_15:`InputPin` (input[0]) | Exec |
| 320 | data | K2Node_VariableGet_93:`TraversalCheckResult` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_15:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 321 | data | K2Node_SetFieldsInStruct_15:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (input[2]) | Boolean | K2Node_BreakStruct_10:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean |
| 322 | data | K2Node_SetFieldsInStruct_15:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (input[3]) | Vector | K2Node_BreakStruct_10:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (output[1]) | Vector |
| 323 | data | K2Node_SetFieldsInStruct_15:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (input[4]) | Vector | K2Node_BreakStruct_10:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (output[2]) | Vector |
| 324 | data | K2Node_SetFieldsInStruct_15:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (input[5]) | Boolean | K2Node_BreakStruct_10:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[3]) | Boolean |
| 325 | data | K2Node_SetFieldsInStruct_15:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (input[6]) | Vector | K2Node_BreakStruct_10:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (output[4]) | Vector |
| 326 | data | K2Node_SetFieldsInStruct_15:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (input[7]) | Vector | K2Node_BreakStruct_10:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (output[5]) | Vector |

## CanSprint (20 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_BreakStruct_0:`WantsToSprint_1_840C190D4B23289C5C46E0B5A4C5C936` (output[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean | K2Node_BreakStruct_0:`WantsToSprint_1_840C190D4B23289C5C46E0B5A4C5C936` (output[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean | K2Node_Select_0:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_VariableGet_2:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_3:`self` (input[0]) | Character Movement Component Object Reference |
| 6 | data | K2Node_VariableGet_3:`bOrientRotationToMovement` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |
| 7 | data | K2Node_Select_0:`Option 0` (input[0]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CallFunction_1:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_1:`CharOwner` (output[0]) | Character Object Reference |
| 9 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_2:`A` (input[0]) | Rotator |
| 10 | data | K2Node_CallFunction_2:`B` (input[1]) | Rotator | K2Node_CallFunction_53:`ReturnValue` (output[0]) | Rotator |
| 11 | data | K2Node_CallFunction_2:`ReturnValue_Yaw` (output[2]) | Float (single-precision) | K2Node_CallFunction_5:`A` (input[0]) | Float (double-precision) |
| 12 | data | K2Node_CallFunction_53:`InVec` (input[0]) | Vector | K2Node_Select_1:`ReturnValue` (output[0]) | Vector |
| 13 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 14 | data | K2Node_VariableGet_4:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_BreakStruct_0:`CharacterInputState` (input[0]) | Character Input State Structure (by ref) |
| 15 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_0:`self` (input[0]) | Character Movement Component Object Reference |
| 16 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Vector | K2Node_Select_1:`Option 0` (input[0]) | Vector |
| 17 | data | K2Node_CallFunction_23:`self` (input[0]) | Pawn Object Reference | K2Node_VariableGet_5:`CharOwner` (output[0]) | Character Object Reference |
| 18 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Vector | K2Node_Select_1:`Option 1` (input[1]) | Vector |
| 19 | data | K2Node_CallFunction_4:`self` (input[0]) | Pawn Object Reference | K2Node_VariableGet_5:`CharOwner` (output[0]) | Character Object Reference |
| 20 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Boolean | K2Node_Select_1:`Index` (input[2]) | Boolean |

## HasMovementInputVector (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CallFunction_23:`self` (input[0]) | Pawn Object Reference | K2Node_VariableGet_0:`CharOwner` (output[0]) | Character Object Reference |
| 4 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Vector | K2Node_PromotableOperator_2:`A` (input[0]) | Vector |

## UpdatedMovementSimulated (17 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_1:`then_0` (output[0]) | Exec |
| 3 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 4 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 5 | data | K2Node_VariableGet_7:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_2:`self` (input[0]) | Nav Movement Component Object Reference |
| 6 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_VariableSet_3:`IsMovingOnGround` (input[1]) | Boolean |
| 7 | exec | K2Node_VariableSet_3:`then` (output[0]) | Exec | K2Node_ExecutionSequence_1:`execute` (input[0]) | Exec |
| 8 | exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_1:`then_1` (output[1]) | Exec |
| 9 | data | K2Node_VariableSet_2:`WasMovingOnGroundLastFrame_Simulated` (input[1]) | Boolean | K2Node_VariableGet_5:`IsMovingOnGround` (output[0]) | Boolean |
| 10 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_VariableGet_9:`IsMovingOnGround` (output[0]) | Boolean |
| 11 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec |
| 12 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_CallFunction_7:`execute` (input[0]) | Exec |
| 13 | data | K2Node_CallFunction_6:`LandVelocity` (input[2]) | Vector | K2Node_VariableGet_0:`OldVelocity` (output[0]) | Vector |
| 14 | data | K2Node_CallFunction_7:`GroundSpeedBeforeJump` (input[2]) | Float (double-precision) | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Float (double-precision) |
| 15 | data | K2Node_VariableGet_2:`WasMovingOnGroundLastFrame_Simulated` (output[0]) | Boolean | K2Node_PromotableOperator_1:`B` (input[1]) | Boolean |
| 16 | data | K2Node_PromotableOperator_1:`A` (input[0]) | Boolean | K2Node_VariableGet_6:`IsMovingOnGround` (output[0]) | Boolean |
| 17 | data | K2Node_CallFunction_10:`A` (input[0]) | Vector | K2Node_VariableGet_1:`OldVelocity` (output[0]) | Vector |

## UpdateReferences (21 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Actor Object Reference | K2Node_DynamicCast_1:`Object` (input[1]) | Object Reference |
| 3 | exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec | K2Node_VariableSet_7:`then` (output[0]) | Exec |
| 4 | data | K2Node_VariableSet_8:`CharacterMovement` (input[1]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_5:`LocomotionComp` (output[0]) | ACFCharacter Movement Component Object Reference |
| 5 | exec | K2Node_VariableSet_8:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 6 | data | K2Node_CallFunction_3:`self` (input[0]) | Actor Object Reference | K2Node_Knot_3:`OutputPin` (output[0]) | ACFCharacter Object Reference |
| 7 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Motion Warping Component Object Reference | K2Node_VariableSet_1:`MotionWarping` (input[1]) | Motion Warping Component Object Reference |
| 8 | exec | K2Node_VariableSet_1:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 9 | exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec | K2Node_DynamicCast_1:`then` (output[0]) | Exec |
| 10 | data | K2Node_VariableSet_7:`CharOwner` (input[1]) | Character Object Reference | K2Node_Knot_0:`OutputPin` (output[0]) | ACFCharacter Object Reference |
| 11 | data | K2Node_VariableSet_4:`Mesh` (input[1]) | Skeletal Mesh Component Object Reference | K2Node_VariableGet_1:`Mesh` (output[0]) | Skeletal Mesh Component Object Reference |
| 12 | exec | K2Node_VariableSet_4:`then` (output[0]) | Exec | K2Node_VariableSet_9:`execute` (input[0]) | Exec |
| 13 | data | K2Node_VariableGet_1:`self` (input[0]) | Character Object Reference | K2Node_Knot_1:`OutputPin` (output[0]) | ACFCharacter Object Reference |
| 14 | data | K2Node_VariableSet_9:`CapsuleComponent` (input[1]) | Capsule Collision Object Reference | K2Node_VariableGet_3:`CapsuleComponent` (output[0]) | Capsule Collision Object Reference |
| 15 | data | K2Node_VariableGet_3:`self` (input[0]) | Character Object Reference | K2Node_Knot_2:`OutputPin` (output[0]) | ACFCharacter Object Reference |
| 16 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_DynamicCast_1:`execute` (input[0]) | Exec |
| 17 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_VariableGet_5:`self` (input[0]) | ACFCharacter Object Reference |
| 18 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_Knot_3:`InputPin` (input[0]) | ACFCharacter Object Reference |
| 19 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_Knot_2:`InputPin` (input[0]) | ACFCharacter Object Reference |
| 20 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_Knot_1:`InputPin` (input[0]) | ACFCharacter Object Reference |
| 21 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_Knot_0:`InputPin` (input[0]) | ACFCharacter Object Reference |

## CalculateMaxCrouchSpeed (24 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_1:`self` (input[0]) | Movement Component Object Reference |
| 3 | data | K2Node_VariableGet_1:`Velocity` (output[0]) | Vector | K2Node_CallFunction_23:`Velocity` (input[0]) | Vector (by ref) |
| 4 | data | K2Node_CallFunction_23:`BaseRotation` (input[1]) | Rotator (by ref) | K2Node_CallFunction_24:`ReturnValue` (output[0]) | Rotator |
| 5 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_CallFunction_29:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_24:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_2:`CharOwner` (output[0]) | Character Object Reference |
| 7 | data | K2Node_CallFunction_29:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_2:`InTime` (input[1]) | Float (single-precision) |
| 8 | data | K2Node_VariableGet_6:`StrafeSpeedMapCurve` (output[0]) | Curve Float Object Reference | K2Node_CallFunction_2:`self` (input[0]) | Curve Float Object Reference |
| 9 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_Select_2:`Option 0` (input[0]) | Float (single-precision) |
| 10 | data | K2Node_CallFunction_4:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_4:`StrafeSpeedMap` (output[0]) | Float (single-precision) |
| 11 | data | K2Node_CallFunction_4:`OutRangeA` (input[3]) | Float (double-precision) | K2Node_VariableGet_5:`CrouchSpeeds_X` (output[0]) | Float (double-precision) |
| 12 | data | K2Node_CallFunction_4:`OutRangeB` (input[4]) | Float (double-precision) | K2Node_VariableGet_5:`CrouchSpeeds_Y` (output[1]) | Float (double-precision) |
| 13 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`A` (input[0]) | Float (double-precision) |
| 14 | data | K2Node_CallFunction_5:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_4:`StrafeSpeedMap` (output[0]) | Float (single-precision) |
| 15 | data | K2Node_CallFunction_5:`OutRangeA` (input[3]) | Float (double-precision) | K2Node_VariableGet_5:`CrouchSpeeds_Y` (output[1]) | Float (double-precision) |
| 16 | data | K2Node_CallFunction_5:`OutRangeB` (input[4]) | Float (double-precision) | K2Node_VariableGet_5:`CrouchSpeeds_Z` (output[2]) | Float (double-precision) |
| 17 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`B` (input[1]) | Float (double-precision) |
| 18 | data | K2Node_CallFunction_7:`bPickA` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 19 | data | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) |
| 20 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 21 | data | K2Node_VariableSet_0:`StrafeSpeedMap` (input[1]) | Float (single-precision) | K2Node_Select_2:`ReturnValue` (output[0]) | Float (single-precision) |
| 22 | data | K2Node_VariableGet_12:`StrafeSpeedMap` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 23 | data | K2Node_VariableGet_3:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_7:`self` (input[0]) | Character Movement Component Object Reference |
| 24 | data | K2Node_VariableGet_7:`bOrientRotationToMovement` (output[0]) | Boolean | K2Node_Select_2:`Index` (input[2]) | Boolean |

## CalculateMaxSpeed (28 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_1:`self` (input[0]) | Movement Component Object Reference |
| 3 | data | K2Node_VariableGet_1:`Velocity` (output[0]) | Vector | K2Node_CallFunction_23:`Velocity` (input[0]) | Vector (by ref) |
| 4 | data | K2Node_CallFunction_23:`BaseRotation` (input[1]) | Rotator (by ref) | K2Node_CallFunction_24:`ReturnValue` (output[0]) | Rotator |
| 5 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_CallFunction_29:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_24:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_5:`CharOwner` (output[0]) | Character Object Reference |
| 7 | data | K2Node_CallFunction_29:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_2:`InTime` (input[1]) | Float (single-precision) |
| 8 | data | K2Node_VariableGet_6:`StrafeSpeedMapCurve` (output[0]) | Curve Float Object Reference | K2Node_CallFunction_2:`self` (input[0]) | Curve Float Object Reference |
| 9 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_Select_2:`Option 1` (input[1]) | Float (single-precision) |
| 10 | data | K2Node_CallFunction_4:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_4:`StrafeSpeedMap` (output[0]) | Float (single-precision) |
| 11 | data | K2Node_CallFunction_4:`OutRangeA` (input[3]) | Float (double-precision) | K2Node_Select_0:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 12 | data | K2Node_CallFunction_4:`OutRangeB` (input[4]) | Float (double-precision) | K2Node_Select_0:`ReturnValue_Y` (output[1]) | Float (double-precision) |
| 13 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`A` (input[0]) | Float (double-precision) |
| 14 | data | K2Node_CallFunction_5:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_4:`StrafeSpeedMap` (output[0]) | Float (single-precision) |
| 15 | data | K2Node_CallFunction_5:`OutRangeA` (input[3]) | Float (double-precision) | K2Node_Select_0:`ReturnValue_Y` (output[1]) | Float (double-precision) |
| 16 | data | K2Node_CallFunction_5:`OutRangeB` (input[4]) | Float (double-precision) | K2Node_Select_0:`ReturnValue_Z` (output[2]) | Float (double-precision) |
| 17 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`B` (input[1]) | Float (double-precision) |
| 18 | data | K2Node_CallFunction_7:`bPickA` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 19 | data | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) |
| 20 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 21 | data | K2Node_VariableSet_0:`StrafeSpeedMap` (input[1]) | Float (single-precision) | K2Node_Select_2:`ReturnValue` (output[0]) | Float (single-precision) |
| 22 | data | K2Node_VariableGet_12:`StrafeSpeedMap` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 23 | data | K2Node_Select_0:`NewEnumerator0` (input[0]) | Vector | K2Node_VariableGet_9:`WalkSpeeds` (output[0]) | Vector |
| 24 | data | K2Node_Select_0:`NewEnumerator1` (input[1]) | Vector | K2Node_VariableGet_10:`RunSpeeds` (output[0]) | Vector |
| 25 | data | K2Node_Select_0:`NewEnumerator2` (input[2]) | Vector | K2Node_VariableGet_11:`SprintSpeeds` (output[0]) | Vector |
| 26 | data | K2Node_Select_0:`Index` (input[3]) | E_Gait Enum | K2Node_VariableGet_8:`Gait` (output[0]) | E_Gait Enum |
| 27 | data | K2Node_VariableGet_3:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_2:`self` (input[0]) | Character Movement Component Object Reference |
| 28 | data | K2Node_Select_2:`Index` (input[2]) | Boolean | K2Node_VariableGet_2:`bUseControllerDesiredRotation` (output[0]) | Boolean |

## CalculateGroundFriction (7 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_Select_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_VariableGet_14:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_2:`self` (input[0]) | Movement Component Object Reference |
| 4 | data | K2Node_Select_0:`NewEnumerator2` (input[2]) | Float (double-precision) | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_Select_0:`Index` (input[3]) | E_Gait Enum | K2Node_VariableGet_1:`Gait` (output[0]) | E_Gait Enum |
| 6 | data | K2Node_CallFunction_8:`Value` (input[0]) | Float (double-precision) | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) |
| 7 | data | K2Node_VariableGet_2:`Velocity` (output[0]) | Vector | K2Node_CallFunction_2:`A` (input[0]) | Vector |

## CalculateBrakingFriction (5 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_0:`bPickA` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_VariableGet_14:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_3:`self` (input[0]) | Character Movement Component Object Reference |
| 5 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Vector | K2Node_PromotableOperator_1:`A` (input[0]) | Vector |

## CalculateBrakingDeceleration (3 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_Select_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |

## CalculateMaxAcceleration (7 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_Select_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_VariableGet_14:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_2:`self` (input[0]) | Movement Component Object Reference |
| 4 | data | K2Node_Select_0:`NewEnumerator2` (input[2]) | Float (double-precision) | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_Select_0:`Index` (input[3]) | E_Gait Enum | K2Node_VariableGet_1:`Gait` (output[0]) | E_Gait Enum |
| 6 | data | K2Node_CallFunction_8:`Value` (input[0]) | Float (double-precision) | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) |
| 7 | data | K2Node_VariableGet_2:`Velocity` (output[0]) | Vector | K2Node_CallFunction_2:`A` (input[0]) | Vector |

## GetDesiredGait (46 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_5:`execute` (input[0]) | Exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec |
| 3 | data | K2Node_CallFunction_7:`A` (input[0]) | Vector 2D Structure | K2Node_VariableGet_7:`InputVector` (output[0]) | Vector 2D Structure |
| 4 | data | K2Node_VariableGet_3:`AnalogWalk/RunThreshold` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_3:`B` (input[1]) | Float (double-precision) |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_1:`NewEnumerator1` (input[1]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_1:`NewEnumerator3` (input[3]) | Boolean |
| 9 | data | K2Node_CallFunction_4:`A` (input[0]) | Vector 2D Structure | K2Node_VariableGet_7:`InputVector` (output[0]) | Vector 2D Structure |
| 10 | data | K2Node_VariableGet_6:`AnalogWalk/RunThreshold` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) |
| 11 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_MacroInstance_0:`Is Valid` (output[0]) | Exec |
| 12 | data | K2Node_VariableSet_0:`FullMovementInput` (input[1]) | Boolean | K2Node_Select_1:`ReturnValue` (output[0]) | Boolean |
| 13 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec |
| 14 | data | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Boolean |
| 15 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec |
| 16 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec |
| 17 | data | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean | K2Node_VariableGet_11:`FullMovementInput` (output[0]) | Boolean |
| 18 | exec | K2Node_IfThenElse_5:`else` (output[1]) | Exec | K2Node_FunctionResult_4:`execute` (input[0]) | Exec |
| 19 | data | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean | K2Node_BreakStruct_1:`WantsToWalk_3_78963B154975E3BDE244A3BE438473E3` (output[0]) | Boolean |
| 20 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 21 | exec | K2Node_IfThenElse_4:`else` (output[1]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 22 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 23 | exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 24 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_VariableGet_9:`FullMovementInput` (output[0]) | Boolean |
| 25 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 26 | data | K2Node_PromotableOperator_3:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 27 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 28 | data | K2Node_VariableGet_1:`MovementStickMode` (output[0]) | E_AnalogStickBehavior Enum | K2Node_Select_1:`Index` (input[4]) | E_AnalogStickBehavior Enum |
| 29 | data | K2Node_VariableGet_5:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_BreakStruct_1:`CharacterInputState` (input[0]) | Character Input State Structure (by ref) |
| 30 | data | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference | K2Node_VariableGet_8:`self` (input[0]) | Character Object Reference |
| 31 | data | K2Node_CallFunction_0:`A_X` (input[0]) | Float (double-precision) | K2Node_CallFunction_3:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 32 | data | K2Node_CallFunction_0:`A_Y` (input[1]) | Float (double-precision) | K2Node_CallFunction_3:`ReturnValue_Y` (output[1]) | Float (double-precision) |
| 33 | data | K2Node_VariableGet_0:`CharOwner` (output[0]) | Character Object Reference | K2Node_MacroInstance_0:`InputObject` (input[1]) | Object Reference |
| 34 | exec | K2Node_MacroInstance_0:`exec` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 35 | data | K2Node_CallFunction_3:`self` (input[0]) | Pawn Movement Component Object Reference | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | Character Movement Component Object Reference |
| 36 | exec | K2Node_FunctionResult_6:`execute` (input[0]) | Exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec |
| 37 | data | K2Node_VariableGet_2:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_8:`self` (input[0]) | ACFCharacter Movement Component Object Reference |
| 38 | exec | K2Node_SwitchEnum_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec |
| 39 | data | K2Node_SwitchEnum_1:`Selection` (input[1]) | ELocomotionState Enum | K2Node_CallFunction_8:`ReturnValue` (output[0]) | ELocomotionState Enum |
| 40 | exec | K2Node_SwitchEnum_1:`EIdle` (output[0]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 41 | exec | K2Node_SwitchEnum_1:`EWalk` (output[1]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 42 | exec | K2Node_SwitchEnum_1:`EJog` (output[2]) | Exec | K2Node_Knot_2:`InputPin` (input[0]) | Exec |
| 43 | exec | K2Node_SwitchEnum_1:`ESprint` (output[3]) | Exec | K2Node_Knot_3:`InputPin` (input[0]) | Exec |
| 44 | exec | K2Node_FunctionResult_7:`execute` (input[0]) | Exec | K2Node_Knot_2:`OutputPin` (output[0]) | Exec |
| 45 | exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec | K2Node_Knot_3:`OutputPin` (output[0]) | Exec |
| 46 | data | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |

## UpdateRotation_PreCMC (23 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec |
| 3 | data | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 4 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_2:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_0:`self` (input[2]) | Character Movement Component Object Reference |
| 7 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 8 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec |
| 9 | data | K2Node_VariableGet_10:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_7:`self` (input[2]) | Character Movement Component Object Reference |
| 10 | data | K2Node_VariableGet_5:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_2:`self` (input[2]) | Character Movement Component Object Reference |
| 11 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 12 | data | K2Node_VariableGet_7:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_4:`self` (input[2]) | Character Movement Component Object Reference |
| 13 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 14 | data | K2Node_VariableGet_1:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_0:`self` (input[0]) | Nav Movement Component Object Reference |
| 15 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 16 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 17 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 18 | data | K2Node_VariableGet_4:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_3:`self` (input[2]) | Character Movement Component Object Reference |
| 19 | data | K2Node_VariableGet_6:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_5:`self` (input[2]) | Character Movement Component Object Reference |
| 20 | exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec |
| 21 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_BreakStruct_1:`WantsToStrafe_5_64E842184F7691CD179DFCBA7158A4D9` (output[0]) | Boolean |
| 22 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_BreakStruct_1:`WantsToAim_7_3A4AA0AA4DE529A3B213E68BECD246F8` (output[1]) | Boolean |
| 23 | data | K2Node_VariableGet_8:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_BreakStruct_1:`CharacterInputState` (input[0]) | Character Input State Structure (by ref) |

## UpdateMovement_PreCMC (20 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 3 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 5 | exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableSet_1:`Gait` (input[1]) | E_Gait Enum | K2Node_CallFunction_1:`ReturnValue` (output[0]) | E_Gait Enum |
| 7 | data | K2Node_VariableGet_1:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_0:`self` (input[2]) | Character Movement Component Object Reference |
| 8 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 9 | data | K2Node_VariableSet_0:`MaxWalkSpeed` (input[1]) | Float (single-precision) | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Float (double-precision) |
| 10 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 11 | data | K2Node_VariableGet_3:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_4:`self` (input[2]) | Character Movement Component Object Reference |
| 12 | data | K2Node_VariableSet_4:`MaxWalkSpeedCrouched` (input[1]) | Float (single-precision) | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) |
| 13 | data | K2Node_VariableGet_4:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_2:`self` (input[2]) | Character Movement Component Object Reference |
| 14 | exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 15 | data | K2Node_VariableSet_2:`BrakingDecelerationWalking` (input[1]) | Float (single-precision) | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 16 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 17 | data | K2Node_VariableGet_0:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_6:`self` (input[2]) | Character Movement Component Object Reference |
| 18 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_VariableSet_3:`MaxAcceleration` (input[1]) | Float (single-precision) |
| 19 | data | K2Node_VariableGet_2:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableSet_3:`self` (input[2]) | Character Movement Component Object Reference |
| 20 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_VariableSet_6:`GroundFriction` (input[1]) | Float (single-precision) |

## GetMovementInputScaleValue (10 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`Input` (output[1]) | Vector 2D Structure | K2Node_CallFunction_1:`A` (input[0]) | Vector 2D Structure |
| 3 | data | K2Node_FunctionEntry_0:`Input` (output[1]) | Vector 2D Structure | K2Node_Knot_1:`InputPin` (input[0]) | Vector 2D Structure |
| 4 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Vector 2D Structure | K2Node_Select_0:`ReturnValue` (output[0]) | Vector 2D Structure |
| 5 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Vector 2D Structure | K2Node_Select_0:`NewEnumerator0` (input[0]) | Vector 2D Structure |
| 6 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Vector 2D Structure | K2Node_Select_0:`NewEnumerator1` (input[1]) | Vector 2D Structure |
| 7 | data | K2Node_Select_0:`NewEnumerator2` (input[2]) | Vector 2D Structure | K2Node_Knot_0:`OutputPin` (output[0]) | Vector 2D Structure |
| 8 | data | K2Node_Select_0:`NewEnumerator3` (input[3]) | Vector 2D Structure | K2Node_Knot_0:`OutputPin` (output[0]) | Vector 2D Structure |
| 9 | data | K2Node_Select_0:`Index` (input[4]) | E_AnalogStickBehavior Enum | K2Node_VariableGet_0:`MovementStickMode` (output[0]) | E_AnalogStickBehavior Enum |
| 10 | data | K2Node_Knot_0:`InputPin` (input[0]) | Vector 2D Structure | K2Node_Knot_1:`OutputPin` (output[0]) | Vector 2D Structure |

## SyncACFData (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableSet_5:`CharacterInputState_WantsToSprint_1_840C190D4B23289C5C46E0B5A4C5C936` (input[1]) | Boolean | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableSet_5:`CharacterInputState_WantsToWalk_3_78963B154975E3BDE244A3BE438473E3` (input[2]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_VariableGet_5:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_6:`self` (input[0]) | ACFCharacter Movement Component Object Reference |
| 5 | data | K2Node_VariableGet_5:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_7:`self` (input[0]) | ACFCharacter Movement Component Object Reference |
| 6 | data | K2Node_VariableGet_5:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_9:`self` (input[0]) | ACFCharacter Movement Component Object Reference |
| 7 | data | K2Node_VariableGet_5:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_10:`self` (input[0]) | ACFCharacter Movement Component Object Reference |
| 8 | data | K2Node_CallFunction_10:`ReturnValue` (output[0]) | ELocomotionState Enum | K2Node_EnumEquality_0:`A` (input[0]) | ELocomotionState Enum |

## Int_CalculateObstacleHegiht (7 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`OwnerLocation` (output[1]) | Vector | K2Node_PromotableOperator_39:`A` (input[0]) | Vector |
| 3 | data | K2Node_FunctionEntry_0:`CapsuleHalfHeight` (output[2]) | Float (double-precision) | K2Node_PromotableOperator_39:`B_Z` (input[3]) | Float (double-precision) |
| 4 | data | K2Node_FunctionEntry_0:`FrontEdgeLocation` (output[3]) | Vector | K2Node_PromotableOperator_38:`B` (input[1]) | Vector |
| 5 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_CallFunction_65:`ReturnValue` (output[0]) | Float (double-precision) |
| 6 | data | K2Node_PromotableOperator_38:`A` (input[0]) | Vector | K2Node_PromotableOperator_39:`ReturnValue` (output[0]) | Vector |
| 7 | data | K2Node_PromotableOperator_38:`ReturnValue_Z` (output[2]) | Float (double-precision) | K2Node_CallFunction_65:`A` (input[0]) | Float (double-precision) |

## Int_SelectActionTypeAndMontages (20 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_EvaluateChooser2_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`S_TraversalCheckResult` (output[1]) | S Traversal Check Result Structure (by ref) | K2Node_BreakStruct_12:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) |
| 3 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_EvaluateChooser2_0:`execute` (output[0]) | Exec |
| 4 | data | K2Node_FunctionResult_0:`ActionType` (input[1]) | E_TraversalActionType Enum | K2Node_BreakStruct_1:`ActionType_3_18E96CC94880BFEFDC529CA9084C7794` (output[0]) | E_TraversalActionType Enum |
| 5 | data | K2Node_FunctionResult_0:`Result` (input[2]) | Array of Anim Montage Object References | K2Node_EvaluateChooser2_0:`Result` (output[2]) | Array of Anim Montage Object References |
| 6 | data | K2Node_CallFunction_36:`A` (input[0]) | Vector | K2Node_VariableGet_9:`Velocity` (output[0]) | Vector |
| 7 | data | K2Node_CallFunction_36:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_MakeStruct_0:`Speed_12_7B2F6B2946E5852C3FB47E80642F1F46` (input[9]) | Float (double-precision) |
| 8 | data | K2Node_VariableGet_9:`self` (input[0]) | Movement Component Object Reference | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference |
| 9 | data | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_2:`self` (input[0]) | Character Movement Component Object Reference |
| 10 | data | K2Node_VariableGet_6:`Gait` (output[0]) | E_Gait Enum | K2Node_MakeStruct_0:`Gait_15_00BB4D6246CE4D99490807AAB3792C91` (input[8]) | E_Gait Enum |
| 11 | data | K2Node_MakeStruct_0:`ActionType_3_18E96CC94880BFEFDC529CA9084C7794` (input[0]) | E_TraversalActionType Enum | K2Node_BreakStruct_12:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum |
| 12 | data | K2Node_MakeStruct_0:`HasFrontLedge_19_52F8C45A46BED06CD777A5A6EFBB34F4` (input[1]) | Boolean | K2Node_BreakStruct_12:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[1]) | Boolean |
| 13 | data | K2Node_MakeStruct_0:`HasBackLedge_20_9D55861C4948BF48E881ECA3E3805530` (input[2]) | Boolean | K2Node_BreakStruct_12:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[2]) | Boolean |
| 14 | data | K2Node_MakeStruct_0:`HasBackFloor_21_F68D405E481F582DB3E2AA9355C0C405` (input[3]) | Boolean | K2Node_BreakStruct_12:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[3]) | Boolean |
| 15 | data | K2Node_MakeStruct_0:`ObstacleHeight_6_E759F92D423D05AD1DDE4CA66F6F1500` (input[4]) | Float (double-precision) | K2Node_BreakStruct_12:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[4]) | Float (double-precision) |
| 16 | data | K2Node_MakeStruct_0:`ObstacleDepth_14_BD8858FC4AED728E870ED28C69562B88` (input[5]) | Float (double-precision) | K2Node_BreakStruct_12:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[5]) | Float (double-precision) |
| 17 | data | K2Node_MakeStruct_0:`BackLedgeHeight_28_5615150C48092DA79C69C89831F5B95C` (input[6]) | Float (double-precision) | K2Node_BreakStruct_12:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (output[6]) | Float (double-precision) |
| 18 | data | K2Node_MakeStruct_0:`MovementMode_24_44989D3F44E046AE98C6A9BBD4F50600` (input[7]) | EMovementMode Enum | K2Node_VariableGet_2:`MovementMode` (output[0]) | EMovementMode Enum |
| 19 | data | K2Node_MakeStruct_0:`S_TraversalChooserInputs` (output[0]) | S Traversal Chooser Inputs Structure | K2Node_EvaluateChooser2_0:`S_TraversalChooserInputs` (input[1]) | S Traversal Chooser Inputs Structure (by ref) |
| 20 | data | K2Node_EvaluateChooser2_0:`S_TraversalChooserOutputs` (output[1]) | S Traversal Chooser Outputs Structure | K2Node_BreakStruct_1:`S_TraversalChooserOutputs` (input[0]) | S Traversal Chooser Outputs Structure (by ref) |

## GenericTryTravesal (77 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_CallFunction_17:`execute` (input[0]) | Exec | K2Node_VariableSet_7:`then` (output[0]) | Exec |
| 3 | data | K2Node_CallFunction_17:`Start` (input[1]) | Vector | K2Node_VariableGet_23:`ActorLocation` (output[0]) | Vector |
| 4 | data | K2Node_CallFunction_17:`End` (input[2]) | Vector | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Vector |
| 5 | data | K2Node_CallFunction_17:`DrawDebugType` (input[8]) | EDrawDebugTrace Enum | K2Node_Select_0:`ReturnValue` (output[0]) | EDrawDebugTrace Enum |
| 6 | data | K2Node_CallFunction_17:`DrawTime` (input[12]) | Float (single-precision) | K2Node_VariableGet_17:`DrawDebugDuration` (output[0]) | Float (double-precision) |
| 7 | exec | K2Node_CallFunction_17:`then` (output[0]) | Exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec |
| 8 | data | K2Node_CallFunction_17:`OutHit_bBlockingHit` (output[1]) | Boolean | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean |
| 9 | data | K2Node_CallFunction_17:`OutHit_ImpactPoint` (output[6]) | Vector | K2Node_Knot_10:`InputPin` (input[0]) | Vector |
| 10 | data | K2Node_CallFunction_17:`OutHit_HitActor` (output[10]) | Actor Object Reference | K2Node_VariableSet_3:`Vautltable` (input[1]) | Actor Object Reference |
| 11 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Vector | K2Node_VariableGet_85:`ActorLocation` (output[0]) | Vector |
| 12 | data | K2Node_PromotableOperator_0:`B` (input[1]) | Vector | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Vector |
| 13 | data | K2Node_PromotableOperator_1:`A` (input[0]) | Vector | K2Node_VariableGet_24:`ActorForwardVector` (output[0]) | Vector |
| 14 | data | K2Node_PromotableOperator_1:`B` (input[1]) | Float (double-precision) | K2Node_VariableGet_0:`TraceForwardDistance` (output[0]) | Float (double-precision) |
| 15 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 16 | exec | K2Node_IfThenElse_4:`else` (output[1]) | Exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec |
| 17 | data | K2Node_CallFunction_34:`Hit` (input[0]) | Hit Result Structure (by ref) | K2Node_CallFunction_2:`TopEdgeHit` (output[2]) | Hit Result Structure |
| 18 | data | K2Node_CallFunction_34:`bBlockingHit` (output[0]) | Boolean | K2Node_SetFieldsInStruct_2:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (input[2]) | Boolean |
| 19 | data | K2Node_CallFunction_34:`Location` (output[4]) | Vector | K2Node_Knot_0:`InputPin` (input[0]) | Vector |
| 20 | data | K2Node_CallFunction_34:`ImpactPoint` (output[5]) | Vector | K2Node_CallFunction_5:`Start` (input[0]) | Vector (by ref) |
| 21 | data | K2Node_CallFunction_34:`ImpactPoint` (output[5]) | Vector | K2Node_CallFunction_47:`Target` (input[1]) | Vector (by ref) |
| 22 | data | K2Node_CallFunction_34:`HitComponent` (output[10]) | Primitive Component Object Reference | K2Node_SetFieldsInStruct_2:`HitComponent_68_EBCBFE6F45F585869177C0B80CF2CBF3` (input[5]) | Primitive Component Object Reference |
| 23 | data | K2Node_CallFunction_35:`Hit` (input[0]) | Hit Result Structure (by ref) | K2Node_CallFunction_4:`BackEdgeTraceHit` (output[2]) | Hit Result Structure |
| 24 | data | K2Node_CallFunction_35:`Location` (output[4]) | Vector | K2Node_SetFieldsInStruct_1:`BackLedgeLocation_55_EB7453EF477E18645DAD9F8950BCF44F` (input[3]) | Vector |
| 25 | data | K2Node_CallFunction_35:`ImpactPoint` (output[5]) | Vector | K2Node_CallFunction_40:`Target` (input[1]) | Vector (by ref) |
| 26 | data | K2Node_CallFunction_5:`Target` (input[1]) | Vector (by ref) | K2Node_VariableGet_11:`ActorLocation` (output[0]) | Vector |
| 27 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_9:`InRot` (input[0]) | Rotator |
| 28 | data | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_21:`V` (input[0]) | Vector |
| 29 | data | K2Node_CallFunction_40:`Start` (input[0]) | Vector (by ref) | K2Node_VariableGet_22:`ActorLocation` (output[0]) | Vector |
| 30 | data | K2Node_CallFunction_40:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_46:`InRot` (input[0]) | Rotator |
| 31 | data | K2Node_CallFunction_46:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_18:`V` (input[0]) | Vector |
| 32 | data | K2Node_CallFunction_22:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference |
| 33 | data | K2Node_CallFunction_22:`ReturnValue` (output[0]) | Vector | K2Node_VariableSet_1:`ActorLocation` (input[1]) | Vector |
| 34 | exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 35 | exec | K2Node_VariableSet_1:`then` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 36 | data | K2Node_VariableSet_2:`ActorForwardVector` (input[1]) | Vector | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Vector |
| 37 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec |
| 38 | data | K2Node_CallFunction_1:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference |
| 39 | exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec |
| 40 | data | K2Node_CallFunction_2:`VaultingCharacter` (input[1]) | Character Object Reference | K2Node_VariableGet_7:`CharOwner` (output[0]) | Character Object Reference |
| 41 | data | K2Node_CallFunction_2:`OverlapVolume` (input[2]) | Box Collision Object Reference | K2Node_VariableGet_1:`ACF_VaultComponent_BP` (output[0]) | ACFVault Component BP Object Reference |
| 42 | data | K2Node_CallFunction_2:`VaultableActor` (input[3]) | Actor Object Reference | K2Node_VariableGet_2:`Vautltable` (output[0]) | Actor Object Reference |
| 43 | data | K2Node_CallFunction_2:`bDrawDebug` (input[4]) | Boolean | K2Node_VariableGet_14:`ShowDebug` (output[0]) | Boolean |
| 44 | exec | K2Node_CallFunction_2:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 45 | data | K2Node_CallFunction_2:`bValid` (output[1]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 46 | data | K2Node_CallFunction_2:`TopEdgeHit` (output[2]) | Hit Result Structure | K2Node_VariableSet_5:`FrontEdge` (input[1]) | Hit Result Structure |
| 47 | exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 48 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_CallFunction_4:`execute` (input[0]) | Exec |
| 49 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 50 | data | K2Node_VariableGet_6:`OutTraversal` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_2:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 51 | data | K2Node_CallFunction_4:`VaultingCharacter` (input[1]) | Character Object Reference | K2Node_VariableGet_8:`CharOwner` (output[0]) | Character Object Reference |
| 52 | data | K2Node_CallFunction_4:`VaultableFrontEdge` (input[2]) | Hit Result Structure | K2Node_VariableGet_5:`FrontEdge` (output[0]) | Hit Result Structure |
| 53 | data | K2Node_CallFunction_4:`VaultingDirection` (input[3]) | Vector | K2Node_VariableGet_12:`vaultdir` (output[0]) | Vector |
| 54 | data | K2Node_CallFunction_4:`bDrawDebug` (input[5]) | Boolean | K2Node_VariableGet_13:`ShowDebug` (output[0]) | Boolean |
| 55 | exec | K2Node_CallFunction_4:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_1:`execute` (input[0]) | Exec |
| 56 | data | K2Node_CallFunction_4:`bFoundBackEdge` (output[1]) | Boolean | K2Node_SetFieldsInStruct_1:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (input[2]) | Boolean |
| 57 | exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 58 | exec | K2Node_VariableSet_5:`then` (output[0]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 59 | data | K2Node_VariableGet_3:`OutTraversal` (output[0]) | S Traversal Check Result Structure | K2Node_SetFieldsInStruct_1:`StructRef` (input[1]) | S Traversal Check Result Structure (by ref) |
| 60 | data | K2Node_FunctionResult_2:`FinalTraversal` (input[1]) | S Traversal Check Result Structure | K2Node_VariableGet_10:`OutTraversal` (output[0]) | S Traversal Check Result Structure |
| 61 | data | K2Node_CallFunction_47:`Start` (input[0]) | Vector (by ref) | K2Node_VariableGet_86:`ActorLocation` (output[0]) | Vector |
| 62 | data | K2Node_CallFunction_47:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_6:`InRot` (input[0]) | Rotator |
| 63 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_19:`V` (input[0]) | Vector |
| 64 | data | K2Node_VariableSet_6:`vaultdir` (input[1]) | Vector | K2Node_CallFunction_19:`ReturnValue` (output[0]) | Vector |
| 65 | exec | K2Node_VariableSet_6:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_2:`execute` (input[0]) | Exec |
| 66 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec |
| 67 | data | K2Node_CallFunction_21:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_23:`A` (input[0]) | Vector |
| 68 | data | K2Node_CallFunction_23:`ReturnValue` (output[0]) | Vector | K2Node_SetFieldsInStruct_2:`FrontLedgeNormal_51_3C4F46204EAF10E382D4D9A8E26ACB5A` (input[4]) | Vector |
| 69 | data | K2Node_CallFunction_18:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_20:`A` (input[0]) | Vector |
| 70 | data | K2Node_CallFunction_20:`ReturnValue` (output[0]) | Vector | K2Node_SetFieldsInStruct_1:`BackLedgeNormal_56_F05B9B4A4046704A49754F80A8C7BCE3` (input[4]) | Vector |
| 71 | data | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference | K2Node_CallFunction_3:`self` (input[0]) | Actor Object Reference |
| 72 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | ACFVault Component BP Object Reference | K2Node_VariableSet_0:`ACF_VaultComponent_BP` (input[1]) | ACFVault Component BP Object Reference |
| 73 | data | K2Node_SetFieldsInStruct_2:`FrontLedgeLocation_50_52B8B8A84F10B0E0A9F287972F2C54D8` (input[3]) | Vector | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Vector |
| 74 | data | K2Node_VariableGet_9:`Draw Debug ` (output[0]) | Integer | K2Node_PromotableOperator_2:`A` (input[0]) | Integer |
| 75 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_VariableSet_7:`ShowDebug` (input[1]) | Boolean |
| 76 | data | K2Node_Knot_0:`OutputPin` (output[0]) | Vector | K2Node_PromotableOperator_3:`A` (input[0]) | Vector |
| 77 | data | K2Node_VariableGet_15:`ShowDebug` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |

## SelectActionType (42 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_Knot_6:`InputPin` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`Traversal` (output[1]) | S Traversal Check Result Structure | K2Node_Knot_0:`InputPin` (input[0]) | S Traversal Check Result Structure |
| 3 | exec | K2Node_IfThenElse_10:`execute` (input[0]) | Exec | K2Node_Knot_6:`OutputPin` (output[0]) | Exec |
| 4 | data | K2Node_IfThenElse_10:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean |
| 5 | exec | K2Node_IfThenElse_10:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 6 | exec | K2Node_IfThenElse_10:`else` (output[1]) | Exec | K2Node_IfThenElse_11:`execute` (input[0]) | Exec |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean | K2Node_BreakStruct_1:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean | K2Node_BreakStruct_1:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[1]) | Boolean |
| 9 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`C` (input[2]) | Boolean | K2Node_CallFunction_81:`ReturnValue` (output[0]) | Boolean |
| 10 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`D` (input[3]) | Boolean | K2Node_CallFunction_82:`ReturnValue` (output[0]) | Boolean |
| 11 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`E` (input[4]) | Boolean | K2Node_PromotableOperator_46:`ReturnValue` (output[0]) | Boolean |
| 12 | data | K2Node_CallFunction_81:`A` (input[0]) | Boolean | K2Node_BreakStruct_1:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[2]) | Boolean |
| 13 | data | K2Node_CallFunction_82:`Value` (input[0]) | Float (double-precision) | K2Node_BreakStruct_1:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) |
| 14 | data | K2Node_CallFunction_82:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_0:`TraversalHeightTreshaold` (output[0]) | Float (double-precision) |
| 15 | data | K2Node_PromotableOperator_46:`A` (input[0]) | Float (double-precision) | K2Node_BreakStruct_1:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) |
| 16 | data | K2Node_PromotableOperator_46:`B` (input[1]) | Float (double-precision) | K2Node_VariableGet_0:`TraversalHeightTreshaold` (output[0]) | Float (double-precision) |
| 17 | data | K2Node_IfThenElse_11:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`ReturnValue` (output[0]) | Boolean |
| 18 | exec | K2Node_IfThenElse_11:`then` (output[0]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 19 | exec | K2Node_IfThenElse_11:`else` (output[1]) | Exec | K2Node_IfThenElse_9:`execute` (input[0]) | Exec |
| 20 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`A` (input[0]) | Boolean | K2Node_BreakStruct_2:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean |
| 21 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`B` (input[1]) | Boolean | K2Node_BreakStruct_2:`HasBackLedge_41_8550E97541A4EDBCA44DB0B16F1B51C4` (output[1]) | Boolean |
| 22 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`C` (input[2]) | Boolean | K2Node_BreakStruct_2:`HasBackFloor_25_AC42C42F4DD2BFF32A30BDAB394529DE` (output[2]) | Boolean |
| 23 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`D` (input[3]) | Boolean | K2Node_CallFunction_83:`ReturnValue` (output[0]) | Boolean |
| 24 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`E` (input[4]) | Boolean | K2Node_PromotableOperator_48:`ReturnValue` (output[0]) | Boolean |
| 25 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`F` (input[5]) | Boolean | K2Node_PromotableOperator_51:`ReturnValue` (output[0]) | Boolean |
| 26 | data | K2Node_CallFunction_83:`Value` (input[0]) | Float (double-precision) | K2Node_BreakStruct_2:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) |
| 27 | data | K2Node_CallFunction_83:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_1:`TraversalHeightTreshaold` (output[0]) | Float (double-precision) |
| 28 | data | K2Node_PromotableOperator_48:`A` (input[0]) | Float (double-precision) | K2Node_BreakStruct_2:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) |
| 29 | data | K2Node_IfThenElse_9:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 30 | exec | K2Node_IfThenElse_9:`then` (output[0]) | Exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec |
| 31 | exec | K2Node_IfThenElse_9:`else` (output[1]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 32 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean | K2Node_BreakStruct_0:`HasFrontLedge_34_6C547E244F41599C4D38E1909503CCBA` (output[0]) | Boolean |
| 33 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean | K2Node_CallFunction_78:`ReturnValue` (output[0]) | Boolean |
| 34 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`C` (input[2]) | Boolean | K2Node_PromotableOperator_50:`ReturnValue` (output[0]) | Boolean |
| 35 | data | K2Node_CallFunction_78:`Value` (input[0]) | Float (double-precision) | K2Node_BreakStruct_0:`ObstacleHeight_63_0A6EB46D4C92C5D9173661B88701D23F` (output[3]) | Float (double-precision) |
| 36 | data | K2Node_CallFunction_78:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_24:`TraversalHeightTreshaold` (output[0]) | Float (double-precision) |
| 37 | data | K2Node_PromotableOperator_50:`A` (input[0]) | Float (double-precision) | K2Node_BreakStruct_0:`ObstacleDepth_17_34DBDE1142FC8B90DA8440A77C6664CB` (output[4]) | Float (double-precision) |
| 38 | data | K2Node_PromotableOperator_51:`A` (input[0]) | Float (double-precision) | K2Node_BreakStruct_2:`BackLedgeHeight_64_FA78930E475E1B89F0CCC5BC6F6043A3` (output[5]) | Float (double-precision) |
| 39 | data | K2Node_BreakStruct_1:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_Knot_0:`OutputPin` (output[0]) | S Traversal Check Result Structure |
| 40 | data | K2Node_BreakStruct_2:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_Knot_1:`OutputPin` (output[0]) | S Traversal Check Result Structure |
| 41 | data | K2Node_Knot_0:`OutputPin` (output[0]) | S Traversal Check Result Structure | K2Node_Knot_1:`InputPin` (input[0]) | S Traversal Check Result Structure |
| 42 | data | K2Node_BreakStruct_0:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_Knot_1:`OutputPin` (output[0]) | S Traversal Check Result Structure |

## EventGraph (105 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_Event_2:`then` (output[1]) | Exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_Event_4:`then` (output[1]) | Exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec |
| 3 | exec | K2Node_Event_0:`then` (output[1]) | Exec | K2Node_CallFunction_73:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_VariableSet_14:`execute` (input[0]) | Exec | K2Node_CallFunction_44:`then` (output[0]) | Exec |
| 5 | exec | K2Node_VariableSet_14:`then` (output[0]) | Exec | K2Node_CallFunction_21:`execute` (input[0]) | Exec |
| 6 | exec | K2Node_CallFunction_21:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 7 | exec | K2Node_CustomEvent_0:`then` (output[1]) | Exec | K2Node_CallFunction_47:`execute` (input[0]) | Exec |
| 8 | data | K2Node_BreakStruct_6:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_16:`TraversalResult` (output[0]) | S Traversal Check Result Structure |
| 9 | data | K2Node_BreakStruct_6:`ActionType_2_96B748004D5339073D1AB49946EAF925` (output[0]) | E_TraversalActionType Enum | K2Node_Select_2:`Index` (input[4]) | E_TraversalActionType Enum |
| 10 | exec | K2Node_CallFunction_45:`execute` (input[0]) | Exec | K2Node_CallFunction_33:`then` (output[0]) | Exec |
| 11 | data | K2Node_CallFunction_45:`self` (input[1]) | Character Movement Component Object Reference | K2Node_VariableGet_11:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference |
| 12 | data | K2Node_CallFunction_45:`NewMovementMode` (input[2]) | EMovementMode Enum | K2Node_Select_2:`ReturnValue` (output[0]) | EMovementMode Enum |
| 13 | exec | K2Node_CallFunction_45:`then` (output[0]) | Exec | K2Node_CallFunction_57:`execute` (input[0]) | Exec |
| 14 | exec | K2Node_VariableSet_17:`execute` (input[0]) | Exec | K2Node_PlayMontage_0:`OnInterrupted` (output[3]) | Exec |
| 15 | exec | K2Node_VariableSet_17:`execute` (input[0]) | Exec | K2Node_PlayMontage_0:`OnCompleted` (output[1]) | Exec |
| 16 | exec | K2Node_VariableSet_17:`then` (output[0]) | Exec | K2Node_CallFunction_33:`execute` (input[0]) | Exec |
| 17 | exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec | K2Node_PlayMontage_0:`then` (output[0]) | Exec |
| 18 | exec | K2Node_VariableSet_6:`then` (output[0]) | Exec | K2Node_CallFunction_4:`execute` (input[0]) | Exec |
| 19 | exec | K2Node_CallFunction_46:`execute` (input[0]) | Exec | K2Node_CallFunction_4:`then` (output[0]) | Exec |
| 20 | data | K2Node_CallFunction_46:`self` (input[1]) | Character Movement Component Object Reference | K2Node_VariableGet_12:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference |
| 21 | exec | K2Node_PlayMontage_0:`execute` (input[0]) | Exec | K2Node_CallFunction_0:`then` (output[0]) | Exec |
| 22 | data | K2Node_PlayMontage_0:`InSkeletalMeshComponent` (input[1]) | Skeletal Mesh Component Object Reference | K2Node_VariableGet_18:`Mesh` (output[0]) | Skeletal Mesh Component Object Reference |
| 23 | data | K2Node_PlayMontage_0:`MontageToPlay` (input[2]) | Anim Montage Object Reference | K2Node_BreakStruct_0:`ChosenMontage_71_7693BD7146A29E9A85C28DB52F45F7FD` (output[0]) | Anim Montage Object Reference |
| 24 | data | K2Node_PlayMontage_0:`PlayRate` (input[3]) | Float (single-precision) | K2Node_BreakStruct_0:`PlayRate_74_00E9AF42469278FFB8DE808171FD4ABF` (output[2]) | Float (double-precision) |
| 25 | data | K2Node_PlayMontage_0:`StartingPosition` (input[4]) | Float (single-precision) | K2Node_BreakStruct_0:`StartTime_76_4FA49F3344FEA4D96254CDB1FC1F017C` (output[1]) | Float (double-precision) |
| 26 | data | K2Node_BreakStruct_0:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_26:`TraversalResult` (output[0]) | S Traversal Check Result Structure |
| 27 | exec | K2Node_CallFunction_47:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 28 | data | K2Node_BreakStruct_3:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_14:`TraversalResult` (output[0]) | S Traversal Check Result Structure |
| 29 | data | K2Node_BreakStruct_3:`HitComponent_68_EBCBFE6F45F585869177C0B80CF2CBF3` (output[0]) | Primitive Component Object Reference | K2Node_CallFunction_33:`Component` (input[2]) | Primitive Component Object Reference |
| 30 | data | K2Node_VariableGet_13:`CapsuleComponent` (output[0]) | Capsule Collision Object Reference | K2Node_CallFunction_33:`self` (input[1]) | Primitive Component Object Reference |
| 31 | data | K2Node_BreakStruct_5:`S_TraversalCheckResult` (input[0]) | S Traversal Check Result Structure (by ref) | K2Node_VariableGet_17:`TraversalResult` (output[0]) | S Traversal Check Result Structure |
| 32 | data | K2Node_BreakStruct_5:`HitComponent_68_EBCBFE6F45F585869177C0B80CF2CBF3` (output[0]) | Primitive Component Object Reference | K2Node_CallFunction_4:`Component` (input[2]) | Primitive Component Object Reference |
| 33 | data | K2Node_VariableGet_15:`CapsuleComponent` (output[0]) | Capsule Collision Object Reference | K2Node_CallFunction_4:`self` (input[1]) | Primitive Component Object Reference |
| 34 | data | K2Node_VariableGet_7:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_19:`self` (input[0]) | Movement Component Object Reference |
| 35 | data | K2Node_VariableGet_19:`Velocity` (output[0]) | Vector | K2Node_CallFunction_73:`LandVelocity` (input[2]) | Vector |
| 36 | exec | K2Node_Event_1:`then` (output[1]) | Exec | K2Node_CallFunction_72:`execute` (input[0]) | Exec |
| 37 | exec | K2Node_CallFunction_48:`execute` (input[0]) | Exec | K2Node_CustomEvent_22:`then` (output[1]) | Exec |
| 38 | data | K2Node_CallFunction_48:`VolumeMultiplier` (input[3]) | Float (single-precision) | K2Node_CallFunction_43:`ReturnValue` (output[0]) | Float (double-precision) |
| 39 | exec | K2Node_CallFunction_44:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 40 | data | K2Node_CallFunction_44:`VolumeMultiplier` (input[3]) | Float (single-precision) | K2Node_CallFunction_51:`ReturnValue` (output[0]) | Float (double-precision) |
| 41 | data | K2Node_VariableGet_23:`LandVelocity_Z` (output[2]) | Float (double-precision) | K2Node_CallFunction_51:`Value` (input[0]) | Float (double-precision) |
| 42 | data | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_9:`self` (input[0]) | Movement Component Object Reference |
| 43 | data | K2Node_VariableGet_9:`Velocity` (output[0]) | Vector | K2Node_CallFunction_42:`A` (input[0]) | Vector |
| 44 | data | K2Node_CallFunction_42:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_72:`GroundSpeedBeforeJump` (input[2]) | Float (double-precision) |
| 45 | data | K2Node_CallFunction_43:`Value` (input[0]) | Float (double-precision) | K2Node_CustomEvent_22:`GroundSpeedBeforeJump` (output[2]) | Float (double-precision) |
| 46 | exec | K2Node_CustomEvent_19:`then` (output[1]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 47 | data | K2Node_CustomEvent_19:`LandVelocity` (output[2]) | Vector | K2Node_VariableSet_3:`LandVelocity` (input[1]) | Vector |
| 48 | exec | K2Node_CustomEvent_1:`then` (output[1]) | Exec | K2Node_CallFunction_34:`execute` (input[0]) | Exec |
| 49 | data | K2Node_CustomEvent_1:`OldVelocity` (output[4]) | Vector | K2Node_CallFunction_34:`OldVelocity` (input[2]) | Vector |
| 50 | exec | K2Node_CustomEvent_3:`then` (output[1]) | Exec | K2Node_CallFunction_23:`execute` (input[0]) | Exec |
| 51 | data | K2Node_CustomEvent_3:`TraversalRep` (output[2]) | S Traversal Check Result Structure | K2Node_CallFunction_23:`TraversalRep` (input[2]) | S Traversal Check Result Structure |
| 52 | exec | K2Node_CallFunction_49:`execute` (input[0]) | Exec | K2Node_CallFunction_57:`then` (output[0]) | Exec |
| 53 | data | K2Node_CallFunction_57:`Duration` (input[1]) | Float (single-precision) | K2Node_VariableGet_22:`IgnoreCorrectionsDelay` (output[0]) | Float (single-precision) |
| 54 | exec | K2Node_CustomEvent_4:`then` (output[1]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 55 | data | K2Node_CustomEvent_4:`CharacterInputState` (output[2]) | Character Input State Structure | K2Node_VariableSet_5:`CharacterInputState` (input[1]) | Character Input State Structure |
| 56 | exec | K2Node_Event_3:`then` (output[1]) | Exec | K2Node_CallFunction_31:`execute` (input[0]) | Exec |
| 57 | data | K2Node_CallFunction_31:`self` (input[1]) | Character Object Reference | K2Node_VariableGet_4:`CharOwner` (output[0]) | Character Object Reference |
| 58 | exec | K2Node_CallFunction_8:`then` (output[0]) | Exec | K2Node_AddDelegate_0:`execute` (input[0]) | Exec |
| 59 | exec | K2Node_CallFunction_9:`execute` (input[0]) | Exec | K2Node_CallFunction_2:`then` (output[0]) | Exec |
| 60 | exec | K2Node_CallFunction_9:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 61 | exec | K2Node_AssignDelegate_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_6:`then` (output[0]) | Exec |
| 62 | data | K2Node_AssignDelegate_0:`self` (input[1]) | Character Object Reference | K2Node_VariableGet_2:`CharOwner` (output[0]) | Character Object Reference |
| 63 | data | K2Node_AssignDelegate_0:`Delegate` (input[2]) | Delegate (by ref) | K2Node_CreateDelegate_2:`OutputDelegate` (output[0]) | Delegate |
| 64 | exec | K2Node_IfThenElse_6:`execute` (input[0]) | Exec | K2Node_AddDelegate_0:`then` (output[0]) | Exec |
| 65 | data | K2Node_IfThenElse_6:`Condition` (input[1]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 66 | data | K2Node_CallFunction_50:`self` (input[0]) | Actor Object Reference | K2Node_VariableGet_0:`CharOwner` (output[0]) | Character Object Reference |
| 67 | data | K2Node_CallFunction_50:`ReturnValue` (output[0]) | ENetRole Enum | K2Node_EnumEquality_0:`A` (input[0]) | ENetRole Enum |
| 68 | data | K2Node_VariableGet_29:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_SetFieldsInStruct_1:`StructRef` (input[1]) | Character Input State Structure (by ref) |
| 69 | exec | K2Node_SetFieldsInStruct_1:`execute` (input[0]) | Exec | K2Node_CustomEvent_5:`then` (output[1]) | Exec |
| 70 | data | K2Node_SetFieldsInStruct_1:`WantsToWalk_3_78963B154975E3BDE244A3BE438473E3` (input[2]) | Boolean | K2Node_CustomEvent_5:`WantsToWalk` (output[2]) | Boolean |
| 71 | exec | K2Node_SetFieldsInStruct_1:`then` (output[0]) | Exec | K2Node_CallFunction_63:`execute` (input[0]) | Exec |
| 72 | data | K2Node_SetFieldsInStruct_1:`StructOut` (output[1]) | Character Input State Structure (by ref) | K2Node_CallFunction_63:`CharacterInputState` (input[2]) | Character Input State Structure |
| 73 | data | K2Node_VariableGet_30:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_SetFieldsInStruct_2:`StructRef` (input[1]) | Character Input State Structure (by ref) |
| 74 | exec | K2Node_SetFieldsInStruct_2:`execute` (input[0]) | Exec | K2Node_CustomEvent_2:`then` (output[1]) | Exec |
| 75 | data | K2Node_SetFieldsInStruct_2:`WantsToSprint_1_840C190D4B23289C5C46E0B5A4C5C936` (input[2]) | Boolean | K2Node_CustomEvent_2:`Sprint` (output[2]) | Boolean |
| 76 | exec | K2Node_SetFieldsInStruct_2:`then` (output[0]) | Exec | K2Node_CallFunction_70:`execute` (input[0]) | Exec |
| 77 | data | K2Node_SetFieldsInStruct_2:`StructOut` (output[1]) | Character Input State Structure (by ref) | K2Node_CallFunction_70:`CharacterInputState` (input[2]) | Character Input State Structure |
| 78 | exec | K2Node_CallFunction_5:`execute` (input[0]) | Exec | K2Node_IfThenElse_8:`then` (output[0]) | Exec |
| 79 | data | K2Node_CallFunction_5:`Inputs` (input[2]) | S Traversal Check Inputs Structure | K2Node_CallFunction_54:`ReturnValue` (output[0]) | S Traversal Check Inputs Structure |
| 80 | data | K2Node_VariableGet_6:`DoingTraversalAction` (output[0]) | Boolean | K2Node_CallFunction_68:`A` (input[0]) | Boolean |
| 81 | exec | K2Node_IfThenElse_8:`execute` (input[0]) | Exec | K2Node_CustomEvent_8:`then` (output[1]) | Exec |
| 82 | data | K2Node_IfThenElse_8:`Condition` (input[1]) | Boolean | K2Node_CallFunction_68:`ReturnValue` (output[0]) | Boolean |
| 83 | exec | K2Node_CustomEvent_7:`then` (output[1]) | Exec | K2Node_IfThenElse_11:`execute` (input[0]) | Exec |
| 84 | exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec | K2Node_CallFunction_35:`then` (output[0]) | Exec |
| 85 | data | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 86 | exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec | K2Node_CallFunction_36:`execute` (input[0]) | Exec |
| 87 | data | K2Node_CallFunction_36:`self` (input[1]) | Character Object Reference | K2Node_VariableGet_1:`CharOwner` (output[0]) | Character Object Reference |
| 88 | exec | K2Node_CallFunction_35:`execute` (input[0]) | Exec | K2Node_IfThenElse_11:`then` (output[0]) | Exec |
| 89 | data | K2Node_CallFunction_35:`Inputs` (input[2]) | S Traversal Check Inputs Structure | K2Node_CallFunction_56:`ReturnValue` (output[0]) | S Traversal Check Inputs Structure |
| 90 | data | K2Node_CallFunction_35:`TraversalCheckFailed` (output[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean |
| 91 | data | K2Node_CallFunction_35:`MontageSelectionFailed` (output[2]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean |
| 92 | data | K2Node_VariableGet_10:`DoingTraversalAction` (output[0]) | Boolean | K2Node_CallFunction_69:`A` (input[0]) | Boolean |
| 93 | data | K2Node_IfThenElse_11:`Condition` (input[1]) | Boolean | K2Node_CallFunction_69:`ReturnValue` (output[0]) | Boolean |
| 94 | data | K2Node_VariableGet_24:`CharacterInputState` (output[0]) | Character Input State Structure | K2Node_SetFieldsInStruct_0:`StructRef` (input[1]) | Character Input State Structure (by ref) |
| 95 | exec | K2Node_SetFieldsInStruct_0:`execute` (input[0]) | Exec | K2Node_CustomEvent_10:`then` (output[1]) | Exec |
| 96 | data | K2Node_SetFieldsInStruct_0:`WantsToAim_7_3A4AA0AA4DE529A3B213E68BECD246F8` (input[2]) | Boolean | K2Node_CustomEvent_10:`WantsToAim` (output[2]) | Boolean |
| 97 | exec | K2Node_SetFieldsInStruct_0:`then` (output[0]) | Exec | K2Node_CallFunction_67:`execute` (input[0]) | Exec |
| 98 | data | K2Node_SetFieldsInStruct_0:`StructOut` (output[1]) | Character Input State Structure (by ref) | K2Node_CallFunction_67:`CharacterInputState` (input[2]) | Character Input State Structure |
| 99 | exec | K2Node_CustomEvent_6:`then` (output[1]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 100 | data | K2Node_CustomEvent_6:`InputVector` (output[2]) | Vector 2D Structure | K2Node_VariableSet_1:`InputVector` (input[1]) | Vector 2D Structure |
| 101 | data | K2Node_AddDelegate_0:`self` (input[1]) | Character Object Reference | K2Node_VariableGet_5:`CharOwner` (output[0]) | Character Object Reference |
| 102 | data | K2Node_AddDelegate_0:`Delegate` (input[2]) | Delegate (by ref) | K2Node_CreateDelegate_0:`OutputDelegate` (output[0]) | Delegate |
| 103 | data | K2Node_VariableGet_3:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_6:`self` (input[0]) | Nav Movement Interface Interface |
| 104 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 105 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_CallFunction_7:`execute` (input[0]) | Exec |
