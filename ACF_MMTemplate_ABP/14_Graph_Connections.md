# 14 — Graph Connections(全部 Pin 连接,含 Pose Link)

kind: exec=执行流, pose=动画姿势流(AnimGraph 特有), data=数据流。已按节点对去重。

| # | Graph | 节点 | 连接 | exec | pose | data |
|---|---|---:|---:|---:|---:|---:|
| 1 | AnimGraph | 43 | 40 | 0 | 36 | 4 |
| 2 | AnimGraph.AnimGraphNode_MotionMatching_0.AnimationBlendStackGraph_0 | 24 | 27 | 0 | 6 | 21 |
| 3 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller | 0 | 0 | 0 | 0 | 0 |
| 4 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_0.Idle Loop | 1 | 0 | 0 | 0 | 0 |
| 5 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_1.Transition to Idle Loop | 1 | 0 | 0 | 0 | 0 |
| 6 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_3.Transition to Locomotion Loop | 1 | 0 | 0 | 0 | 0 |
| 7 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_4.Locomotion Loop | 1 | 0 | 0 | 0 | 0 |
| 8 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_0.Transition | 2 | 1 | 0 | 0 | 1 |
| 9 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_1.Transition | 3 | 2 | 0 | 0 | 2 |
| 10 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_2.Transition | 5 | 4 | 0 | 0 | 4 |
| 11 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_3.Transition | 5 | 4 | 0 | 0 | 4 |
| 12 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_4.Transition | 7 | 6 | 0 | 0 | 6 |
| 13 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_12.Transition | 12 | 11 | 0 | 0 | 11 |
| 14 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_19.Transition | 14 | 13 | 0 | 0 | 13 |
| 15 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_20.Transition | 11 | 11 | 0 | 0 | 11 |
| 16 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_6.Transition to In Air Loop | 1 | 0 | 0 | 0 | 0 |
| 17 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_7.In Air Loop | 1 | 0 | 0 | 0 | 0 |
| 18 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_14.Transition | 3 | 2 | 0 | 0 | 2 |
| 19 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_15.Transition | 3 | 2 | 0 | 0 | 2 |
| 20 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_26.Transition | 9 | 8 | 0 | 0 | 8 |
| 21 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_9.                | 1 | 0 | 0 | 0 | 0 |
| 22 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_18.Transition | 1 | 0 | 0 | 0 | 0 |
| 23 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_21.Transition | 16 | 17 | 0 | 0 | 17 |
| 24 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_10.          | 1 | 0 | 0 | 0 | 0 |
| 25 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_25.Transition | 1 | 0 | 0 | 0 | 0 |
| 26 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_5.Idle Break | 1 | 0 | 0 | 0 | 0 |
| 27 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_6.Transition | 3 | 2 | 0 | 0 | 2 |
| 28 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateConduitNode_0.Conduit | 1 | 0 | 0 | 0 | 0 |
| 29 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_16.Transition | 2 | 1 | 0 | 0 | 1 |
| 30 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_17.Transition | 3 | 2 | 0 | 0 | 2 |
| 31 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_23.Transition | 2 | 1 | 0 | 0 | 1 |
| 32 | AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_10.Transition | 2 | 1 | 0 | 0 | 1 |
| 33 | AnimGraph.AnimGraphNode_BlendStack_0.AnimationBlendStackGraph_0 | 30 | 33 | 0 | 8 | 25 |
| 34 | SetReferences | 8 | 10 | 4 | 0 | 6 |
| 35 | EnableSteering | 7 | 6 | 1 | 0 | 5 |
| 36 | Update_Trajectory | 24 | 26 | 7 | 4 | 15 |
| 37 | Update_EssentialValues | 46 | 52 | 17 | 0 | 35 |
| 38 | IsMoving | 9 | 8 | 1 | 0 | 7 |
| 39 | IsStarting | 13 | 12 | 1 | 0 | 11 |
| 40 | Update_MotionMatching | 12 | 17 | 7 | 4 | 6 |
| 41 | Update_States | 38 | 37 | 25 | 0 | 12 |
| 42 | Get_DesiredFacing | 10 | 9 | 1 | 0 | 8 |
| 43 | IsPivoting | 8 | 7 | 1 | 0 | 6 |
| 44 | IsPivoting.K2Node_Composite_0.MM Pivot conditions | 7 | 5 | 0 | 0 | 5 |
| 45 | IsPivoting.K2Node_Composite_2.SM Pivot Condition | 24 | 26 | 0 | 0 | 26 |
| 46 | CalculateRelativeAccelerationAmount | 28 | 29 | 6 | 0 | 23 |
| 47 | ShouldTurnInPlace | 17 | 15 | 1 | 0 | 14 |
| 48 | ShouldSpinTransition | 13 | 12 | 1 | 0 | 11 |
| 49 | JustTraversed | 10 | 9 | 1 | 0 | 8 |
| 50 | JustLanded_Light | 11 | 8 | 1 | 0 | 7 |
| 51 | Enable_AO | 12 | 11 | 1 | 0 | 10 |
| 52 | Get_AOValue | 12 | 13 | 3 | 0 | 10 |
| 53 | Update_MotionMatching_PostSelection | 11 | 11 | 3 | 2 | 6 |
| 54 | Get_MMBlendTime | 12 | 11 | 7 | 0 | 4 |
| 55 | Get_MMInterruptMode | 23 | 22 | 1 | 1 | 20 |
| 56 | Get_LeanAmount | 7 | 6 | 1 | 0 | 5 |
| 57 | JustLanded_Heavy | 11 | 8 | 1 | 0 | 7 |
| 58 | Get_LandVelocity | 4 | 2 | 1 | 0 | 1 |
| 59 | Get_OffsetRootRotationMode | 8 | 6 | 3 | 0 | 3 |
| 60 | Get_OffsetRootTranslationMode | 11 | 10 | 7 | 0 | 3 |
| 61 | Get_OffsetRootTranslationHalfLife | 5 | 4 | 3 | 0 | 1 |
| 62 | Get_OffsetRootTranslationRadius | 3 | 2 | 1 | 0 | 1 |
| 63 | Get_OrientationWarpingWarpingSpace | 5 | 4 | 3 | 0 | 1 |
| 64 | SetBlendStackAnimFromChooser | 56 | 67 | 22 | 1 | 44 |
| 65 | IsAnimationAlmostComplete | 9 | 8 | 0 | 0 | 8 |
| 66 | Get_DynamicPlayRate | 48 | 53 | 23 | 0 | 30 |
| 67 | OnStateEntry_IdleLoop | 3 | 2 | 2 | 0 | 0 |
| 68 | OnStateEntry_TransitionToIdleLoop | 3 | 2 | 2 | 0 | 0 |
| 69 | OnStateEntry_LocomotionLoop | 5 | 4 | 3 | 0 | 1 |
| 70 | OnStateEntry_TransitionToLocomotionLoop | 5 | 4 | 3 | 0 | 1 |
| 71 | OnUpdate_TransitionToLocomotionLoop | 6 | 6 | 2 | 0 | 4 |
| 72 | OnStateEntry_InAirLoop | 3 | 2 | 2 | 0 | 0 |
| 73 | OnStateEntry_TransitionToInAirLoop | 3 | 2 | 2 | 0 | 0 |
| 74 | OnStateEntry_IdleBreak | 3 | 2 | 2 | 0 | 0 |
| 75 | Update_MovementDirection | 43 | 47 | 18 | 0 | 29 |
| 76 | Get_MovementDirectionThresholds | 15 | 18 | 11 | 0 | 7 |
| 77 | Get_FootPlacementPlantSettings | 12 | 11 | 1 | 0 | 10 |
| 78 | Get_FootPlacementInterpolationSettings | 12 | 11 | 1 | 0 | 10 |
| 79 | Get_TrajectoryTurnAngle | 7 | 6 | 1 | 0 | 5 |
| 80 | Update_TargetRotation | 20 | 21 | 9 | 0 | 12 |
| 81 | Get_StrafeYawRotationOffset | 13 | 12 | 2 | 0 | 10 |
| 82 | Debug_ExperimentalStateMachine | 61 | 63 | 8 | 0 | 55 |
| 83 | Get_MMNotifyRecencyTimeOut | 7 | 6 | 1 | 0 | 5 |
| 84 | PlayLand | 7 | 6 | 1 | 0 | 5 |
| 85 | Update_CVarDrivenVariables | 20 | 26 | 13 | 0 | 13 |
| 86 | BlueprintThreadSafeUpdateAnimation | 12 | 11 | 3 | 0 | 8 |
| 87 | Update_Logic | 8 | 6 | 5 | 0 | 1 |
| 88 | PlayMovingLand | 10 | 9 | 1 | 0 | 8 |
| 89 | Get_AO_Yaw | 5 | 4 | 1 | 0 | 3 |
| 90 | GetGait | 4 | 3 | 1 | 0 | 2 |
| 91 | FromRotatorToAimOffset | 7 | 9 | 1 | 0 | 8 |
| 92 | GetMountControlRot | 3 | 2 | 1 | 0 | 1 |
| 93 | EventGraph | 34 | 33 | 15 | 0 | 18 |
| 94 | EventGraph.K2Node_Composite_0.SM Transition Debug Events | 50 | 36 | 24 | 0 | 12 |
| 95 | GetInteractionTransform | 3 | 2 | 1 | 0 | 1 |
| 96 | SetInteractionTransform | 2 | 2 | 1 | 0 | 1 |
| 97 | HandsIK | 2 | 0 | 0 | 0 | 0 |
| 98 | FeetIK | 2 | 0 | 0 | 0 | 0 |
| 99 | MovesetSwimming | 1 | 0 | 0 | 0 | 0 |
| 100 | LeaningAdditive | 2 | 0 | 0 | 0 | 0 |
| 101 | MovesetJumpStartLoopState | 1 | 0 | 0 | 0 | 0 |
| 102 | MovesetFallLoopState | 1 | 0 | 0 | 0 | 0 |
| 103 | MovesetFallLandState | 1 | 0 | 0 | 0 | 0 |
| 104 | MovesetJumpApexState | 1 | 0 | 0 | 0 | 0 |
| 105 | MovesetJumpStartState | 1 | 0 | 0 | 0 | 0 |
| 106 | MovesetPivotState | 1 | 0 | 0 | 0 | 0 |
| 107 | MovesetStopState | 1 | 0 | 0 | 0 | 0 |
| 108 | MovesetLoopState | 1 | 0 | 0 | 0 | 0 |
| 109 | MovesetStartState | 1 | 0 | 0 | 0 | 0 |
| 110 | MovesetIdleState | 1 | 0 | 0 | 0 | 0 |
| 111 | MovesetAdditives | 1 | 0 | 0 | 0 | 0 |
| 112 | RidingState | 1 | 0 | 0 | 0 | 0 |
| 113 | OverlayAimOffset | 2 | 0 | 0 | 0 | 0 |
| 114 | OverlayUpperBody | 2 | 0 | 0 | 0 | 0 |

## AnimGraph (40 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | pose | AnimGraphNode_Root_0:`Result` (input[0]) | Pose Link Structure | AnimGraphNode_BlendListByBool_1:`Pose` (output[0]) | Pose Link Structure |
| 2 | pose | AnimGraphNode_PoseSearchHistoryCollector_0:`Source` (input[0]) | Pose Link Structure | AnimGraphNode_ComponentToLocalSpace_1:`Pose` (output[0]) | Pose Link Structure |
| 3 | pose | AnimGraphNode_PoseSearchHistoryCollector_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_BlendListByBool_1:`BlendPose_1` (input[1]) | Pose Link Structure |
| 4 | pose | AnimGraphNode_OffsetRootBone_0:`Source` (input[0]) | Pose Link Structure | AnimGraphNode_UseCachedPose_0:`Pose` (output[0]) | Pose Link Structure |
| 5 | data | AnimGraphNode_OffsetRootBone_0:`MaxRotationError` (input[5]) | Float (single-precision) | K2Node_VariableGet_24:`Max Rotation Error` (output[0]) | Float (single-precision) |
| 6 | pose | AnimGraphNode_OffsetRootBone_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_LocalToComponentSpace_1:`LocalPose` (input[0]) | Pose Link Structure |
| 7 | pose | AnimGraphNode_LocalToComponentSpace_1:`ComponentPose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_FootPlacement_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 8 | pose | AnimGraphNode_ComponentToLocalSpace_1:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_LegIK_0:`Pose` (output[0]) | Component Space Pose Link Structure |
| 9 | pose | AnimGraphNode_LegIK_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_FootPlacement_0:`Pose` (output[0]) | Component Space Pose Link Structure |
| 10 | pose | AnimGraphNode_ApplyMeshSpaceAdditive_2:`Base` (input[0]) | Pose Link Structure | AnimGraphNode_MotionMatching_0:`Pose` (output[0]) | Pose Link Structure |
| 11 | pose | AnimGraphNode_ApplyMeshSpaceAdditive_2:`Additive` (input[1]) | Pose Link Structure | AnimGraphNode_BlendSpacePlayer_0:`Pose` (output[0]) | Pose Link Structure |
| 12 | pose | AnimGraphNode_ApplyMeshSpaceAdditive_2:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_ApplyMeshSpaceAdditive_0:`Base` (input[0]) | Pose Link Structure |
| 13 | pose | AnimGraphNode_ApplyMeshSpaceAdditive_0:`Additive` (input[1]) | Pose Link Structure | AnimGraphNode_DeadBlending_0:`Pose` (output[0]) | Pose Link Structure |
| 14 | pose | AnimGraphNode_ApplyMeshSpaceAdditive_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_BlendListByBool_4:`BlendPose_1` (input[1]) | Pose Link Structure |
| 15 | pose | AnimGraphNode_BlendListByBool_0:`BlendPose_0` (input[0]) | Pose Link Structure | AnimGraphNode_BlendSpacePlayer_1:`Pose` (output[0]) | Pose Link Structure |
| 16 | pose | AnimGraphNode_BlendListByBool_0:`BlendPose_1` (input[1]) | Pose Link Structure | AnimGraphNode_IdentityPose_1:`Pose` (output[0]) | Pose Link Structure |
| 17 | pose | AnimGraphNode_BlendListByBool_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_DeadBlending_0:`Source` (input[0]) | Pose Link Structure |
| 18 | pose | AnimGraphNode_TwoWayBlend_1:`B` (input[1]) | Pose Link Structure | AnimGraphNode_TwoWayBlend_0:`Pose` (output[0]) | Pose Link Structure |
| 19 | pose | AnimGraphNode_TwoWayBlend_0:`A` (input[0]) | Pose Link Structure | AnimGraphNode_StateMachine_1:`Pose` (output[0]) | Pose Link Structure |
| 20 | pose | AnimGraphNode_TwoWayBlend_0:`B` (input[1]) | Pose Link Structure | AnimGraphNode_BlendStack_0:`Pose` (output[0]) | Pose Link Structure |
| 21 | pose | AnimGraphNode_BlendListByBool_1:`BlendPose_0` (input[0]) | Pose Link Structure | AnimGraphNode_LinkedAnimLayer_4:`Pose` (output[0]) | Pose Link Structure |
| 22 | pose | AnimGraphNode_LinkedAnimLayer_5:`InPose` (input[0]) | Pose Link Structure | AnimGraphNode_BlendListByBool_4:`Pose` (output[0]) | Pose Link Structure |
| 23 | pose | AnimGraphNode_LinkedAnimLayer_5:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_SaveCachedPose_2:`Pose` (input[0]) | Pose Link Structure |
| 24 | pose | AnimGraphNode_UseCachedPose_1:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Slot_0:`Source` (input[0]) | Pose Link Structure |
| 25 | pose | AnimGraphNode_UseCachedPose_3:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Slot_2:`Source` (input[0]) | Pose Link Structure |
| 26 | pose | AnimGraphNode_SaveCachedPose_1:`Pose` (input[0]) | Pose Link Structure | AnimGraphNode_ComponentToLocalSpace_2:`Pose` (output[0]) | Pose Link Structure |
| 27 | pose | AnimGraphNode_Slot_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Inertialization_0:`Source` (input[0]) | Pose Link Structure |
| 28 | pose | AnimGraphNode_LayeredBoneBlend_0:`BasePose` (input[0]) | Pose Link Structure | AnimGraphNode_Slot_2:`Pose` (output[0]) | Pose Link Structure |
| 29 | pose | AnimGraphNode_LayeredBoneBlend_0:`BlendPoses_0` (input[1]) | Pose Link Structure | AnimGraphNode_Inertialization_0:`Pose` (output[0]) | Pose Link Structure |
| 30 | pose | AnimGraphNode_LayeredBoneBlend_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Slot_3:`Source` (input[0]) | Pose Link Structure |
| 31 | pose | AnimGraphNode_Slot_3:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Inertialization_1:`Source` (input[0]) | Pose Link Structure |
| 32 | pose | AnimGraphNode_Inertialization_1:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_LinkedAnimLayer_6:`BeforeAim` (input[0]) | Pose Link Structure |
| 33 | pose | AnimGraphNode_LinkedAnimLayer_2:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_Slot_1:`Source` (input[0]) | Pose Link Structure |
| 34 | pose | AnimGraphNode_Slot_1:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_BlendListByBool_4:`BlendPose_0` (input[0]) | Pose Link Structure |
| 35 | data | AnimGraphNode_LinkedAnimLayer_6:`Yaw` (input[1]) | Float (double-precision) | K2Node_CallFunction_2:`X` (output[0]) | Float (double-precision) |
| 36 | data | AnimGraphNode_LinkedAnimLayer_6:`Pitch` (input[2]) | Float (double-precision) | K2Node_CallFunction_2:`Y` (output[1]) | Float (double-precision) |
| 37 | pose | AnimGraphNode_LinkedAnimLayer_6:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_LocalToComponentSpace_2:`LocalPose` (input[0]) | Pose Link Structure |
| 38 | data | K2Node_CallFunction_2:`InVec` (input[0]) | Vector 2D Structure | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Vector 2D Structure |
| 39 | pose | AnimGraphNode_LocalToComponentSpace_2:`ComponentPose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_TwoBoneIK_2:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 40 | pose | AnimGraphNode_ComponentToLocalSpace_2:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_TwoBoneIK_2:`Pose` (output[0]) | Component Space Pose Link Structure |

## AnimGraph.AnimGraphNode_MotionMatching_0.AnimationBlendStackGraph_0 (27 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | pose | AnimGraphNode_BlendStackResult_0:`Result` (input[0]) | Pose Link Structure | AnimGraphNode_ComponentToLocalSpace_0:`Pose` (output[0]) | Pose Link Structure |
| 2 | pose | AnimGraphNode_BlendStackInput_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_LocalToComponentSpace_0:`LocalPose` (input[0]) | Pose Link Structure |
| 3 | pose | AnimGraphNode_LocalToComponentSpace_0:`ComponentPose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_OrientationWarping_1:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 4 | pose | AnimGraphNode_ComponentToLocalSpace_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_Steering_1:`Pose` (output[0]) | Component Space Pose Link Structure |
| 5 | pose | AnimGraphNode_ResetRoot_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_OrientationWarping_1:`Pose` (output[0]) | Component Space Pose Link Structure |
| 6 | pose | AnimGraphNode_ResetRoot_0:`Pose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_Steering_1:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 7 | data | AnimGraphNode_OrientationWarping_1:`Alpha` (input[1]) | Float (single-precision) | K2Node_CallFunction_3:`OutValue` (output[0]) | Float (single-precision) |
| 8 | data | AnimGraphNode_OrientationWarping_1:`LocomotionDirection` (input[3]) | Vector | K2Node_VariableGet_2:`LastNonZeroVelocity` (output[0]) | Vector |
| 9 | data | AnimGraphNode_OrientationWarping_1:`CurrentAnimAsset` (input[4]) | Animation Asset Object Reference | K2Node_DynamicCast_0:`AsAnim Sequence` (output[0]) | Anim Sequence Object Reference |
| 10 | data | AnimGraphNode_OrientationWarping_1:`CurrentAnimAssetTime` (input[5]) | Float (single-precision) | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 11 | data | AnimGraphNode_Steering_1:`TargetOrientation` (input[2]) | Quat Structure | K2Node_CallFunction_11:`ReturnValue` (output[0]) | Quat Structure |
| 12 | data | AnimGraphNode_Steering_1:`CurrentAnimAsset` (input[7]) | Animation Asset Object Reference | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Animation Asset Object Reference |
| 13 | data | AnimGraphNode_Steering_1:`CurrentAnimAssetTime` (input[8]) | Float (single-precision) | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Float (single-precision) |
| 14 | data | K2Node_CallFunction_9:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_5:`Value` (output[0]) | Anim Node Reference Structure |
| 15 | data | K2Node_CallFunction_10:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_5:`Value` (output[0]) | Anim Node Reference Structure |
| 16 | data | AnimGraphNode_Steering_0:`bAlphaBoolEnabled` (input[1]) | Boolean | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean |
| 17 | data | AnimGraphNode_Steering_0:`TargetOrientation` (input[2]) | Quat Structure | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Quat Structure |
| 18 | data | AnimGraphNode_Steering_0:`CurrentAnimAsset` (input[7]) | Animation Asset Object Reference | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Animation Asset Object Reference |
| 19 | data | AnimGraphNode_Steering_0:`CurrentAnimAssetTime` (input[8]) | Float (single-precision) | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (single-precision) |
| 20 | data | K2Node_CallFunction_4:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_0:`Value` (output[0]) | Anim Node Reference Structure |
| 21 | data | K2Node_CallFunction_6:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_0:`Value` (output[0]) | Anim Node Reference Structure |
| 22 | data | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names | K2Node_VariableGet_0:`CurrentDatabaseTags` (output[0]) | Array of Names |
| 23 | data | K2Node_CallFunction_0:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_4:`Value` (output[0]) | Anim Node Reference Structure |
| 24 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Animation Asset Object Reference | K2Node_DynamicCast_0:`Object` (input[0]) | Object Reference |
| 25 | data | K2Node_CallFunction_3:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_DynamicCast_0:`AsAnim Sequence` (output[0]) | Anim Sequence Object Reference |
| 26 | data | K2Node_CallFunction_3:`Time` (input[2]) | Float (single-precision) | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 27 | data | K2Node_CallFunction_1:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_4:`Value` (output[0]) | Anim Node Reference Structure |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_0.Idle Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_1.Transition to Idle Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_3.Transition to Locomotion Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_4.Locomotion Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_0.Transition (1 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_1.Transition (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_1:`A` (input[0]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_2.Transition (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 3 | data | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 4 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_3.Transition (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_VariableGet_0:`NoValidAnim` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_BreakStruct_0:`Loop_10_8449993743CEC16731CC8FAB59BD2480` (output[0]) | Boolean |
| 4 | data | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_4.Transition (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_VariableGet_1:`Stance` (output[0]) | E_Stance Enum | K2Node_EnumInequality_1:`A` (input[0]) | E_Stance Enum |
| 3 | data | K2Node_EnumInequality_1:`B` (input[1]) | E_Stance Enum | K2Node_VariableGet_2:`Stance_LastFrame` (output[0]) | E_Stance Enum |
| 4 | data | K2Node_EnumInequality_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_11:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_11:`A` (input[0]) | Float (double-precision) |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_12.Transition (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_AnimGetter_0:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean |
| 7 | data | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 8 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 9 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_0:`A` (input[0]) | Boolean |
| 10 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean |
| 11 | data | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_19.Transition (13 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_VariableGet_8:`Stance` (output[0]) | E_Stance Enum | K2Node_EnumInequality_1:`A` (input[0]) | E_Stance Enum |
| 3 | data | K2Node_EnumInequality_1:`B` (input[1]) | E_Stance Enum | K2Node_VariableGet_2:`Stance_LastFrame` (output[0]) | E_Stance Enum |
| 4 | data | K2Node_EnumInequality_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_6:`B` (input[1]) | Boolean |
| 5 | data | K2Node_VariableGet_9:`MovementDirection` (output[0]) | E_MovementDirection Enum | K2Node_EnumInequality_0:`A` (input[0]) | E_MovementDirection Enum |
| 6 | data | K2Node_VariableGet_4:`MovementDirectionLastFrame` (output[0]) | E_MovementDirection Enum | K2Node_EnumInequality_0:`B` (input[1]) | E_MovementDirection Enum |
| 7 | data | K2Node_EnumInequality_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_6:`A` (input[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_6:`C` (input[2]) | Boolean | K2Node_EnumInequality_2:`ReturnValue` (output[0]) | Boolean |
| 9 | data | K2Node_CommutativeAssociativeBinaryOperator_6:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean |
| 10 | data | K2Node_VariableGet_5:`Gait` (output[0]) | E_Gait Enum | K2Node_EnumInequality_2:`A` (input[0]) | E_Gait Enum |
| 11 | data | K2Node_EnumInequality_2:`B` (input[1]) | E_Gait Enum | K2Node_VariableGet_6:`Gait_LastFrame` (output[0]) | E_Gait Enum |
| 12 | data | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 13 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_20.Transition (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 3 | data | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) | K2Node_Select_2:`ReturnValue` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 7 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 8 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_1:`TargetArray` (input[0]) | Array of Names |
| 9 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 10 | data | K2Node_CallArrayFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 11 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_2:`Index` (input[2]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_6.Transition to In Air Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_7.In Air Loop (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_14.Transition (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_VariableGet_0:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementMode Enum |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_15.Transition (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_VariableGet_0:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementMode Enum |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_26.Transition (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_Select_0:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_0:`ReturnValue` (output[0]) | Float (single-precision) |
| 5 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_Select_0:`Option 1` (input[1]) | Boolean |
| 6 | data | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 7 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 8 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_9.                (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_18.Transition (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_21.Transition (17 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_5:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_PromotableOperator_10:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 3 | data | K2Node_PromotableOperator_10:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_6:`A` (input[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_6:`B` (input[1]) | Boolean | K2Node_PromotableOperator_11:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_6:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_5:`B` (input[1]) | Boolean |
| 6 | data | K2Node_PromotableOperator_11:`A` (input[0]) | Float (double-precision) | K2Node_AnimGetter_1:`ReturnValue` (output[0]) | Float (single-precision) |
| 7 | data | K2Node_VariableGet_0:`TargetRotation` (output[0]) | Rotator | K2Node_CallFunction_2:`A` (input[0]) | Rotator |
| 8 | data | K2Node_VariableGet_3:`TargetRotationOnTransitionStart` (output[0]) | Rotator | K2Node_CallFunction_2:`B` (input[1]) | Rotator |
| 9 | data | K2Node_CallFunction_2:`ReturnValue_Yaw` (output[2]) | Float (single-precision) | K2Node_CallFunction_4:`A` (input[0]) | Float (double-precision) |
| 10 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 11 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_5:`A` (input[0]) | Boolean |
| 12 | data | K2Node_CommutativeAssociativeBinaryOperator_5:`C` (input[2]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 13 | data | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 14 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 15 | data | K2Node_BreakStruct_0:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_1:`TargetArray` (input[0]) | Array of Names |
| 16 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 17 | data | K2Node_CallArrayFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_10.          (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_25.Transition (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_5.Idle Break (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_6.Transition (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_AnimGetter_0:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateConduitNode_0.Conduit (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_16.Transition (1 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_17.Transition (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_1:`A` (input[0]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_23.Transition (1 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_VariableGet_1:`NotifyTransition_Re-Transition` (output[0]) | Boolean |

## AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateTransitionNode_10.Transition (1 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | AnimGraphNode_TransitionResult_0:`bCanEnterTransition` (input[0]) | Boolean | K2Node_VariableGet_3:`NotifyTransition_ToLoop` (output[0]) | Boolean |

## AnimGraph.AnimGraphNode_BlendStack_0.AnimationBlendStackGraph_0 (33 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | pose | AnimGraphNode_BlendStackResult_0:`Result` (input[0]) | Pose Link Structure | AnimGraphNode_ComponentToLocalSpace_0:`Pose` (output[0]) | Pose Link Structure |
| 2 | data | AnimGraphNode_BlendStackInput_0:`PlayRate` (input[0]) | Float (single-precision) | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | pose | AnimGraphNode_BlendStackInput_0:`Pose` (output[0]) | Pose Link Structure | AnimGraphNode_LocalToComponentSpace_0:`LocalPose` (input[0]) | Pose Link Structure |
| 4 | pose | AnimGraphNode_Steering_1:`ComponentPose` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_LocalToComponentSpace_0:`ComponentPose` (output[0]) | Component Space Pose Link Structure |
| 5 | data | AnimGraphNode_Steering_1:`TargetOrientation` (input[2]) | Quat Structure | K2Node_CallFunction_11:`ReturnValue` (output[0]) | Quat Structure |
| 6 | data | AnimGraphNode_Steering_1:`CurrentAnimAsset` (input[7]) | Animation Asset Object Reference | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Animation Asset Object Reference |
| 7 | data | AnimGraphNode_Steering_1:`CurrentAnimAssetTime` (input[8]) | Float (single-precision) | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (single-precision) |
| 8 | pose | AnimGraphNode_Steering_1:`Pose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_Steering_2:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 9 | data | K2Node_CallFunction_1:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_1:`Value` (output[0]) | Anim Node Reference Structure |
| 10 | data | K2Node_CallFunction_5:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_1:`Value` (output[0]) | Anim Node Reference Structure |
| 11 | pose | AnimGraphNode_OrientationWarping_1:`ComponentPose` (input[0]) | Component Space Pose Link Structure | K2Node_Knot_0:`OutputPin` (output[0]) | Component Space Pose Link Structure |
| 12 | data | AnimGraphNode_OrientationWarping_1:`Alpha` (input[1]) | Float (single-precision) | K2Node_CallFunction_9:`OutValue` (output[0]) | Float (single-precision) |
| 13 | data | AnimGraphNode_OrientationWarping_1:`LocomotionDirection` (input[3]) | Vector | K2Node_VariableGet_1:`LastNonZeroVelocity` (output[0]) | Vector |
| 14 | pose | AnimGraphNode_OrientationWarping_1:`Pose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_ResetRoot_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 15 | data | K2Node_CallFunction_16:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_4:`Value` (output[0]) | Anim Node Reference Structure |
| 16 | data | K2Node_CallFunction_16:`ReturnValue` (output[0]) | Animation Asset Object Reference | K2Node_DynamicCast_2:`Object` (input[0]) | Object Reference |
| 17 | data | K2Node_CallFunction_9:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_DynamicCast_2:`AsAnim Sequence` (output[0]) | Anim Sequence Object Reference |
| 18 | data | K2Node_CallFunction_9:`Time` (input[2]) | Float (single-precision) | K2Node_CallFunction_17:`ReturnValue` (output[0]) | Float (single-precision) |
| 19 | data | K2Node_CallFunction_17:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_4:`Value` (output[0]) | Anim Node Reference Structure |
| 20 | pose | AnimGraphNode_ResetRoot_0:`Pose` (output[0]) | Component Space Pose Link Structure | AnimGraphNode_ComponentToLocalSpace_0:`ComponentPose` (input[0]) | Component Space Pose Link Structure |
| 21 | data | K2Node_CallFunction_2:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_0:`Value` (output[0]) | Anim Node Reference Structure |
| 22 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Animation Asset Object Reference | AnimGraphNode_Steering_2:`CurrentAnimAsset` (input[7]) | Animation Asset Object Reference |
| 23 | data | K2Node_CallFunction_14:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_0:`Value` (output[0]) | Anim Node Reference Structure |
| 24 | data | K2Node_CallFunction_14:`ReturnValue` (output[0]) | Float (single-precision) | AnimGraphNode_Steering_2:`CurrentAnimAssetTime` (input[8]) | Float (single-precision) |
| 25 | data | K2Node_CallFunction_21:`ReturnValue` (output[0]) | Quat Structure | AnimGraphNode_Steering_2:`TargetOrientation` (input[2]) | Quat Structure |
| 26 | pose | K2Node_Knot_0:`InputPin` (input[0]) | Component Space Pose Link Structure | AnimGraphNode_Steering_2:`Pose` (output[0]) | Component Space Pose Link Structure |
| 27 | data | K2Node_CallFunction_18:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_2:`Value` (output[0]) | Anim Node Reference Structure |
| 28 | data | K2Node_CallFunction_18:`ReturnValue` (output[0]) | Animation Asset Object Reference | K2Node_DynamicCast_3:`Object` (input[0]) | Object Reference |
| 29 | data | K2Node_CallFunction_19:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_DynamicCast_3:`AsAnim Sequence` (output[0]) | Anim Sequence Object Reference |
| 30 | data | K2Node_CallFunction_19:`Time` (input[2]) | Float (single-precision) | K2Node_CallFunction_20:`ReturnValue` (output[0]) | Float (single-precision) |
| 31 | data | K2Node_CallFunction_19:`OutValue` (output[0]) | Float (single-precision) | AnimGraphNode_Steering_2:`Alpha` (input[1]) | Float (single-precision) |
| 32 | data | K2Node_CallFunction_20:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_2:`Value` (output[0]) | Anim Node Reference Structure |
| 33 | data | K2Node_CallFunction_4:`BlendStackInput` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_5:`Value` (output[0]) | Anim Node Reference Structure |

## SetReferences (10 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_DynamicCast_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Pawn Object Reference | K2Node_DynamicCast_1:`Object` (input[1]) | Object Reference |
| 3 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_DynamicCast_1:`then` (output[0]) | Exec |
| 4 | data | K2Node_VariableSet_0:`Character` (input[1]) | ACFCharacter Object Reference | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference |
| 5 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableSet_0:`Output_Get` (output[1]) | ACFCharacter Object Reference | K2Node_CallFunction_1:`self` (input[0]) | Actor Object Reference |
| 7 | exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec | K2Node_VariableSet_5:`then` (output[0]) | Exec |
| 8 | data | K2Node_VariableSet_4:`MotionComp` (input[1]) | ACFMotion Matching Component BP Object Reference | K2Node_CallFunction_1:`ReturnValue` (output[0]) | ACFMotion Matching Component BP Object Reference |
| 9 | data | K2Node_VariableSet_5:`CharacterMovement` (input[1]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_2:`ReturnValue` (output[0]) | ACFCharacter Movement Component Object Reference |
| 10 | data | K2Node_DynamicCast_1:`AsACFCharacter` (output[2]) | ACFCharacter Object Reference | K2Node_CallFunction_2:`self` (input[0]) | ACFCharacter Object Reference |

## EnableSteering (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_0:`MovementState` (output[0]) | E_MovementState Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementState Enum |
| 4 | data | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean | K2Node_EnumEquality_3:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_VariableGet_3:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_3:`A` (input[0]) | E_MovementMode Enum |

## Update_Trajectory (26 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_1:`then` (output[0]) | Exec | K2Node_CallFunction_4:`execute` (input[0]) | Exec |
| 2 | pose | K2Node_VariableGet_4:`TrajectoryGenerationData_Moving` (output[0]) | Pose Search Trajectory Data Structure | K2Node_Select_2:`Option 1` (input[1]) | Pose Search Trajectory Data Structure (by ref) |
| 3 | data | K2Node_VariableGet_2:`Trajectory` (output[0]) | Transform Trajectory Structure | K2Node_CallFunction_4:`InOutTrajectory` (input[4]) | Transform Trajectory Structure (by ref) |
| 4 | data | K2Node_VariableGet_3:`PreviousDesiredControllerYaw` (output[0]) | Float (single-precision) | K2Node_CallFunction_4:`InOutDesiredControllerYawLastUpdate` (input[5]) | Float (single-precision) (by ref) |
| 5 | data | K2Node_PropertyAccess_0:`Value` (output[0]) | Anim Instance Object Reference | K2Node_CallFunction_4:`InAnimInstance` (input[1]) | Object Reference |
| 6 | data | K2Node_PropertyAccess_2:`Value` (output[0]) | Float (single-precision) | K2Node_CallFunction_4:`InDeltaTime` (input[3]) | Float (single-precision) |
| 7 | pose | K2Node_CallFunction_4:`InTrajectoryData` (input[2]) | Pose Search Trajectory Data Structure (by ref) | K2Node_Select_2:`ReturnValue` (output[0]) | Pose Search Trajectory Data Structure (by ref) |
| 8 | exec | K2Node_CallFunction_4:`then` (output[0]) | Exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec |
| 9 | data | K2Node_CallFunction_4:`OutTrajectory` (output[1]) | Transform Trajectory Structure | K2Node_CallFunction_6:`InTrajectory` (input[2]) | Transform Trajectory Structure (by ref) |
| 10 | data | K2Node_CallFunction_6:`AnimInstance` (input[1]) | Anim Instance Object Reference | K2Node_Self_0:`self` (output[0]) | Self Object Reference |
| 11 | exec | K2Node_CallFunction_6:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 12 | data | K2Node_CallFunction_6:`OutTrajectory` (output[1]) | Transform Trajectory Structure | K2Node_VariableSet_0:`Trajectory` (input[1]) | Transform Trajectory Structure |
| 13 | pose | K2Node_CallFunction_6:`CollisionResult` (output[2]) | Pose Search Trajectory World Collision Results Structure | K2Node_VariableSet_1:`TrajectoryCollision` (input[1]) | Pose Search Trajectory World Collision Results Structure |
| 14 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_VariableSet_1:`then` (output[0]) | Exec |
| 15 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 16 | pose | K2Node_Select_2:`Option 0` (input[0]) | Pose Search Trajectory Data Structure (by ref) | K2Node_VariableGet_0:`TrajectoryGenerationData_Idle` (output[0]) | Pose Search Trajectory Data Structure |
| 17 | data | K2Node_Select_2:`Index` (input[2]) | Boolean | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean |
| 18 | data | K2Node_VariableGet_12:`Speed2D` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) |
| 19 | exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec | K2Node_VariableSet_2:`then` (output[0]) | Exec |
| 20 | data | K2Node_VariableSet_3:`Trj_FutureVelocity` (input[1]) | Vector | K2Node_CallFunction_3:`OutVelocity` (output[0]) | Vector |
| 21 | data | K2Node_CallFunction_2:`InTrajectory` (input[0]) | Transform Trajectory Structure (by ref) | K2Node_VariableGet_5:`Trajectory` (output[0]) | Transform Trajectory Structure |
| 22 | data | K2Node_CallFunction_2:`OutVelocity` (output[0]) | Vector | K2Node_VariableSet_2:`Trj_CurrentVelocity` (input[1]) | Vector |
| 23 | exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec | K2Node_VariableSet_4:`then` (output[0]) | Exec |
| 24 | data | K2Node_CallFunction_3:`InTrajectory` (input[0]) | Transform Trajectory Structure (by ref) | K2Node_VariableGet_6:`Trajectory` (output[0]) | Transform Trajectory Structure |
| 25 | data | K2Node_CallFunction_0:`InTrajectory` (input[0]) | Transform Trajectory Structure (by ref) | K2Node_VariableGet_1:`Trajectory` (output[0]) | Transform Trajectory Structure |
| 26 | data | K2Node_CallFunction_0:`OutVelocity` (output[0]) | Vector | K2Node_VariableSet_4:`Trj_PastVelocity` (input[1]) | Vector |

## Update_EssentialValues (52 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 3 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_ExecutionSequence_0:`then_3` (output[3]) | Exec | K2Node_VariableSet_19:`execute` (input[0]) | Exec |
| 6 | exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 7 | data | K2Node_VariableSet_2:`Acceleration_0` (input[1]) | Vector | K2Node_PropertyAccess_2:`Value` (output[0]) | Vector |
| 8 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 9 | data | K2Node_VariableSet_2:`Output_Get` (output[1]) | Vector | K2Node_CallFunction_14:`A` (input[0]) | Vector |
| 10 | data | K2Node_CallFunction_14:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_1:`A` (input[0]) | Float (double-precision) |
| 11 | data | K2Node_VariableSet_4:`AccelerationAmount` (input[1]) | Float (double-precision) | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (double-precision) |
| 12 | exec | K2Node_VariableSet_4:`then` (output[0]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 13 | data | K2Node_VariableSet_4:`Output_Get` (output[1]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 14 | data | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean | K2Node_VariableSet_5:`HasAcceleration` (input[1]) | Boolean |
| 15 | exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec | K2Node_VariableSet_19:`then` (output[0]) | Exec |
| 16 | data | K2Node_VariableSet_6:`Velocity` (input[1]) | Vector | K2Node_PropertyAccess_3:`Value` (output[0]) | Vector |
| 17 | exec | K2Node_VariableSet_6:`then` (output[0]) | Exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec |
| 18 | data | K2Node_VariableSet_6:`Output_Get` (output[1]) | Vector | K2Node_CallFunction_15:`A` (input[0]) | Vector |
| 19 | data | K2Node_CallFunction_15:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_VariableSet_7:`Speed2D` (input[1]) | Float (double-precision) |
| 20 | exec | K2Node_VariableSet_7:`then` (output[0]) | Exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec |
| 21 | data | K2Node_VariableSet_7:`Output_Get` (output[1]) | Float (double-precision) | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) |
| 22 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_VariableSet_8:`HasVelocity` (input[1]) | Boolean |
| 23 | exec | K2Node_VariableSet_8:`then` (output[0]) | Exec | K2Node_VariableSet_16:`execute` (input[0]) | Exec |
| 24 | exec | K2Node_VariableSet_11:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 25 | data | K2Node_VariableSet_11:`CharacterTransform` (input[1]) | Transform | K2Node_PropertyAccess_0:`Value` (output[0]) | Transform (by ref) |
| 26 | exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec | K2Node_VariableSet_16:`then` (output[0]) | Exec |
| 27 | data | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean | K2Node_VariableGet_9:`HasVelocity` (output[0]) | Boolean |
| 28 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_VariableSet_27:`execute` (input[0]) | Exec |
| 29 | data | K2Node_VariableSet_27:`LastNonZeroVelocity` (input[1]) | Vector | K2Node_VariableGet_27:`Velocity` (output[0]) | Vector |
| 30 | data | K2Node_VariableSet_16:`VelocityAcceleration` (input[1]) | Vector | K2Node_PromotableOperator_5:`ReturnValue` (output[0]) | Vector |
| 31 | data | K2Node_VariableGet_0:`Velocity` (output[0]) | Vector | K2Node_PromotableOperator_4:`A` (input[0]) | Vector |
| 32 | data | K2Node_PromotableOperator_4:`B` (input[1]) | Vector | K2Node_VariableGet_17:`Velocity_LastFrame` (output[0]) | Vector |
| 33 | data | K2Node_PromotableOperator_4:`ReturnValue` (output[0]) | Vector | K2Node_PromotableOperator_5:`A` (input[0]) | Vector |
| 34 | data | K2Node_PromotableOperator_5:`B` (input[1]) | Float (double-precision) | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Float (double-precision) |
| 35 | data | K2Node_VariableSet_19:`Velocity_LastFrame` (input[1]) | Vector | K2Node_VariableGet_3:`Velocity` (output[0]) | Vector |
| 36 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Float (double-precision) | K2Node_PropertyAccess_5:`Value` (output[0]) | Float (single-precision) |
| 37 | exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 38 | data | K2Node_VariableSet_1:`RootTransform` (input[1]) | Transform | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Transform |
| 39 | data | K2Node_CallFunction_12:`Location` (input[0]) | Vector | K2Node_CallFunction_19:`Location` (output[0]) | Vector |
| 40 | data | K2Node_CallFunction_12:`Rotation_Roll` (input[1]) | Float (single-precision) | K2Node_CallFunction_5:`Roll` (output[0]) | Float (single-precision) |
| 41 | data | K2Node_CallFunction_12:`Rotation_Pitch` (input[2]) | Float (single-precision) | K2Node_CallFunction_5:`Pitch` (output[1]) | Float (single-precision) |
| 42 | data | K2Node_CallFunction_12:`Rotation_Yaw` (input[3]) | Float (single-precision) | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 43 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_5:`Yaw` (output[2]) | Float (single-precision) |
| 44 | data | K2Node_CallFunction_3:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_0:`Value` (output[0]) | Anim Node Reference Structure |
| 45 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Transform | K2Node_CallFunction_19:`InTransform` (input[0]) | Transform (by ref) |
| 46 | data | K2Node_CallFunction_19:`Rotation` (output[1]) | Rotator | K2Node_CallFunction_5:`InRot` (input[0]) | Rotator |
| 47 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_VariableGet_5:`OffsetRootBoneEnabled` (output[0]) | Boolean |
| 48 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_VariableSet_12:`execute` (input[0]) | Exec |
| 49 | data | K2Node_VariableSet_12:`RootTransform` (input[1]) | Transform | K2Node_VariableGet_2:`CharacterTransform` (output[0]) | Transform |
| 50 | data | K2Node_VariableSet_0:`CharacterTransform_LastFrame` (input[1]) | Transform | K2Node_VariableGet_4:`CharacterTransform` (output[0]) | Transform |
| 51 | data | K2Node_PropertyAccess_1:`Value` (output[0]) | Float (single-precision) | K2Node_CallFunction_1:`B` (input[1]) | Float (double-precision) |
| 52 | data | K2Node_VariableSet_3:`Acceleration_LastFrame` (input[1]) | Vector | K2Node_VariableGet_7:`Acceleration_0` (output[0]) | Vector |

## IsMoving (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_1:`Trj_FutureVelocity` (output[0]) | Vector | K2Node_PromotableOperator_2:`A` (input[0]) | Vector |
| 4 | data | K2Node_VariableGet_2:`Velocity` (output[0]) | Vector | K2Node_PromotableOperator_3:`A` (input[0]) | Vector |
| 5 | data | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_VariableGet_3:`Acceleration_0` (output[0]) | Vector | K2Node_PromotableOperator_0:`A` (input[0]) | Vector |

## IsStarting (12 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_5:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_VariableGet_2:`Velocity` (output[0]) | Vector | K2Node_CallFunction_3:`A` (input[0]) | Vector |
| 7 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_4:`A` (input[0]) | Float (double-precision) |
| 8 | data | K2Node_VariableGet_1:`Trj_FutureVelocity` (output[0]) | Vector | K2Node_CallFunction_0:`A` (input[0]) | Vector |
| 9 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_5:`A` (input[0]) | Float (double-precision) |
| 10 | data | K2Node_PromotableOperator_4:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_5:`B` (input[1]) | Float (double-precision) |
| 11 | data | K2Node_VariableGet_0:`CurrentDatabaseTags` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 12 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_5:`A` (input[0]) | Boolean |

## Update_MotionMatching (17 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`Node` (output[2]) | Anim Node Reference Structure (by ref) | K2Node_CallFunction_1:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 3 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_CallFunction_3:`then` (output[0]) | Exec |
| 4 | data | K2Node_CallFunction_1:`MotionMatchingNode` (output[0]) | Motion Matching Anim Node Reference Structure | K2Node_CallFunction_3:`MotionMatchingNode` (input[1]) | Motion Matching Anim Node Reference Structure (by ref) |
| 5 | data | K2Node_CallFunction_1:`MotionMatchingNode` (output[0]) | Motion Matching Anim Node Reference Structure | K2Node_CallFunction_2:`MotionMatchingNode` (input[1]) | Motion Matching Anim Node Reference Structure (by ref) |
| 6 | exec | K2Node_CallFunction_3:`execute` (input[0]) | Exec | K2Node_EvaluateChooser2_1:`execute` (output[0]) | Exec |
| 7 | pose | K2Node_CallFunction_3:`Databases` (input[2]) | Array of Pose Search Database Object References | K2Node_EvaluateChooser2_1:`Result` (output[1]) | Array of Pose Search Database Object References |
| 8 | pose | K2Node_CallFunction_3:`InterruptMode` (input[3]) | EPoseSearchInterruptMode Enum | K2Node_CallFunction_0:`ReturnValue` (output[0]) | EPoseSearchInterruptMode Enum |
| 9 | exec | K2Node_EvaluateChooser2_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 10 | data | K2Node_EvaluateChooser2_1:`ACF_MMTemplate_ABP_C` (input[1]) | ACF MMTemplate ABP Object Reference | K2Node_Self_0:`self` (output[0]) | Self Object Reference |
| 11 | pose | K2Node_CallFunction_0:`ReturnValue` (output[0]) | EPoseSearchInterruptMode Enum | K2Node_CallFunction_2:`InterruptMode` (input[3]) | EPoseSearchInterruptMode Enum |
| 12 | data | K2Node_Self_0:`self` (output[0]) | Self Object Reference | K2Node_EvaluateChooser2_0:`ACF_MMTemplate_ABP_C` (input[1]) | ACF MMTemplate ABP Object Reference |
| 13 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_VariableGet_24:`UseDenseDB` (output[0]) | Boolean |
| 14 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_EvaluateChooser2_0:`execute` (input[0]) | Exec |
| 15 | exec | K2Node_EvaluateChooser2_0:`execute` (output[0]) | Exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec |
| 16 | pose | K2Node_EvaluateChooser2_0:`Result` (output[1]) | Array of Pose Search Database Object References | K2Node_CallFunction_2:`Databases` (input[2]) | Array of Pose Search Database Object References |
| 17 | exec | K2Node_CallFunction_2:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |

## Update_States (37 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 3 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_VariableSet_10:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_ExecutionSequence_0:`then_3` (output[3]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 6 | exec | K2Node_ExecutionSequence_0:`then_4` (output[4]) | Exec | K2Node_VariableSet_11:`execute` (input[0]) | Exec |
| 7 | data | K2Node_VariableSet_0:`MovementMode_LastFrame` (input[1]) | E_MovementMode Enum | K2Node_VariableGet_0:`MovementMode` (output[0]) | E_MovementMode Enum |
| 8 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_0:`execute` (input[0]) | Exec |
| 9 | data | K2Node_SwitchEnum_0:`Selection` (input[1]) | EMovementMode Enum | K2Node_PropertyAccess_5:`Value` (output[0]) | EMovementMode Enum |
| 10 | exec | K2Node_SwitchEnum_0:`MOVE_None` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 11 | exec | K2Node_SwitchEnum_0:`MOVE_Walking` (output[1]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 12 | exec | K2Node_SwitchEnum_0:`MOVE_NavWalking` (output[2]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 13 | exec | K2Node_SwitchEnum_0:`MOVE_Falling` (output[3]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 14 | exec | K2Node_SwitchEnum_0:`MOVE_Flying` (output[5]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 15 | exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 16 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 17 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_VariableSet_5:`then` (output[0]) | Exec |
| 18 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 19 | data | K2Node_VariableGet_3:`MovementState` (output[0]) | E_MovementState Enum | K2Node_VariableSet_5:`MovementState_LastFrame` (input[1]) | E_MovementState Enum |
| 20 | data | K2Node_VariableSet_6:`Gait_LastFrame` (input[1]) | E_Gait Enum | K2Node_VariableGet_1:`Gait` (output[0]) | E_Gait Enum |
| 21 | exec | K2Node_VariableSet_6:`then` (output[0]) | Exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec |
| 22 | data | K2Node_SwitchEnum_1:`Selection` (input[1]) | E_Gait Enum | K2Node_PropertyAccess_0:`Value` (output[0]) | E_Gait Enum |
| 23 | exec | K2Node_SwitchEnum_1:`NewEnumerator0` (output[0]) | Exec | K2Node_VariableSet_16:`execute` (input[0]) | Exec |
| 24 | exec | K2Node_SwitchEnum_1:`NewEnumerator1` (output[1]) | Exec | K2Node_VariableSet_9:`execute` (input[0]) | Exec |
| 25 | exec | K2Node_SwitchEnum_1:`NewEnumerator2` (output[2]) | Exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec |
| 26 | data | K2Node_VariableSet_11:`Stance_LastFrame` (input[1]) | E_Stance Enum | K2Node_VariableGet_7:`Stance` (output[0]) | E_Stance Enum |
| 27 | exec | K2Node_VariableSet_11:`then` (output[0]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 28 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_PropertyAccess_1:`Value` (output[0]) | Boolean |
| 29 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_VariableSet_13:`execute` (input[0]) | Exec |
| 30 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_VariableSet_12:`execute` (input[0]) | Exec |
| 31 | data | K2Node_VariableGet_6:`RotationMode` (output[0]) | E_RotationMode Enum | K2Node_VariableSet_10:`RotationMode_LastFrame` (input[1]) | E_RotationMode Enum |
| 32 | exec | K2Node_VariableSet_10:`then` (output[0]) | Exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec |
| 33 | data | K2Node_VariableGet_8:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_VariableGet_11:`self` (input[0]) | Character Movement Component Object Reference |
| 34 | data | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean | K2Node_PropertyAccess_2:`Value` (output[0]) | Boolean |
| 35 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_VariableSet_14:`execute` (input[0]) | Exec |
| 36 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_VariableSet_15:`execute` (input[0]) | Exec |
| 37 | data | K2Node_VariableSet_8:`Gait` (input[1]) | E_Gait Enum | K2Node_PropertyAccess_4:`Value` (output[0]) | E_Gait Enum |

## Get_DesiredFacing (9 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_0:`Trajectory` (output[0]) | Transform Trajectory Structure | K2Node_CallFunction_0:`InTrajectory` (input[0]) | Transform Trajectory Structure (by ref) |
| 3 | data | K2Node_CallFunction_0:`OutTrajectorySample` (output[0]) | Transform Trajectory Sample Structure | K2Node_BreakStruct_0:`TransformTrajectorySample` (input[0]) | Transform Trajectory Sample Structure (by ref) |
| 4 | data | K2Node_BreakStruct_0:`Facing` (output[0]) | Quat Structure | K2Node_Select_0:`Option 0` (input[0]) | Quat Structure |
| 5 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Quat Structure | K2Node_Select_0:`ReturnValue` (output[0]) | Quat Structure |
| 6 | data | K2Node_Select_0:`Option 1` (input[1]) | Quat Structure | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Quat Structure |
| 7 | data | K2Node_Select_0:`Index` (input[2]) | Boolean | K2Node_VariableGet_2:`UseExperimentalStateMachine` (output[0]) | Boolean |
| 8 | data | K2Node_CallFunction_12:`InRot` (input[0]) | Rotator | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Rotator |
| 9 | data | K2Node_CallFunction_4:`A` (input[0]) | Rotator | K2Node_VariableGet_1:`TargetRotation` (output[0]) | Rotator |

## IsPivoting (7 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_Select_3:`Option 0` (input[0]) | Boolean | K2Node_Composite_0:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_Select_3:`Option 1` (input[1]) | Boolean | K2Node_Composite_2:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_Select_3:`Index` (input[2]) | Boolean | K2Node_VariableGet_2:`UseExperimentalStateMachine` (output[0]) | Boolean |
| 6 | data | K2Node_Select_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Boolean |

## IsPivoting.K2Node_Composite_0.MM Pivot conditions (5 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | K2Node_Tunnel_1:`ReturnValue` (input[0]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_0:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 4 | data | K2Node_Select_2:`Index` (input[2]) | E_RotationMode Enum | K2Node_VariableGet_0:`RotationMode` (output[0]) | E_RotationMode Enum |
| 5 | data | K2Node_Select_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) |

## IsPivoting.K2Node_Composite_2.SM Pivot Condition (26 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | K2Node_Tunnel_1:`ReturnValue` (input[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) |
| 4 | data | K2Node_PromotableOperator_2:`B` (input[1]) | Float (double-precision) | K2Node_Select_3:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean | K2Node_Select_2:`ReturnValue` (output[0]) | Boolean |
| 7 | data | K2Node_VariableGet_12:`Gait` (output[0]) | E_Gait Enum | K2Node_Select_7:`Index` (input[3]) | E_Gait Enum |
| 8 | data | K2Node_Select_2:`NewEnumerator0` (input[0]) | Boolean | K2Node_Select_7:`ReturnValue` (output[0]) | Boolean |
| 9 | data | K2Node_Select_2:`NewEnumerator1` (input[1]) | Boolean | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Boolean |
| 10 | data | K2Node_Select_2:`Index` (input[2]) | E_Stance Enum | K2Node_VariableGet_11:`Stance` (output[0]) | E_Stance Enum |
| 11 | data | K2Node_VariableGet_9:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`Value` (input[0]) | Float (double-precision) |
| 12 | data | K2Node_VariableGet_6:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_8:`Value` (input[0]) | Float (double-precision) |
| 13 | data | K2Node_VariableGet_6:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_10:`Value` (input[0]) | Float (double-precision) |
| 14 | data | K2Node_VariableGet_6:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_1:`Value` (input[0]) | Float (double-precision) |
| 15 | data | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Boolean | K2Node_Select_7:`NewEnumerator0` (input[0]) | Boolean |
| 16 | data | K2Node_Select_7:`NewEnumerator1` (input[1]) | Boolean | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Boolean |
| 17 | data | K2Node_Select_7:`NewEnumerator2` (input[2]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean |
| 18 | data | K2Node_Select_3:`NewEnumerator0` (input[0]) | Float (double-precision) | K2Node_Select_5:`ReturnValue` (output[0]) | Float (double-precision) |
| 19 | data | K2Node_Select_3:`Index` (input[2]) | E_Stance Enum | K2Node_VariableGet_10:`Stance` (output[0]) | E_Stance Enum |
| 20 | data | K2Node_VariableGet_7:`Gait` (output[0]) | E_Gait Enum | K2Node_Select_5:`Index` (input[3]) | E_Gait Enum |
| 21 | data | K2Node_Select_5:`NewEnumerator0` (input[0]) | Float (double-precision) | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Float (double-precision) |
| 22 | data | K2Node_Select_5:`NewEnumerator1` (input[1]) | Float (double-precision) | K2Node_CallFunction_13:`ReturnValue` (output[0]) | Float (double-precision) |
| 23 | data | K2Node_Select_5:`NewEnumerator2` (input[2]) | Float (double-precision) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Float (double-precision) |
| 24 | data | K2Node_CallFunction_13:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_14:`Speed2D` (output[0]) | Float (double-precision) |
| 25 | data | K2Node_VariableGet_14:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_9:`Value` (input[0]) | Float (double-precision) |
| 26 | data | K2Node_VariableGet_14:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_12:`Value` (input[0]) | Float (double-precision) |

## CalculateRelativeAccelerationAmount (29 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_4:`Acceleration_0` (output[0]) | Vector | K2Node_CallFunction_0:`A` (input[0]) | Vector |
| 3 | data | K2Node_CallFunction_0:`B` (input[1]) | Vector | K2Node_VariableGet_1:`Velocity` (output[0]) | Vector |
| 4 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_1:`A` (input[0]) | Float (double-precision) |
| 5 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 6 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 7 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 8 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 9 | data | K2Node_VariableGet_8:`VelocityAcceleration` (output[0]) | Vector | K2Node_CallFunction_10:`A` (input[0]) | Vector |
| 10 | data | K2Node_CallFunction_10:`Max` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_3:`Value` (output[0]) | Float (single-precision) |
| 11 | data | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_11:`A` (input[0]) | Vector |
| 12 | data | K2Node_CallFunction_11:`B` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_3:`Value` (output[0]) | Float (single-precision) |
| 13 | data | K2Node_CallFunction_11:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_12:`A` (input[0]) | Vector |
| 14 | exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 15 | data | K2Node_FunctionResult_2:`ReturnValue` (input[1]) | Vector | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Vector |
| 16 | data | K2Node_CallFunction_12:`B` (input[1]) | Rotator | K2Node_VariableGet_17:`CharacterTransform_Rotation` (output[1]) | Rotator |
| 17 | data | K2Node_VariableGet_0:`VelocityAcceleration` (output[0]) | Vector | K2Node_CallFunction_4:`A` (input[0]) | Vector |
| 18 | data | K2Node_CallFunction_4:`Max` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_4:`Value` (output[0]) | Float (single-precision) |
| 19 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_5:`A` (input[0]) | Vector |
| 20 | data | K2Node_CallFunction_5:`B` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_4:`Value` (output[0]) | Float (single-precision) |
| 21 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Vector | K2Node_CallFunction_6:`A` (input[0]) | Vector |
| 22 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec |
| 23 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Vector | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Vector |
| 24 | data | K2Node_CallFunction_6:`B` (input[1]) | Rotator | K2Node_VariableGet_16:`CharacterTransform_Rotation` (output[1]) | Rotator |
| 25 | data | K2Node_PropertyAccess_1:`Value` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_2:`A` (input[0]) | Float (double-precision) |
| 26 | data | K2Node_PromotableOperator_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 27 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 28 | data | K2Node_PropertyAccess_0:`Value` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_3:`A` (input[0]) | Float (double-precision) |
| 29 | data | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |

## ShouldTurnInPlace (15 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_1:`CharacterTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_4:`A` (input[0]) | Rotator |
| 4 | data | K2Node_VariableGet_2:`RootTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_4:`B` (input[1]) | Rotator |
| 5 | data | K2Node_CallFunction_4:`ReturnValue_Yaw` (output[2]) | Float (single-precision) | K2Node_CallFunction_6:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_3:`A` (input[0]) | Float (double-precision) |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`ReturnValue` (output[0]) | Boolean |
| 9 | data | K2Node_PromotableOperator_3:`B` (input[1]) | Float (double-precision) | K2Node_VariableGet_24:`TurnInPlaceMaxAngle` (output[0]) | Float (double-precision) |
| 10 | data | K2Node_VariableGet_3:`MovementState` (output[0]) | E_MovementState Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementState Enum |
| 11 | data | K2Node_VariableGet_4:`MovementState_LastFrame` (output[0]) | E_MovementState Enum | K2Node_EnumEquality_1:`A` (input[0]) | E_MovementState Enum |
| 12 | data | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean |
| 13 | data | K2Node_EnumEquality_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean |
| 14 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_4:`B` (input[1]) | Boolean |
| 15 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`A` (input[0]) | Boolean | K2Node_PropertyAccess_0:`Value` (output[0]) | Boolean |

## ShouldSpinTransition (12 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_1:`CharacterTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_4:`A` (input[0]) | Rotator |
| 4 | data | K2Node_VariableGet_2:`RootTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_4:`B` (input[1]) | Rotator |
| 5 | data | K2Node_CallFunction_4:`ReturnValue_Yaw` (output[2]) | Float (single-precision) | K2Node_CallFunction_6:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_3:`A` (input[0]) | Float (double-precision) |
| 7 | data | K2Node_PromotableOperator_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 8 | data | K2Node_VariableGet_7:`CurrentDatabaseTags` (output[0]) | Array of Names | K2Node_CallArrayFunction_2:`TargetArray` (input[0]) | Array of Names |
| 9 | data | K2Node_CallArrayFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_2:`A` (input[0]) | Boolean |
| 10 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean |
| 11 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 12 | data | K2Node_VariableGet_0:`Speed2D` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## JustTraversed (9 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Float (single-precision) |
| 4 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 5 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_3:`A` (input[0]) | Boolean |
| 6 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Float (double-precision) |
| 9 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |

## JustLanded_Light (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_PropertyAccess_3:`Value` (output[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_VariableGet_1:`HeavyLandSpeedThreshold` (output[0]) | Float (double-precision) | K2Node_CallFunction_1:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) |
| 7 | data | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) | K2Node_PropertyAccess_4:`Value` (output[0]) | Float (double-precision) |
| 8 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## Enable_AO (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CallFunction_0:`ReturnValue_X` (output[0]) | Float (double-precision) | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) |
| 4 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 5 | data | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) | K2Node_Select_1:`ReturnValue` (output[0]) | Float (double-precision) |
| 6 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 9 | data | K2Node_VariableGet_0:`RotationMode` (output[0]) | E_RotationMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_RotationMode Enum |
| 10 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 11 | data | K2Node_Select_1:`Index` (input[2]) | E_MovementState Enum | K2Node_VariableGet_1:`MovementState` (output[0]) | E_MovementState Enum |

## Get_AOValue (13 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec |
| 3 | data | K2Node_FunctionResult_3:`ReturnValue_X` (input[1]) | Float (double-precision) | K2Node_CallFunction_14:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_FunctionResult_3:`ReturnValue_Y` (input[2]) | Float (double-precision) | K2Node_CallFunction_14:`ReturnValue_Y` (output[1]) | Float (double-precision) |
| 5 | data | K2Node_PropertyAccess_2:`Value` (output[0]) | Rotator | K2Node_Select_0:`Option 0` (input[0]) | Rotator |
| 6 | data | K2Node_PropertyAccess_1:`Value` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |
| 7 | data | K2Node_Select_0:`Option 1` (input[1]) | Rotator | K2Node_PropertyAccess_0:`Value` (output[0]) | Rotator |
| 8 | data | K2Node_Select_0:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_14:`InRot` (input[0]) | Rotator |
| 9 | data | K2Node_VariableGet_1:`Riding` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 10 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_FunctionResult_4:`execute` (input[0]) | Exec |
| 11 | data | K2Node_CallFunction_9:`InRot` (input[0]) | Rotator | K2Node_CallFunction_18:`ReturnValue` (output[0]) | Rotator |
| 12 | data | K2Node_CallFunction_9:`ReturnValue_X` (output[0]) | Float (double-precision) | K2Node_FunctionResult_4:`ReturnValue_X` (input[1]) | Float (double-precision) |
| 13 | data | K2Node_CallFunction_9:`ReturnValue_Y` (output[1]) | Float (double-precision) | K2Node_FunctionResult_4:`ReturnValue_Y` (input[2]) | Float (double-precision) |

## Update_MotionMatching_PostSelection (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`Node` (output[2]) | Anim Node Reference Structure (by ref) | K2Node_CallFunction_3:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 3 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_5:`then` (output[0]) | Exec |
| 4 | data | K2Node_CallFunction_3:`MotionMatchingNode` (output[0]) | Motion Matching Anim Node Reference Structure | K2Node_CallFunction_1:`MotionMatchingNode` (input[0]) | Motion Matching Anim Node Reference Structure (by ref) |
| 5 | pose | K2Node_CallFunction_1:`Result_SelectedDatabase` (output[7]) | Pose Search Database Object Reference | K2Node_VariableSet_3:`CurrentSelectedDatabase` (input[1]) | Pose Search Database Object Reference |
| 6 | exec | K2Node_VariableSet_3:`then` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 7 | pose | K2Node_VariableSet_3:`Output_Get` (output[1]) | Pose Search Database Object Reference | K2Node_CallFunction_2:`Database` (input[0]) | Pose Search Database Object Reference |
| 8 | data | K2Node_CallFunction_2:`Tags` (output[0]) | Array of Names | K2Node_VariableSet_2:`CurrentDatabaseTags` (input[1]) | Array of Names |
| 9 | data | K2Node_VariableGet_0:`Node` (output[0]) | Anim Node Reference Structure (by ref) | K2Node_CallFunction_0:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 10 | data | K2Node_CallFunction_0:`MotionMatchingNode` (output[0]) | Motion Matching Anim Node Reference Structure | K2Node_CallFunction_5:`MotionMatchingNode` (input[1]) | Motion Matching Anim Node Reference Structure (by ref) |
| 11 | data | K2Node_CallFunction_5:`BlendSettings` (input[2]) | Motion Matching Blueprint Blend Settings Structure (by ref) | K2Node_MakeStruct_0:`MotionMatchingBlueprintBlendSettings` (output[0]) | Motion Matching Blueprint Blend Settings Structure |

## Get_MMBlendTime (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_5:`execute` (input[0]) | Exec | K2Node_SwitchEnum_1:`NewEnumerator4` (output[0]) | Exec |
| 3 | data | K2Node_VariableGet_2:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_SwitchEnum_0:`Selection` (input[1]) | E_MovementMode Enum |
| 4 | exec | K2Node_SwitchEnum_0:`NewEnumerator4` (output[0]) | Exec | K2Node_SwitchEnum_1:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_SwitchEnum_0:`NewEnumerator5` (output[1]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_5:`MovementMode_LastFrame` (output[0]) | E_MovementMode Enum | K2Node_SwitchEnum_1:`Selection` (input[1]) | E_MovementMode Enum |
| 7 | exec | K2Node_SwitchEnum_1:`NewEnumerator5` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 8 | exec | K2Node_FunctionResult_4:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 9 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 10 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec |
| 11 | data | K2Node_VariableGet_0:`Velocity_Z` (output[2]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## Get_MMInterruptMode (22 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | pose | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | EPoseSearchInterruptMode Enum | K2Node_Select_0:`ReturnValue` (output[0]) | EPoseSearchInterruptMode Enum |
| 3 | data | K2Node_Select_0:`Index` (input[2]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 4 | data | K2Node_VariableGet_10:`MovementState` (output[0]) | E_MovementState Enum | K2Node_EnumInequality_0:`A` (input[0]) | E_MovementState Enum |
| 5 | data | K2Node_VariableGet_1:`MovementState_LastFrame` (output[0]) | E_MovementState Enum | K2Node_EnumInequality_0:`B` (input[1]) | E_MovementState Enum |
| 6 | data | K2Node_EnumInequality_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_EnumInequality_1:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | Boolean |
| 9 | data | K2Node_VariableGet_5:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumInequality_1:`A` (input[0]) | E_MovementMode Enum |
| 10 | data | K2Node_VariableGet_4:`MovementMode_LastFrame` (output[0]) | E_MovementMode Enum | K2Node_EnumInequality_1:`B` (input[1]) | E_MovementMode Enum |
| 11 | data | K2Node_VariableGet_6:`Gait` (output[0]) | E_Gait Enum | K2Node_EnumInequality_3:`A` (input[0]) | E_Gait Enum |
| 12 | data | K2Node_VariableGet_7:`Gait_LastFrame` (output[0]) | E_Gait Enum | K2Node_EnumInequality_3:`B` (input[1]) | E_Gait Enum |
| 13 | data | K2Node_EnumInequality_3:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean |
| 14 | data | K2Node_VariableGet_8:`Stance` (output[0]) | E_Stance Enum | K2Node_EnumInequality_4:`A` (input[0]) | E_Stance Enum |
| 15 | data | K2Node_EnumInequality_4:`B` (input[1]) | E_Stance Enum | K2Node_VariableGet_9:`Stance_LastFrame` (output[0]) | E_Stance Enum |
| 16 | data | K2Node_EnumInequality_4:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`C` (input[2]) | Boolean |
| 17 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean |
| 18 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | Boolean |
| 19 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`B` (input[1]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 20 | data | K2Node_VariableGet_3:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementMode Enum |
| 21 | data | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean | K2Node_EnumEquality_2:`ReturnValue` (output[0]) | Boolean |
| 22 | data | K2Node_VariableGet_0:`MovementState` (output[0]) | E_MovementState Enum | K2Node_EnumEquality_2:`A` (input[0]) | E_MovementState Enum |

## Get_LeanAmount (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue_X` (input[1]) | Float (double-precision) | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_1:`ReturnValue_Y` (output[1]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 4 | data | K2Node_PromotableOperator_1:`B` (input[1]) | Float (double-precision) | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_PromotableOperator_1:`C` (input[2]) | Float (single-precision) | K2Node_VariableGet_0:`LeaningFactor` (output[0]) | Float (single-precision) |
| 6 | data | K2Node_CallFunction_5:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_1:`Speed2D` (output[0]) | Float (double-precision) |

## JustLanded_Heavy (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_PropertyAccess_3:`Value` (output[0]) | Boolean |
| 4 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 5 | data | K2Node_VariableGet_0:`HeavyLandSpeedThreshold` (output[0]) | Float (double-precision) | K2Node_CallFunction_1:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) |
| 7 | data | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) | K2Node_PropertyAccess_4:`Value` (output[0]) | Float (double-precision) |
| 8 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## Get_LandVelocity (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_4:`Value` (output[0]) | Float (double-precision) |

## Get_OffsetRootRotationMode (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 3 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 4 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 5 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_VariableGet_0:`Riding` (output[0]) | Boolean |

## Get_OffsetRootTranslationMode (10 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 3 | exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec | K2Node_SwitchEnum_1:`NewEnumerator4` (output[0]) | Exec |
| 4 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |
| 5 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_2:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_SwitchEnum_1:`Selection` (input[1]) | E_MovementMode Enum |
| 7 | exec | K2Node_SwitchEnum_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec |
| 8 | exec | K2Node_SwitchEnum_1:`NewEnumerator5` (output[1]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 9 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Boolean |
| 10 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |

## Get_OffsetRootTranslationHalfLife (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_2:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_SwitchEnum_2:`NewEnumerator4` (output[0]) | Exec |
| 3 | data | K2Node_VariableGet_1:`MovementState` (output[0]) | E_MovementState Enum | K2Node_SwitchEnum_2:`Selection` (input[1]) | E_MovementState Enum |
| 4 | exec | K2Node_SwitchEnum_2:`NewEnumerator0` (output[1]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |

## Get_OffsetRootTranslationRadius (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_VariableGet_0:`OffsetRootTranslationRadius` (output[0]) | Float (double-precision) |

## Get_OrientationWarpingWarpingSpace (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 3 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec |
| 4 | data | K2Node_VariableGet_0:`OffsetRootBoneEnabled` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |

## SetBlendStackAnimFromChooser (67 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 3 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_EvaluateChooser2_1:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 5 | exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 6 | data | K2Node_VariableSet_0:`StateMachineState` (input[1]) | E_ExperimentalStateMachineState Enum | K2Node_VariableGet_0:`StateMachineState` (output[0]) | E_ExperimentalStateMachineState Enum |
| 7 | exec | K2Node_VariableSet_0:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 8 | exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec | K2Node_VariableSet_4:`then` (output[0]) | Exec |
| 9 | exec | K2Node_VariableSet_8:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 10 | exec | K2Node_EvaluateChooser2_1:`execute` (output[0]) | Exec | K2Node_VariableSet_6:`execute` (input[0]) | Exec |
| 11 | data | K2Node_EvaluateChooser2_1:`S_ChooserOutputs` (output[1]) | S Chooser Outputs Structure | K2Node_VariableSet_6:`ChooserOutputs` (input[1]) | S Chooser Outputs Structure |
| 12 | data | K2Node_EvaluateChooser2_1:`Result` (output[2]) | Array of Animation Asset Object References | K2Node_Knot_4:`InputPin` (input[0]) | Array of Animation Asset Object References |
| 13 | exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec | K2Node_VariableSet_6:`then` (output[0]) | Exec |
| 14 | data | K2Node_VariableSet_7:`ValidAnimsFromChooser` (input[1]) | Array of Animation Asset Object References | K2Node_Knot_4:`OutputPin` (output[0]) | Array of Animation Asset Object References |
| 15 | exec | K2Node_VariableSet_7:`then` (output[0]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 16 | data | K2Node_VariableSet_7:`Output_Get` (output[1]) | Array of Animation Asset Object References | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Animation Asset Object References |
| 17 | data | K2Node_VariableSet_4:`Previous_BlendStackInputs` (input[1]) | S Blend Stack Inputs Structure | K2Node_VariableGet_1:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure |
| 18 | exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec | K2Node_IfThenElse_3:`execute` (input[0]) | Exec |
| 19 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 20 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean |
| 21 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_SetFieldsInStruct_4:`execute` (input[0]) | Exec |
| 22 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 23 | data | K2Node_IfThenElse_3:`Condition` (input[1]) | Boolean | K2Node_BreakStruct_0:`UseMM_1_0589FED6454F3E55DCDCAC8A2DC241EE` (output[0]) | Boolean |
| 24 | exec | K2Node_IfThenElse_3:`then` (output[0]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 25 | data | K2Node_CallFunction_4:`AnimInstance` (input[0]) | Anim Instance Object Reference | K2Node_Self_0:`self` (output[0]) | Self Object Reference |
| 26 | data | K2Node_CallFunction_4:`AssetsToSearch` (input[1]) | Array of Object References | K2Node_VariableGet_5:`ValidAnimsFromChooser` (output[0]) | Array of Animation Asset Object References |
| 27 | pose | K2Node_CallFunction_4:`Result` (output[0]) | Pose Search Blueprint Result Structure | K2Node_BreakStruct_2:`PoseSearchBlueprintResult` (input[0]) | Pose Search Blueprint Result Structure (by ref) |
| 28 | data | K2Node_BreakStruct_2:`SelectedAnim` (output[0]) | Object Reference | K2Node_DynamicCast_3:`Object` (input[0]) | Object Reference |
| 29 | data | K2Node_BreakStruct_2:`SelectedTime` (output[1]) | Float (single-precision) | K2Node_Knot_6:`InputPin` (input[0]) | Float (single-precision) |
| 30 | data | K2Node_BreakStruct_2:`SearchCost` (output[8]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 31 | data | K2Node_BreakStruct_2:`SearchCost` (output[8]) | Float (single-precision) | K2Node_VariableSet_5:`Search Cost` (input[1]) | Float (single-precision) |
| 32 | data | K2Node_VariableGet_6:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_SetFieldsInStruct_0:`StructRef` (input[1]) | S Blend Stack Inputs Structure (by ref) |
| 33 | exec | K2Node_SetFieldsInStruct_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 34 | data | K2Node_SetFieldsInStruct_0:`Anim_3_CE8F6C8948855759C43A24A538203DDC` (input[2]) | Animation Asset Object Reference | K2Node_Knot_5:`OutputPin` (output[0]) | Animation Asset Object Reference |
| 35 | data | K2Node_SetFieldsInStruct_0:`Loop_10_8449993743CEC16731CC8FAB59BD2480` (input[3]) | Boolean | K2Node_CallFunction_2:`bIsAssetLooping` (output[0]) | Boolean |
| 36 | data | K2Node_SetFieldsInStruct_0:`StartTime_13_FF14272D469780193CB17C9AB22D7074` (input[4]) | Float (double-precision) | K2Node_Knot_7:`OutputPin` (output[0]) | Float (single-precision) |
| 37 | data | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean | K2Node_VariableGet_8:`ForceBlend` (output[0]) | Boolean |
| 38 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec |
| 39 | data | K2Node_AnimNodeReference_1:`Value` (output[0]) | Anim Node Reference Structure | K2Node_CallFunction_5:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 40 | data | K2Node_CallFunction_5:`BlendStackNode` (output[0]) | Blend Stack Anim Node Reference Structure | K2Node_CallFunction_6:`BlendStackNode` (input[1]) | Blend Stack Anim Node Reference Structure (by ref) |
| 41 | data | K2Node_DynamicCast_3:`AsAnimation Asset` (output[0]) | Animation Asset Object Reference | K2Node_Knot_5:`InputPin` (input[0]) | Animation Asset Object Reference |
| 42 | data | K2Node_DynamicCast_3:`bSuccess` (output[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 43 | data | K2Node_VariableGet_2:`ChooserOutputs` (output[0]) | S Chooser Outputs Structure | K2Node_BreakStruct_0:`S_ChooserOutputs` (input[0]) | S Chooser Outputs Structure (by ref) |
| 44 | data | K2Node_VariableGet_9:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_SetFieldsInStruct_4:`StructRef` (input[1]) | S Blend Stack Inputs Structure (by ref) |
| 45 | data | K2Node_SetFieldsInStruct_4:`Anim_3_CE8F6C8948855759C43A24A538203DDC` (input[2]) | Animation Asset Object Reference | K2Node_GetArrayItem_0:`Output` (output[0]) | Animation Asset Object Reference |
| 46 | data | K2Node_SetFieldsInStruct_4:`Loop_10_8449993743CEC16731CC8FAB59BD2480` (input[3]) | Boolean | K2Node_CallFunction_1:`bIsAssetLooping` (output[0]) | Boolean |
| 47 | data | K2Node_SetFieldsInStruct_4:`StartTime_13_FF14272D469780193CB17C9AB22D7074` (input[4]) | Float (double-precision) | K2Node_BreakStruct_5:`StartTime_6_43E5D7A74934F395460447B8CF09CCD0` (output[0]) | Float (double-precision) |
| 48 | data | K2Node_SetFieldsInStruct_4:`BlendTime_15_691FD40340AB54CA80B6E7A78476F549` (input[5]) | Float (double-precision) | K2Node_BreakStruct_5:`BlendTime_17_03484D0C47973BE17EEED696F1BA5A71` (output[1]) | Float (double-precision) |
| 49 | data | K2Node_SetFieldsInStruct_4:`BlendProfile_30_766A68204211AB10459C6FA24253AF8D` (input[6]) | Blend Profile Object Reference | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Blend Profile Object Reference |
| 50 | data | K2Node_SetFieldsInStruct_4:`Tags_19_18D941324A799DF19CBC80B5DC420349` (input[7]) | Array of Names | K2Node_BreakStruct_5:`Tags_10_A4BB08A3498365A2555AB9BD0C25C6D6` (output[3]) | Array of Names |
| 51 | data | K2Node_BreakStruct_5:`S_ChooserOutputs` (input[0]) | S Chooser Outputs Structure (by ref) | K2Node_VariableGet_14:`ChooserOutputs` (output[0]) | S Chooser Outputs Structure |
| 52 | data | K2Node_BreakStruct_5:`BlendProfile_20_AEB69035499C59E1822DAABD551E8A04` (output[2]) | Name | K2Node_CallFunction_3:`InBlendProfileName` (input[1]) | Name |
| 53 | data | K2Node_CallFunction_2:`Asset` (input[0]) | Object Reference | K2Node_Knot_5:`OutputPin` (output[0]) | Animation Asset Object Reference |
| 54 | data | K2Node_VariableGet_11:`ChooserOutputs` (output[0]) | S Chooser Outputs Structure | K2Node_BreakStruct_4:`S_ChooserOutputs` (input[0]) | S Chooser Outputs Structure (by ref) |
| 55 | data | K2Node_BreakStruct_4:`MMCostLimit_14_EE821DB04859F3C97C61FDABF10BEDA1` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 56 | data | K2Node_BreakStruct_4:`MMCostLimit_14_EE821DB04859F3C97C61FDABF10BEDA1` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_1:`B` (input[1]) | Float (double-precision) |
| 57 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_VariableSet_5:`then` (output[0]) | Exec |
| 58 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 59 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_VariableSet_9:`execute` (input[0]) | Exec |
| 60 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_0:`Index` (input[2]) | Boolean |
| 61 | data | K2Node_Select_0:`Option 1` (input[1]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 62 | data | K2Node_Select_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 63 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_VariableSet_9:`then` (output[0]) | Exec |
| 64 | data | K2Node_Knot_6:`OutputPin` (output[0]) | Float (single-precision) | K2Node_Knot_7:`InputPin` (input[0]) | Float (single-precision) |
| 65 | exec | K2Node_VariableSet_1:`then` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 66 | data | K2Node_VariableGet_3:`ValidAnimsFromChooser` (output[0]) | Array of Animation Asset Object References | K2Node_GetArrayItem_0:`Array` (input[0]) | Array of Animation Asset Object References |
| 67 | data | K2Node_GetArrayItem_0:`Output` (output[0]) | Animation Asset Object Reference | K2Node_CallFunction_1:`Asset` (input[0]) | Object Reference |

## IsAnimationAlmostComplete (8 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 2 | data | K2Node_AnimNodeReference_1:`Value` (output[0]) | Anim Node Reference Structure | K2Node_CallFunction_5:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 3 | data | K2Node_CallFunction_5:`BlendStackNode` (output[0]) | Blend Stack Anim Node Reference Structure | K2Node_CallFunction_0:`BlendStackNode` (input[0]) | Blend Stack Anim Node Reference Structure (by ref) |
| 4 | data | K2Node_CallFunction_5:`BlendStackNode` (output[0]) | Blend Stack Anim Node Reference Structure | K2Node_CallFunction_6:`BlendStackNode` (input[0]) | Blend Stack Anim Node Reference Structure (by ref) |
| 5 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_4:`A` (input[0]) | Boolean |
| 6 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CallFunction_6:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |

## Get_DynamicPlayRate (53 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_DynamicCast_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`BlendStackInput` (output[1]) | Anim Node Reference Structure (by ref) | K2Node_CallFunction_0:`Node` (input[0]) | Anim Node Reference Structure (by ref) |
| 3 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_Knot_4:`OutputPin` (output[0]) | Exec |
| 4 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_CallFunction_22:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_VariableGet_2:`Speed2D` (output[0]) | Float (double-precision) | K2Node_CallFunction_7:`A` (input[0]) | Float (double-precision) |
| 6 | data | K2Node_CallFunction_7:`B` (input[1]) | Float (double-precision) | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Float (double-precision) |
| 7 | data | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_8:`Value` (input[0]) | Float (double-precision) |
| 8 | data | K2Node_CallFunction_8:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_13:`MinDynamicPlayRate` (output[0]) | Float (single-precision) |
| 9 | data | K2Node_CallFunction_8:`Max` (input[2]) | Float (double-precision) | K2Node_VariableGet_14:`MaxDynamicPlayRate` (output[0]) | Float (single-precision) |
| 10 | data | K2Node_CallFunction_8:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_CallFunction_22:`B` (input[1]) | Float (double-precision) |
| 11 | data | K2Node_CallFunction_10:`Value` (input[0]) | Float (double-precision) | K2Node_VariableGet_6:`SpeedCurve` (output[0]) | Float (single-precision) |
| 12 | data | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Animation Asset Object Reference | K2Node_DynamicCast_0:`Object` (input[1]) | Object Reference |
| 13 | data | K2Node_CallFunction_6:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_VariableGet_7:`AnimSequence` (output[0]) | Anim Sequence Object Reference |
| 14 | data | K2Node_CallFunction_6:`Time` (input[2]) | Float (single-precision) | K2Node_VariableGet_8:`AnimTime` (output[0]) | Float (single-precision) |
| 15 | data | K2Node_CallFunction_6:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_0:`SpeedCurve` (input[1]) | Float (single-precision) |
| 16 | data | K2Node_CallFunction_6:`ReturnValue` (output[1]) | Boolean | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean |
| 17 | exec | K2Node_DynamicCast_0:`then` (output[0]) | Exec | K2Node_VariableSet_4:`execute` (input[0]) | Exec |
| 18 | exec | K2Node_DynamicCast_0:`CastFailed` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 19 | data | K2Node_DynamicCast_0:`AsAnim Sequence` (output[2]) | Anim Sequence Object Reference | K2Node_VariableSet_4:`AnimSequence` (input[1]) | Anim Sequence Object Reference |
| 20 | data | K2Node_CallFunction_1:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_VariableGet_0:`BlendStackInput` (output[0]) | Anim Node Reference Structure (by ref) |
| 21 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_5:`AnimTime` (input[1]) | Float (single-precision) |
| 22 | data | K2Node_CallFunction_22:`Alpha` (input[2]) | Float (double-precision) | K2Node_VariableGet_15:`AlphaCurve` (output[0]) | Float (single-precision) |
| 23 | exec | K2Node_VariableSet_4:`then` (output[0]) | Exec | K2Node_VariableSet_5:`execute` (input[0]) | Exec |
| 24 | exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 25 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 26 | exec | K2Node_IfThenElse_1:`else` (output[1]) | Exec | K2Node_FunctionResult_3:`execute` (input[0]) | Exec |
| 27 | exec | K2Node_VariableSet_5:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 28 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_2:`InputPin` (input[0]) | Exec |
| 29 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 30 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_Knot_3:`InputPin` (input[0]) | Exec |
| 31 | exec | K2Node_ExecutionSequence_0:`then_3` (output[3]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 32 | exec | K2Node_ExecutionSequence_0:`then_4` (output[4]) | Exec | K2Node_Knot_4:`InputPin` (input[0]) | Exec |
| 33 | data | K2Node_CallFunction_9:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_VariableGet_9:`AnimSequence` (output[0]) | Anim Sequence Object Reference |
| 34 | data | K2Node_CallFunction_9:`Time` (input[2]) | Float (single-precision) | K2Node_VariableGet_10:`AnimTime` (output[0]) | Float (single-precision) |
| 35 | data | K2Node_CallFunction_9:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_1:`AlphaCurve` (input[1]) | Float (single-precision) |
| 36 | data | K2Node_CallFunction_9:`ReturnValue` (output[1]) | Boolean | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean |
| 37 | exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec | K2Node_Knot_2:`OutputPin` (output[0]) | Exec |
| 38 | exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 39 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_FunctionResult_4:`execute` (input[0]) | Exec |
| 40 | data | K2Node_CallFunction_11:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_VariableGet_11:`AnimSequence` (output[0]) | Anim Sequence Object Reference |
| 41 | data | K2Node_CallFunction_11:`Time` (input[2]) | Float (single-precision) | K2Node_VariableGet_12:`AnimTime` (output[0]) | Float (single-precision) |
| 42 | data | K2Node_CallFunction_11:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_3:`MaxDynamicPlayRate` (input[1]) | Float (single-precision) |
| 43 | data | K2Node_CallFunction_11:`ReturnValue` (output[1]) | Boolean | K2Node_IfThenElse_3:`Condition` (input[1]) | Boolean |
| 44 | exec | K2Node_IfThenElse_3:`execute` (input[0]) | Exec | K2Node_Knot_3:`OutputPin` (output[0]) | Exec |
| 45 | exec | K2Node_IfThenElse_3:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 46 | exec | K2Node_IfThenElse_3:`else` (output[1]) | Exec | K2Node_VariableSet_10:`execute` (input[0]) | Exec |
| 47 | data | K2Node_CallFunction_3:`Animation` (input[0]) | Anim Sequence Base Object Reference | K2Node_VariableGet_1:`AnimSequence` (output[0]) | Anim Sequence Object Reference |
| 48 | data | K2Node_CallFunction_3:`Time` (input[2]) | Float (single-precision) | K2Node_VariableGet_3:`AnimTime` (output[0]) | Float (single-precision) |
| 49 | data | K2Node_CallFunction_3:`OutValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_2:`MinDynamicPlayRate` (input[1]) | Float (single-precision) |
| 50 | data | K2Node_CallFunction_3:`ReturnValue` (output[1]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 51 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec |
| 52 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 53 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_VariableSet_9:`execute` (input[0]) | Exec |

## OnStateEntry_IdleLoop (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_1:`then` (output[0]) | Exec |

## OnStateEntry_TransitionToIdleLoop (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_0:`then` (output[0]) | Exec |

## OnStateEntry_LocomotionLoop (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_0:`then` (output[0]) | Exec |
| 3 | exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec | K2Node_VariableSet_3:`then` (output[0]) | Exec |
| 4 | data | K2Node_VariableGet_1:`TargetRotation` (output[0]) | Rotator | K2Node_VariableSet_3:`TargetRotationOnTransitionStart` (input[1]) | Rotator |

## OnStateEntry_TransitionToLocomotionLoop (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_1:`then` (output[0]) | Exec |
| 3 | exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 4 | data | K2Node_VariableSet_0:`TargetRotationOnTransitionStart` (input[1]) | Rotator | K2Node_VariableGet_0:`TargetRotation` (output[0]) | Rotator |

## OnUpdate_TransitionToLocomotionLoop (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 3 | data | K2Node_VariableSet_0:`TargetRotationOnTransitionStart` (input[1]) | Rotator | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Rotator |
| 4 | data | K2Node_VariableSet_0:`Output_Get` (output[1]) | Rotator | K2Node_CallFunction_0:`Current` (input[0]) | Rotator |
| 5 | data | K2Node_CallFunction_0:`Target` (input[1]) | Rotator | K2Node_VariableGet_1:`TargetRotation` (output[0]) | Rotator |
| 6 | data | K2Node_CallFunction_0:`DeltaTime` (input[2]) | Float (single-precision) | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (single-precision) |

## OnStateEntry_InAirLoop (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_0:`then` (output[0]) | Exec |

## OnStateEntry_TransitionToInAirLoop (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_1:`then` (output[0]) | Exec |

## OnStateEntry_IdleBreak (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_CallFunction_1:`then` (output[0]) | Exec |

## Update_MovementDirection (47 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_21:`execute` (input[0]) | Exec |
| 2 | data | K2Node_VariableGet_20:`Direction` (output[0]) | Float (single-precision) | K2Node_CallFunction_1:`Value` (input[0]) | Float (double-precision) |
| 3 | data | K2Node_CallFunction_1:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_FL_3_747C69604F939E7EFF347D97BBD8A811` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_CallFunction_1:`Max` (input[2]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_FR_5_790F2C4742CB53A5585DBFAF660F9CF0` (output[1]) | Float (double-precision) |
| 5 | data | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean |
| 6 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_6:`else` (output[1]) | Exec |
| 7 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_VariableSet_8:`execute` (input[0]) | Exec |
| 8 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec |
| 9 | data | K2Node_VariableGet_3:`Direction` (output[0]) | Float (single-precision) | K2Node_CallFunction_3:`Value` (input[0]) | Float (double-precision) |
| 10 | data | K2Node_CallFunction_3:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_BL_7_630ADC5A4B6C3AF9DA182E816EDB311B` (output[2]) | Float (double-precision) |
| 11 | data | K2Node_CallFunction_3:`Max` (input[2]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_FL_3_747C69604F939E7EFF347D97BBD8A811` (output[0]) | Float (double-precision) |
| 12 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean |
| 13 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_VariableSet_12:`execute` (input[0]) | Exec |
| 14 | exec | K2Node_IfThenElse_4:`else` (output[1]) | Exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec |
| 15 | data | K2Node_VariableGet_4:`Direction` (output[0]) | Float (single-precision) | K2Node_CallFunction_4:`Value` (input[0]) | Float (double-precision) |
| 16 | data | K2Node_CallFunction_4:`Min` (input[1]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_FR_5_790F2C4742CB53A5585DBFAF660F9CF0` (output[1]) | Float (double-precision) |
| 17 | data | K2Node_CallFunction_4:`Max` (input[2]) | Float (double-precision) | K2Node_VariableGet_15:`MovementDirectionThresholds_BR_9_67DF35F84900050330F770A709E84CF7` (output[3]) | Float (double-precision) |
| 18 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Boolean | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean |
| 19 | exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 20 | exec | K2Node_IfThenElse_5:`else` (output[1]) | Exec | K2Node_Knot_3:`InputPin` (input[0]) | Exec |
| 21 | data | K2Node_CallFunction_15:`Velocity` (input[1]) | Vector (by ref) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Vector |
| 22 | data | K2Node_CallFunction_15:`BaseRotation` (input[2]) | Rotator (by ref) | K2Node_VariableGet_0:`CharacterTransform_Rotation` (output[1]) | Rotator |
| 23 | data | K2Node_CallFunction_15:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_VariableSet_7:`Direction` (input[1]) | Float (single-precision) |
| 24 | exec | K2Node_VariableSet_7:`execute` (input[0]) | Exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec |
| 25 | data | K2Node_VariableSet_12:`MovementDirection` (input[1]) | E_MovementDirection Enum | K2Node_Select_5:`ReturnValue` (output[0]) | E_MovementDirection Enum |
| 26 | data | K2Node_VariableSet_0:`MovementDirection` (input[1]) | E_MovementDirection Enum | K2Node_Select_4:`ReturnValue` (output[0]) | E_MovementDirection Enum |
| 27 | exec | K2Node_VariableSet_26:`execute` (input[0]) | Exec | K2Node_Knot_3:`OutputPin` (output[0]) | Exec |
| 28 | exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec | K2Node_VariableSet_21:`then` (output[0]) | Exec |
| 29 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_EnumEquality_1:`ReturnValue` (output[0]) | Boolean |
| 30 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 31 | data | K2Node_VariableSet_21:`MovementDirectionLastFrame` (input[1]) | E_MovementDirection Enum | K2Node_VariableGet_8:`MovementDirection` (output[0]) | E_MovementDirection Enum |
| 32 | data | K2Node_CallFunction_9:`A` (input[0]) | Vector | K2Node_VariableGet_13:`Trj_FutureVelocity` (output[0]) | Vector |
| 33 | data | K2Node_VariableGet_14:`MovementState` (output[0]) | E_MovementState Enum | K2Node_EnumEquality_1:`A` (input[0]) | E_MovementState Enum |
| 34 | data | K2Node_CallFunction_7:`ReturnValue` (output[0]) | S Movement Direction Thresholds Structure | K2Node_VariableSet_11:`MovementDirectionThresholds` (input[1]) | S Movement Direction Thresholds Structure |
| 35 | exec | K2Node_VariableSet_11:`execute` (input[0]) | Exec | K2Node_Knot_2:`OutputPin` (output[0]) | Exec |
| 36 | data | K2Node_VariableGet_18:`MovementDirectionBias` (output[0]) | E_MovementDirectionBias Enum | K2Node_Select_5:`Index` (input[2]) | E_MovementDirectionBias Enum |
| 37 | data | K2Node_VariableGet_17:`MovementDirectionBias` (output[0]) | E_MovementDirectionBias Enum | K2Node_Select_4:`Index` (input[2]) | E_MovementDirectionBias Enum |
| 38 | exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 39 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_Knot_2:`InputPin` (input[0]) | Exec |
| 40 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_Knot_4:`InputPin` (input[0]) | Exec |
| 41 | exec | K2Node_IfThenElse_6:`execute` (input[0]) | Exec | K2Node_Knot_4:`OutputPin` (output[0]) | Exec |
| 42 | data | K2Node_IfThenElse_6:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 43 | exec | K2Node_IfThenElse_6:`then` (output[0]) | Exec | K2Node_VariableSet_13:`execute` (input[0]) | Exec |
| 44 | data | K2Node_VariableGet_19:`Gait` (output[0]) | E_Gait Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_Gait Enum |
| 45 | data | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 46 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_EnumEquality_2:`ReturnValue` (output[0]) | Boolean |
| 47 | data | K2Node_VariableGet_7:`RotationMode` (output[0]) | E_RotationMode Enum | K2Node_EnumEquality_2:`A` (input[0]) | E_RotationMode Enum |

## Get_MovementDirectionThresholds (18 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_SwitchEnum_0:`NewEnumerator0` (output[0]) | Exec |
| 3 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_SwitchEnum_0:`NewEnumerator1` (output[1]) | Exec |
| 4 | exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 5 | data | K2Node_SwitchEnum_0:`Selection` (input[1]) | E_MovementDirection Enum | K2Node_VariableGet_4:`MovementDirection` (output[0]) | E_MovementDirection Enum |
| 6 | exec | K2Node_SwitchEnum_0:`NewEnumerator3` (output[2]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 7 | exec | K2Node_SwitchEnum_0:`NewEnumerator2` (output[3]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 8 | exec | K2Node_SwitchEnum_0:`NewEnumerator4` (output[4]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 9 | exec | K2Node_SwitchEnum_0:`NewEnumerator5` (output[5]) | Exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec |
| 10 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_IfThenElse_2:`then` (output[0]) | Exec |
| 11 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |
| 12 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_IfThenElse_2:`execute` (input[0]) | Exec |
| 13 | data | K2Node_VariableGet_0:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 14 | data | K2Node_BreakStruct_0:`Loop_10_8449993743CEC16731CC8FAB59BD2480` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 15 | data | K2Node_IfThenElse_2:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 16 | exec | K2Node_IfThenElse_2:`else` (output[1]) | Exec | K2Node_FunctionResult_2:`execute` (input[0]) | Exec |
| 17 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Boolean |
| 18 | data | K2Node_CallFunction_1:`A` (input[0]) | Boolean | K2Node_PropertyAccess_0:`Value` (output[0]) | Boolean |

## Get_FootPlacementPlantSettings (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Foot Placement Plant Settings Structure | K2Node_Select_1:`ReturnValue` (output[0]) | Foot Placement Plant Settings Structure |
| 3 | data | K2Node_VariableGet_3:`CurrentDatabaseTags` (output[0]) | Array of Names | K2Node_CallArrayFunction_1:`TargetArray` (input[0]) | Array of Names |
| 4 | data | K2Node_CallArrayFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_Select_3:`Option 0` (input[0]) | Boolean |
| 5 | data | K2Node_Select_1:`Option 0` (input[0]) | Foot Placement Plant Settings Structure | K2Node_VariableGet_7:`PlantSettings_Default` (output[0]) | Foot Placement Plant Settings Structure |
| 6 | data | K2Node_Select_1:`Option 1` (input[1]) | Foot Placement Plant Settings Structure | K2Node_VariableGet_8:`PlantSettings_Stops` (output[0]) | Foot Placement Plant Settings Structure |
| 7 | data | K2Node_Select_1:`Index` (input[2]) | Boolean | K2Node_Select_3:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_VariableGet_6:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_1:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 9 | data | K2Node_BreakStruct_1:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 10 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_3:`Option 1` (input[1]) | Boolean |
| 11 | data | K2Node_Select_3:`Index` (input[2]) | Boolean | K2Node_VariableGet_2:`UseExperimentalStateMachine` (output[0]) | Boolean |

## Get_FootPlacementInterpolationSettings (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_1:`then` (output[0]) | Exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Foot Placement Interpolation Settings Structure | K2Node_Select_1:`ReturnValue` (output[0]) | Foot Placement Interpolation Settings Structure |
| 3 | data | K2Node_VariableGet_3:`CurrentDatabaseTags` (output[0]) | Array of Names | K2Node_CallArrayFunction_1:`TargetArray` (input[0]) | Array of Names |
| 4 | data | K2Node_CallArrayFunction_1:`ReturnValue` (output[0]) | Boolean | K2Node_Select_3:`Option 0` (input[0]) | Boolean |
| 5 | data | K2Node_Select_1:`Option 0` (input[0]) | Foot Placement Interpolation Settings Structure | K2Node_VariableGet_18:`InterpolationSettings_Default` (output[0]) | Foot Placement Interpolation Settings Structure |
| 6 | data | K2Node_Select_1:`Option 1` (input[1]) | Foot Placement Interpolation Settings Structure | K2Node_VariableGet_19:`InterpolationSettings_Stops` (output[0]) | Foot Placement Interpolation Settings Structure |
| 7 | data | K2Node_Select_1:`Index` (input[2]) | Boolean | K2Node_Select_3:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_VariableGet_6:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_1:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 9 | data | K2Node_BreakStruct_1:`Tags_19_18D941324A799DF19CBC80B5DC420349` (output[0]) | Array of Names | K2Node_CallArrayFunction_0:`TargetArray` (input[0]) | Array of Names |
| 10 | data | K2Node_CallArrayFunction_0:`ReturnValue` (output[0]) | Boolean | K2Node_Select_3:`Option 1` (input[1]) | Boolean |
| 11 | data | K2Node_Select_3:`Index` (input[2]) | Boolean | K2Node_VariableGet_0:`UseExperimentalStateMachine` (output[0]) | Boolean |

## Get_TrajectoryTurnAngle (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_CallFunction_12:`ReturnValue_Yaw` (output[2]) | Float (single-precision) |
| 3 | data | K2Node_CallFunction_5:`InVec` (input[0]) | Vector | K2Node_VariableGet_0:`Trj_FutureVelocity` (output[0]) | Vector |
| 4 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_12:`A` (input[0]) | Rotator |
| 5 | data | K2Node_CallFunction_12:`B` (input[1]) | Rotator | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Rotator |
| 6 | data | K2Node_CallFunction_4:`InVec` (input[0]) | Vector | K2Node_VariableGet_3:`Velocity` (output[0]) | Vector |

## Update_TargetRotation (21 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec |
| 3 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_CallFunction_0:`ReturnValue` (output[0]) | Boolean |
| 4 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_SwitchEnum_0:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_IfThenElse_0:`else` (output[1]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_5:`CharacterTransform_Rotation` (output[1]) | Rotator | K2Node_VariableSet_1:`TargetRotation` (input[1]) | Rotator |
| 7 | data | K2Node_SwitchEnum_0:`Selection` (input[1]) | E_RotationMode Enum | K2Node_VariableGet_3:`RotationMode` (output[0]) | E_RotationMode Enum |
| 8 | exec | K2Node_SwitchEnum_0:`NewEnumerator0` (output[0]) | Exec | K2Node_Knot_1:`InputPin` (input[0]) | Exec |
| 9 | exec | K2Node_SwitchEnum_0:`NewEnumerator1` (output[1]) | Exec | K2Node_Knot_0:`InputPin` (input[0]) | Exec |
| 10 | exec | K2Node_Knot_1:`OutputPin` (output[0]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 11 | exec | K2Node_Knot_0:`OutputPin` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 12 | data | K2Node_VariableGet_6:`CharacterTransform_Rotation` (output[1]) | Rotator | K2Node_VariableSet_2:`TargetRotation` (input[1]) | Rotator |
| 13 | data | K2Node_VariableGet_2:`CharacterTransform_Rotation_Roll` (output[1]) | Float (single-precision) | K2Node_VariableSet_0:`TargetRotation_Roll` (input[1]) | Float (single-precision) |
| 14 | data | K2Node_VariableGet_2:`CharacterTransform_Rotation_Pitch` (output[2]) | Float (single-precision) | K2Node_VariableSet_0:`TargetRotation_Pitch` (input[2]) | Float (single-precision) |
| 15 | data | K2Node_VariableGet_2:`CharacterTransform_Rotation_Yaw` (output[3]) | Float (single-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 16 | data | K2Node_PromotableOperator_0:`B` (input[1]) | Float (double-precision) | K2Node_PropertyAccess_2:`Value` (output[0]) | Float (double-precision) |
| 17 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_VariableSet_0:`TargetRotation_Yaw` (input[3]) | Float (single-precision) |
| 18 | exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec |
| 19 | data | K2Node_VariableSet_3:`TargetRotationDelta` (input[1]) | Float (double-precision) | K2Node_CallFunction_2:`ReturnValue_Yaw` (output[2]) | Float (single-precision) |
| 20 | data | K2Node_VariableGet_1:`RootTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_2:`B` (input[1]) | Rotator |
| 21 | data | K2Node_CallFunction_2:`A` (input[0]) | Rotator | K2Node_VariableGet_0:`TargetRotation` (output[0]) | Rotator |

## Get_StrafeYawRotationOffset (12 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_FunctionResult_1:`execute` (input[0]) | Exec | K2Node_VariableSet_0:`then` (output[0]) | Exec |
| 3 | data | K2Node_FunctionResult_1:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_CallFunction_19:`OutValue` (output[0]) | Float (single-precision) |
| 4 | data | K2Node_CallFunction_19:`CurveName` (input[1]) | Name | K2Node_Select_1:`ReturnValue` (output[0]) | Name |
| 5 | data | K2Node_CallFunction_19:`Time` (input[2]) | Float (single-precision) | K2Node_VariableGet_7:`MappedDirection` (output[0]) | Float (single-precision) |
| 6 | data | K2Node_VariableSet_0:`MappedDirection` (input[1]) | Float (single-precision) | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Float (double-precision) |
| 7 | data | K2Node_CallFunction_15:`Velocity` (input[1]) | Vector (by ref) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Vector |
| 8 | data | K2Node_CallFunction_15:`BaseRotation` (input[2]) | Rotator (by ref) | K2Node_VariableGet_0:`CharacterTransform_Rotation` (output[1]) | Rotator |
| 9 | data | K2Node_CallFunction_15:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_CallFunction_16:`Value` (input[0]) | Float (double-precision) |
| 10 | data | K2Node_CallFunction_9:`A` (input[0]) | Vector | K2Node_VariableGet_13:`Trj_FutureVelocity` (output[0]) | Vector |
| 11 | data | K2Node_CallFunction_16:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 12 | data | K2Node_Select_1:`Index` (input[6]) | E_MovementDirection Enum | K2Node_VariableGet_4:`MovementDirection` (output[0]) | E_MovementDirection Enum |

## Debug_ExperimentalStateMachine (63 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec | K2Node_VariableSet_1:`then` (output[0]) | Exec |
| 3 | data | K2Node_CallFunction_0:`TextLocation` (input[1]) | Vector | K2Node_VariableGet_1:`CharacterTransform_Location` (output[0]) | Vector |
| 4 | data | K2Node_CallFunction_0:`Text` (input[2]) | String | K2Node_CommutativeAssociativeBinaryOperator_4:`ReturnValue` (output[0]) | String |
| 5 | exec | K2Node_CallFunction_0:`then` (output[0]) | Exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec |
| 6 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Skeletal Mesh Component Object Reference | K2Node_CallFunction_10:`self` (input[0]) | Scene Component Object Reference |
| 7 | data | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Vector | K2Node_VariableSet_1:`MeshLocation` (input[1]) | Vector |
| 8 | data | K2Node_VariableGet_5:`StateMachineState` (output[0]) | E_ExperimentalStateMachineState Enum | K2Node_GetEnumeratorNameAsString_4:`Enumerator` (input[0]) | E_ExperimentalStateMachineState Enum |
| 9 | data | K2Node_GetEnumeratorNameAsString_4:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_5:`B` (input[1]) | String |
| 10 | data | K2Node_VariableGet_2:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_GetEnumeratorNameAsString_0:`Enumerator` (input[0]) | E_MovementMode Enum |
| 11 | data | K2Node_VariableGet_3:`Gait` (output[0]) | E_Gait Enum | K2Node_GetEnumeratorNameAsString_1:`Enumerator` (input[0]) | E_Gait Enum |
| 12 | data | K2Node_VariableGet_4:`MovementDirection` (output[0]) | E_MovementDirection Enum | K2Node_GetEnumeratorNameAsString_2:`Enumerator` (input[0]) | E_MovementDirection Enum |
| 13 | data | K2Node_GetEnumeratorNameAsString_0:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_2:`A` (input[0]) | String |
| 14 | data | K2Node_GetEnumeratorNameAsString_1:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_2:`E` (input[4]) | String |
| 15 | data | K2Node_GetEnumeratorNameAsString_2:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_2:`G` (input[6]) | String |
| 16 | data | K2Node_VariableGet_7:`BlendStackInputs` (output[0]) | S Blend Stack Inputs Structure | K2Node_BreakStruct_0:`S_BlendStackInputs` (input[0]) | S Blend Stack Inputs Structure (by ref) |
| 17 | data | K2Node_BreakStruct_0:`Anim_3_CE8F6C8948855759C43A24A538203DDC` (output[0]) | Animation Asset Object Reference | K2Node_CallFunction_29:`Object` (input[0]) | Object Reference |
| 18 | data | K2Node_CallFunction_29:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_6:`B` (input[1]) | String |
| 19 | exec | K2Node_CallFunction_25:`execute` (input[0]) | Exec | K2Node_CallFunction_8:`then` (output[0]) | Exec |
| 20 | data | K2Node_CallFunction_25:`Center` (input[1]) | Vector | K2Node_VariableGet_10:`MeshLocation` (output[0]) | Vector |
| 21 | data | K2Node_CallFunction_25:`InRotation` (input[3]) | Rotator | K2Node_VariableGet_14:`CharacterTransform_Rotation` (output[1]) | Rotator |
| 22 | data | K2Node_CallFunction_25:`YawAngles` (input[4]) | Array of Float (double-precision)s | K2Node_MakeArray_0:`Array` (output[0]) | Array of Float (double-precision)s |
| 23 | exec | K2Node_CallFunction_25:`then` (output[0]) | Exec | K2Node_CallFunction_9:`execute` (input[0]) | Exec |
| 24 | data | K2Node_MakeArray_0:`[0]` (input[0]) | Float (double-precision) | K2Node_VariableGet_9:`MovementDirectionThresholds_FL_3_747C69604F939E7EFF347D97BBD8A811` (output[0]) | Float (double-precision) |
| 25 | data | K2Node_MakeArray_0:`[1]` (input[1]) | Float (double-precision) | K2Node_VariableGet_9:`MovementDirectionThresholds_FR_5_790F2C4742CB53A5585DBFAF660F9CF0` (output[1]) | Float (double-precision) |
| 26 | data | K2Node_MakeArray_0:`[2]` (input[2]) | Float (double-precision) | K2Node_VariableGet_9:`MovementDirectionThresholds_BL_7_630ADC5A4B6C3AF9DA182E816EDB311B` (output[2]) | Float (double-precision) |
| 27 | data | K2Node_MakeArray_0:`[3]` (input[3]) | Float (double-precision) | K2Node_VariableGet_9:`MovementDirectionThresholds_BR_9_67DF35F84900050330F770A709E84CF7` (output[3]) | Float (double-precision) |
| 28 | data | K2Node_CallFunction_8:`Center` (input[7]) | Vector | K2Node_VariableGet_0:`MeshLocation` (output[0]) | Vector |
| 29 | data | K2Node_CallFunction_8:`Direction` (input[8]) | Vector | K2Node_CallFunction_54:`ReturnValue` (output[0]) | Vector |
| 30 | data | K2Node_VariableGet_8:`CharacterTransform_Rotation` (output[1]) | Rotator | K2Node_CallFunction_54:`InRot` (input[0]) | Rotator |
| 31 | data | K2Node_CallFunction_9:`Center` (input[7]) | Vector | K2Node_VariableGet_17:`MeshLocation` (output[0]) | Vector |
| 32 | data | K2Node_CallFunction_9:`Direction` (input[8]) | Vector | K2Node_VariableGet_16:`Velocity` (output[0]) | Vector |
| 33 | data | K2Node_CallFunction_9:`Length` (input[11]) | Float (double-precision) | K2Node_CallFunction_11:`ReturnValue` (output[0]) | Float (double-precision) |
| 34 | exec | K2Node_CallFunction_9:`then` (output[0]) | Exec | K2Node_CallFunction_22:`execute` (input[0]) | Exec |
| 35 | data | K2Node_CallFunction_11:`Value` (input[0]) | Float (double-precision) | K2Node_CallFunction_12:`ReturnValue` (output[0]) | Float (double-precision) |
| 36 | data | K2Node_CallFunction_11:`InRangeB` (input[2]) | Float (double-precision) | K2Node_CallFunction_13:`ReturnValue` (output[0]) | Float (single-precision) |
| 37 | data | K2Node_VariableGet_18:`Velocity` (output[0]) | Vector | K2Node_CallFunction_12:`A` (input[0]) | Vector |
| 38 | data | K2Node_VariableGet_19:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_13:`self` (input[0]) | Movement Component Object Reference |
| 39 | data | K2Node_CallFunction_22:`Center` (input[7]) | Vector | K2Node_VariableGet_29:`MeshLocation` (output[0]) | Vector |
| 40 | data | K2Node_CallFunction_22:`Direction` (input[8]) | Vector | K2Node_VariableGet_20:`Trj_FutureVelocity` (output[0]) | Vector |
| 41 | data | K2Node_CallFunction_22:`Length` (input[11]) | Float (double-precision) | K2Node_CallFunction_26:`ReturnValue` (output[0]) | Float (double-precision) |
| 42 | exec | K2Node_CallFunction_22:`then` (output[0]) | Exec | K2Node_CallFunction_23:`execute` (input[0]) | Exec |
| 43 | data | K2Node_CallFunction_26:`Value` (input[0]) | Float (double-precision) | K2Node_CallFunction_27:`ReturnValue` (output[0]) | Float (double-precision) |
| 44 | data | K2Node_CallFunction_26:`InRangeB` (input[2]) | Float (double-precision) | K2Node_CallFunction_28:`ReturnValue` (output[0]) | Float (single-precision) |
| 45 | data | K2Node_CallFunction_27:`A` (input[0]) | Vector | K2Node_VariableGet_15:`Trj_FutureVelocity` (output[0]) | Vector |
| 46 | data | K2Node_VariableGet_12:`CharacterMovement` (output[0]) | ACFCharacter Movement Component Object Reference | K2Node_CallFunction_28:`self` (input[0]) | Movement Component Object Reference |
| 47 | data | K2Node_CallFunction_23:`Center` (input[7]) | Vector | K2Node_VariableGet_31:`MeshLocation` (output[0]) | Vector |
| 48 | data | K2Node_CallFunction_23:`Direction` (input[8]) | Vector | K2Node_CallFunction_24:`ReturnValue` (output[0]) | Vector |
| 49 | exec | K2Node_CallFunction_23:`then` (output[0]) | Exec | K2Node_CallFunction_18:`execute` (input[0]) | Exec |
| 50 | data | K2Node_VariableGet_32:`TargetRotation` (output[0]) | Rotator | K2Node_CallFunction_24:`InRot` (input[0]) | Rotator |
| 51 | data | K2Node_CallFunction_15:`Node` (input[0]) | Anim Node Reference Structure (by ref) | K2Node_AnimNodeReference_1:`Value` (output[0]) | Anim Node Reference Structure |
| 52 | data | K2Node_CallFunction_15:`ReturnValue_Rotation` (output[1]) | Rotator | K2Node_CallFunction_19:`A` (input[0]) | Rotator |
| 53 | data | K2Node_CallFunction_19:`ReturnValue` (output[0]) | Rotator | K2Node_CallFunction_20:`InRot` (input[0]) | Rotator |
| 54 | data | K2Node_CallFunction_18:`Center` (input[7]) | Vector | K2Node_VariableGet_13:`MeshLocation` (output[0]) | Vector |
| 55 | data | K2Node_CallFunction_18:`Direction` (input[8]) | Vector | K2Node_CallFunction_20:`ReturnValue` (output[0]) | Vector |
| 56 | data | K2Node_VariableGet_11:`Search Cost` (output[0]) | Float (single-precision) | K2Node_CallFunction_51:`InDouble` (input[0]) | Float (double-precision) |
| 57 | data | K2Node_CallFunction_51:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | String |
| 58 | data | K2Node_VariableGet_6:`Stance` (output[0]) | E_Stance Enum | K2Node_GetEnumeratorNameAsString_3:`Enumerator` (input[0]) | E_Stance Enum |
| 59 | data | K2Node_GetEnumeratorNameAsString_3:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_2:`C` (input[2]) | String |
| 60 | data | K2Node_CommutativeAssociativeBinaryOperator_2:`ReturnValue` (output[0]) | String | K2Node_CommutativeAssociativeBinaryOperator_4:`A` (input[0]) | String |
| 61 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`C` (input[2]) | String | K2Node_CommutativeAssociativeBinaryOperator_5:`ReturnValue` (output[0]) | String |
| 62 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`E` (input[4]) | String | K2Node_CommutativeAssociativeBinaryOperator_6:`ReturnValue` (output[0]) | String |
| 63 | data | K2Node_CommutativeAssociativeBinaryOperator_4:`G` (input[6]) | String | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | String |

## Get_MMNotifyRecencyTimeOut (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_Select_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_Select_0:`NewEnumerator0` (input[0]) | Float (double-precision) | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_Select_0:`NewEnumerator1` (input[1]) | Float (double-precision) | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Float (double-precision) |
| 5 | data | K2Node_Select_0:`NewEnumerator2` (input[2]) | Float (double-precision) | K2Node_CallFunction_1:`ReturnValue` (output[0]) | Float (double-precision) |
| 6 | data | K2Node_Select_0:`Index` (input[3]) | E_Gait Enum | K2Node_VariableGet_0:`Gait` (output[0]) | E_Gait Enum |

## PlayLand (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_2:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementMode Enum |
| 4 | data | K2Node_VariableGet_1:`MovementMode_LastFrame` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_1:`A` (input[0]) | E_MovementMode Enum |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_EnumEquality_1:`ReturnValue` (output[0]) | Boolean |

## Update_CVarDrivenVariables (26 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_ExecutionSequence_0:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_0` (output[0]) | Exec |
| 3 | exec | K2Node_CallFunction_6:`then` (output[0]) | Exec | K2Node_VariableSet_17:`execute` (input[0]) | Exec |
| 4 | data | K2Node_CallFunction_6:`ReturnValue` (output[1]) | Boolean | K2Node_VariableSet_17:`OffsetRootBoneEnabled` (input[1]) | Boolean |
| 5 | exec | K2Node_CallFunction_10:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_1` (output[1]) | Exec |
| 6 | exec | K2Node_CallFunction_10:`then` (output[0]) | Exec | K2Node_VariableSet_13:`execute` (input[0]) | Exec |
| 7 | data | K2Node_CallFunction_10:`ReturnValue` (output[1]) | Integer | K2Node_VariableSet_13:`MMDatabaseLOD` (input[1]) | Integer |
| 8 | exec | K2Node_VariableSet_14:`execute` (input[0]) | Exec | K2Node_CallFunction_20:`then` (output[0]) | Exec |
| 9 | data | K2Node_VariableSet_14:`UseExperimentalStateMachine` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`ReturnValue` (output[0]) | Boolean |
| 10 | exec | K2Node_CallFunction_20:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_5` (output[5]) | Exec |
| 11 | data | K2Node_CallFunction_20:`ReturnValue` (output[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 12 | exec | K2Node_VariableSet_3:`execute` (input[0]) | Exec | K2Node_CallFunction_1:`then` (output[0]) | Exec |
| 13 | data | K2Node_VariableSet_3:`DebugExperimentalStateMachine` (input[1]) | Boolean | K2Node_CallFunction_1:`ReturnValue` (output[1]) | Boolean |
| 14 | exec | K2Node_CallFunction_1:`execute` (input[0]) | Exec | K2Node_ExecutionSequence_0:`then_4` (output[4]) | Exec |
| 15 | exec | K2Node_ExecutionSequence_0:`then_2` (output[2]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 16 | exec | K2Node_ExecutionSequence_0:`then_3` (output[3]) | Exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec |
| 17 | exec | K2Node_CallFunction_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 18 | data | K2Node_CallFunction_0:`ReturnValue` (output[1]) | Float (single-precision) | K2Node_VariableSet_0:`OffsetRootTranslationRadius` (input[1]) | Float (double-precision) |
| 19 | exec | K2Node_CallFunction_2:`then` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 20 | data | K2Node_CallFunction_2:`ReturnValue` (output[1]) | Boolean | K2Node_VariableSet_1:`UseThreadSafeUpdateAnimation` (input[1]) | Boolean |
| 21 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Skeletal Mesh Component Object Reference | K2Node_CallFunction_5:`self` (input[0]) | Actor Component Object Reference |
| 22 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Skeletal Mesh Component Object Reference | K2Node_CallFunction_4:`self` (input[0]) | Actor Component Object Reference |
| 23 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 24 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_1:`A` (input[0]) | Boolean |
| 25 | data | K2Node_CommutativeAssociativeBinaryOperator_1:`B` (input[1]) | Boolean | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Boolean |
| 26 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Boolean | K2Node_CallFunction_7:`A` (input[0]) | Boolean |

## BlueprintThreadSafeUpdateAnimation (11 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec |
| 4 | data | K2Node_VariableGet_0:`IsSandboxCharacterValid` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 5 | exec | K2Node_CallFunction_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 6 | data | K2Node_VariableGet_3:`UseThreadSafeUpdateAnimation` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean |
| 7 | data | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_0:`A` (input[0]) | Float (double-precision) |
| 8 | data | K2Node_PromotableOperator_0:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`A` (input[0]) | Boolean |
| 9 | data | K2Node_VariableSet_0:`EnableIK` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`ReturnValue` (output[0]) | Boolean |
| 10 | data | K2Node_CallFunction_10:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |
| 11 | data | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_3:`B` (input[1]) | Boolean |

## Update_Logic (6 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_CallFunction_19:`execute` (input[0]) | Exec |
| 2 | exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec | K2Node_CallFunction_19:`then` (output[0]) | Exec |
| 3 | exec | K2Node_CallFunction_8:`then` (output[0]) | Exec | K2Node_CallFunction_2:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_CallFunction_7:`execute` (input[0]) | Exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec |
| 5 | exec | K2Node_CallFunction_7:`then` (output[0]) | Exec | K2Node_CallFunction_12:`execute` (input[0]) | Exec |
| 6 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_VariableGet_6:`UseExperimentalStateMachine` (output[0]) | Boolean |

## PlayMovingLand (9 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_1:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 3 | data | K2Node_VariableGet_2:`MovementMode` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_0:`A` (input[0]) | E_MovementMode Enum |
| 4 | data | K2Node_VariableGet_1:`MovementMode_LastFrame` (output[0]) | E_MovementMode Enum | K2Node_EnumEquality_1:`A` (input[0]) | E_MovementMode Enum |
| 5 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean | K2Node_EnumEquality_0:`ReturnValue` (output[0]) | Boolean |
| 6 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_EnumEquality_1:`ReturnValue` (output[0]) | Boolean |
| 7 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_PromotableOperator_1:`ReturnValue` (output[0]) | Boolean |
| 8 | data | K2Node_CallFunction_2:`A` (input[0]) | Float (double-precision) | K2Node_CallFunction_9:`ReturnValue` (output[0]) | Float (double-precision) |
| 9 | data | K2Node_CallFunction_2:`ReturnValue` (output[0]) | Float (double-precision) | K2Node_PromotableOperator_1:`A` (input[0]) | Float (double-precision) |

## Get_AO_Yaw (4 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Float (double-precision) | K2Node_Select_0:`ReturnValue` (output[0]) | Float (double-precision) |
| 3 | data | K2Node_Select_0:`NewEnumerator1` (input[1]) | Float (double-precision) | K2Node_CallFunction_1:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_Select_0:`Index` (input[2]) | E_RotationMode Enum | K2Node_VariableGet_1:`RotationMode` (output[0]) | E_RotationMode Enum |

## GetGait (3 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`Gait` (input[1]) | E_Gait Enum | K2Node_VariableGet_1:`Gait` (output[0]) | E_Gait Enum |
| 3 | data | K2Node_VariableGet_0:`MotionComp` (output[0]) | ACFMotion Matching Component BP Object Reference | K2Node_VariableGet_1:`self` (input[0]) | ACFMotion Matching Component BP Object Reference |

## FromRotatorToAimOffset (9 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`InRot` (output[1]) | Rotator | K2Node_CallFunction_2:`A` (input[0]) | Rotator |
| 3 | data | K2Node_FunctionResult_0:`ReturnValue_X` (input[1]) | Float (double-precision) | K2Node_CallFunction_7:`ReturnValue_X` (output[0]) | Float (double-precision) |
| 4 | data | K2Node_FunctionResult_0:`ReturnValue_Y` (input[2]) | Float (double-precision) | K2Node_CallFunction_7:`ReturnValue_Y` (output[1]) | Float (double-precision) |
| 5 | data | K2Node_VariableGet_0:`RootTransform` (output[0]) | Transform | K2Node_CallFunction_0:`InTransform` (input[0]) | Transform (by ref) |
| 6 | data | K2Node_CallFunction_0:`Rotation` (output[1]) | Rotator | K2Node_CallFunction_2:`B` (input[1]) | Rotator |
| 7 | data | K2Node_CallFunction_2:`ReturnValue_Pitch` (output[1]) | Float (single-precision) | K2Node_CallFunction_7:`A_Y` (input[1]) | Float (double-precision) |
| 8 | data | K2Node_CallFunction_2:`ReturnValue_Yaw` (output[2]) | Float (single-precision) | K2Node_CallFunction_7:`A_X` (input[0]) | Float (double-precision) |
| 9 | data | K2Node_CallFunction_4:`ReturnValue` (output[0]) | Float (single-precision) | K2Node_CallFunction_7:`Alpha` (input[4]) | Float (single-precision) |

## GetMountControlRot (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`ReturnValue` (input[1]) | Rotator | K2Node_PropertyAccess_0:`Value` (output[0]) | Rotator |

## EventGraph (33 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_Event_0:`then` (output[1]) | Exec | K2Node_MacroInstance_2:`exec` (input[0]) | Exec |
| 2 | exec | K2Node_Event_1:`then` (output[1]) | Exec | K2Node_CallParentFunction_0:`execute` (input[0]) | Exec |
| 3 | exec | K2Node_CallFunction_0:`execute` (input[0]) | Exec | K2Node_CallParentFunction_0:`then` (output[0]) | Exec |
| 4 | exec | K2Node_CallFunction_0:`then` (output[0]) | Exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec |
| 5 | exec | K2Node_CallFunction_13:`execute` (input[0]) | Exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec |
| 6 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`ReturnValue` (output[0]) | Boolean |
| 7 | data | K2Node_VariableGet_8:`UseExperimentalStateMachine` (output[0]) | Boolean | K2Node_CommutativeAssociativeBinaryOperator_0:`A` (input[0]) | Boolean |
| 8 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`B` (input[1]) | Boolean | K2Node_VariableGet_9:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 9 | data | K2Node_CommutativeAssociativeBinaryOperator_0:`C` (input[2]) | Boolean | K2Node_VariableGet_5:`IsSandboxCharacterValid` (output[0]) | Boolean |
| 10 | data | K2Node_VariableGet_3:`UseThreadSafeUpdateAnimation` (output[0]) | Boolean | K2Node_IfThenElse_3:`Condition` (input[1]) | Boolean |
| 11 | exec | K2Node_IfThenElse_3:`else` (output[1]) | Exec | K2Node_CallFunction_15:`execute` (input[0]) | Exec |
| 12 | data | K2Node_VariableGet_4:`MotionComp` (output[0]) | ACFMotion Matching Component BP Object Reference | K2Node_MacroInstance_2:`InputObject` (input[1]) | Object Reference |
| 13 | exec | K2Node_MacroInstance_2:`Is Not Valid` (output[1]) | Exec | K2Node_CallFunction_10:`execute` (input[0]) | Exec |
| 14 | data | K2Node_CustomEvent_0:`OutputDelegate` (output[0]) | Delegate | K2Node_AddDelegate_0:`Delegate` (input[2]) | Delegate (by ref) |
| 15 | exec | K2Node_CustomEvent_0:`then` (output[1]) | Exec | K2Node_VariableSet_2:`execute` (input[0]) | Exec |
| 16 | data | K2Node_CustomEvent_0:`bIsRiding` (output[2]) | Boolean | K2Node_VariableSet_2:`Riding` (input[1]) | Boolean |
| 17 | exec | K2Node_IfThenElse_0:`execute` (input[0]) | Exec | K2Node_CallFunction_4:`then` (output[0]) | Exec |
| 18 | data | K2Node_IfThenElse_0:`Condition` (input[1]) | Boolean | K2Node_VariableSet_2:`Output_Get` (output[1]) | Boolean |
| 19 | exec | K2Node_IfThenElse_0:`then` (output[0]) | Exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec |
| 20 | data | K2Node_VariableGet_1:`RidingComp` (output[0]) | ACFRider Component Object Reference | K2Node_CallFunction_3:`self` (input[0]) | ACFRider Component Object Reference |
| 21 | data | K2Node_CallFunction_3:`ReturnValue` (output[0]) | Gameplay Tag Structure | K2Node_CallFunction_6:`overlayTag` (input[2]) | Gameplay Tag Structure (by ref) |
| 22 | exec | K2Node_VariableSet_2:`then` (output[0]) | Exec | K2Node_CallFunction_4:`execute` (input[0]) | Exec |
| 23 | data | K2Node_VariableSet_2:`Output_Get` (output[1]) | Boolean | K2Node_CallFunction_7:`A` (input[0]) | Boolean |
| 24 | data | K2Node_CallFunction_4:`val` (input[2]) | Boolean | K2Node_CallFunction_7:`ReturnValue` (output[0]) | Boolean |
| 25 | data | K2Node_VariableGet_0:`CharacterOwner` (output[0]) | Character Object Reference | K2Node_CallFunction_5:`self` (input[0]) | Actor Object Reference |
| 26 | data | K2Node_VariableGet_0:`CharacterOwner` (output[0]) | Character Object Reference | K2Node_MacroInstance_0:`InputObject` (input[1]) | Object Reference |
| 27 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | ACFRider Component Object Reference | K2Node_MacroInstance_1:`InputObject` (input[1]) | Object Reference |
| 28 | data | K2Node_CallFunction_5:`ReturnValue` (output[0]) | ACFRider Component Object Reference | K2Node_VariableSet_1:`RidingComp` (input[1]) | ACFRider Component Object Reference |
| 29 | exec | K2Node_MacroInstance_1:`exec` (input[0]) | Exec | K2Node_MacroInstance_0:`Is Valid` (output[0]) | Exec |
| 30 | exec | K2Node_MacroInstance_1:`Is Valid` (output[0]) | Exec | K2Node_VariableSet_1:`execute` (input[0]) | Exec |
| 31 | exec | K2Node_AddDelegate_0:`execute` (input[0]) | Exec | K2Node_VariableSet_1:`then` (output[0]) | Exec |
| 32 | data | K2Node_AddDelegate_0:`self` (input[1]) | ACFRider Component Object Reference | K2Node_VariableSet_1:`Output_Get` (output[1]) | ACFRider Component Object Reference |
| 33 | exec | K2Node_MacroInstance_0:`exec` (input[0]) | Exec | K2Node_CallFunction_8:`then` (output[0]) | Exec |

## EventGraph.K2Node_Composite_0.SM Transition Debug Events (36 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_Event_0:`then` (output[1]) | Exec | K2Node_IfThenElse_3:`execute` (input[0]) | Exec |
| 2 | data | K2Node_IfThenElse_3:`Condition` (input[1]) | Boolean | K2Node_VariableGet_3:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 3 | exec | K2Node_IfThenElse_3:`then` (output[0]) | Exec | K2Node_CallFunction_5:`execute` (input[0]) | Exec |
| 4 | exec | K2Node_IfThenElse_6:`execute` (input[0]) | Exec | K2Node_Event_1:`then` (output[1]) | Exec |
| 5 | data | K2Node_IfThenElse_6:`Condition` (input[1]) | Boolean | K2Node_VariableGet_7:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 6 | exec | K2Node_IfThenElse_6:`then` (output[0]) | Exec | K2Node_CallFunction_8:`execute` (input[0]) | Exec |
| 7 | exec | K2Node_IfThenElse_5:`execute` (input[0]) | Exec | K2Node_Event_5:`then` (output[1]) | Exec |
| 8 | data | K2Node_IfThenElse_5:`Condition` (input[1]) | Boolean | K2Node_VariableGet_6:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 9 | exec | K2Node_IfThenElse_5:`then` (output[0]) | Exec | K2Node_CallFunction_7:`execute` (input[0]) | Exec |
| 10 | exec | K2Node_Event_3:`then` (output[1]) | Exec | K2Node_IfThenElse_1:`execute` (input[0]) | Exec |
| 11 | data | K2Node_IfThenElse_1:`Condition` (input[1]) | Boolean | K2Node_VariableGet_0:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 12 | exec | K2Node_IfThenElse_1:`then` (output[0]) | Exec | K2Node_CallFunction_3:`execute` (input[0]) | Exec |
| 13 | exec | K2Node_Event_7:`then` (output[1]) | Exec | K2Node_IfThenElse_7:`execute` (input[0]) | Exec |
| 14 | data | K2Node_IfThenElse_7:`Condition` (input[1]) | Boolean | K2Node_VariableGet_8:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 15 | exec | K2Node_IfThenElse_7:`then` (output[0]) | Exec | K2Node_CallFunction_9:`execute` (input[0]) | Exec |
| 16 | exec | K2Node_IfThenElse_8:`execute` (input[0]) | Exec | K2Node_Event_9:`then` (output[1]) | Exec |
| 17 | data | K2Node_IfThenElse_8:`Condition` (input[1]) | Boolean | K2Node_VariableGet_9:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 18 | exec | K2Node_IfThenElse_8:`then` (output[0]) | Exec | K2Node_CallFunction_10:`execute` (input[0]) | Exec |
| 19 | exec | K2Node_IfThenElse_9:`execute` (input[0]) | Exec | K2Node_Event_10:`then` (output[1]) | Exec |
| 20 | data | K2Node_IfThenElse_9:`Condition` (input[1]) | Boolean | K2Node_VariableGet_10:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 21 | exec | K2Node_IfThenElse_9:`then` (output[0]) | Exec | K2Node_CallFunction_11:`execute` (input[0]) | Exec |
| 22 | exec | K2Node_IfThenElse_10:`execute` (input[0]) | Exec | K2Node_Event_16:`then` (output[1]) | Exec |
| 23 | data | K2Node_IfThenElse_10:`Condition` (input[1]) | Boolean | K2Node_VariableGet_11:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 24 | exec | K2Node_IfThenElse_10:`then` (output[0]) | Exec | K2Node_CallFunction_12:`execute` (input[0]) | Exec |
| 25 | exec | K2Node_IfThenElse_11:`execute` (input[0]) | Exec | K2Node_Event_12:`then` (output[1]) | Exec |
| 26 | data | K2Node_IfThenElse_11:`Condition` (input[1]) | Boolean | K2Node_VariableGet_12:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 27 | exec | K2Node_IfThenElse_11:`then` (output[0]) | Exec | K2Node_CallFunction_13:`execute` (input[0]) | Exec |
| 28 | exec | K2Node_Event_13:`then` (output[1]) | Exec | K2Node_IfThenElse_12:`execute` (input[0]) | Exec |
| 29 | data | K2Node_IfThenElse_12:`Condition` (input[1]) | Boolean | K2Node_VariableGet_13:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 30 | exec | K2Node_IfThenElse_12:`then` (output[0]) | Exec | K2Node_CallFunction_14:`execute` (input[0]) | Exec |
| 31 | exec | K2Node_Event_14:`then` (output[1]) | Exec | K2Node_IfThenElse_13:`execute` (input[0]) | Exec |
| 32 | data | K2Node_IfThenElse_13:`Condition` (input[1]) | Boolean | K2Node_VariableGet_14:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 33 | exec | K2Node_IfThenElse_13:`then` (output[0]) | Exec | K2Node_CallFunction_15:`execute` (input[0]) | Exec |
| 34 | exec | K2Node_Event_15:`then` (output[1]) | Exec | K2Node_IfThenElse_4:`execute` (input[0]) | Exec |
| 35 | data | K2Node_IfThenElse_4:`Condition` (input[1]) | Boolean | K2Node_VariableGet_4:`DebugExperimentalStateMachine` (output[0]) | Boolean |
| 36 | exec | K2Node_IfThenElse_4:`then` (output[0]) | Exec | K2Node_CallFunction_6:`execute` (input[0]) | Exec |

## GetInteractionTransform (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_FunctionResult_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionResult_0:`InteractionTransform` (input[1]) | Transform | K2Node_VariableGet_0:`InteractionTransform` (output[0]) | Transform |

## SetInteractionTransform (2 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
| 1 | exec | K2Node_FunctionEntry_0:`then` (output[0]) | Exec | K2Node_VariableSet_0:`execute` (input[0]) | Exec |
| 2 | data | K2Node_FunctionEntry_0:`InteractionTransform` (output[1]) | Transform | K2Node_VariableSet_0:`InteractionTransform` (input[1]) | Transform |

## HandsIK (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## FeetIK (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetSwimming (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## LeaningAdditive (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetJumpStartLoopState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetFallLoopState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetFallLandState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetJumpApexState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetJumpStartState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetPivotState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetStopState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetLoopState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetStartState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetIdleState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## MovesetAdditives (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## RidingState (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## OverlayAimOffset (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|

## OverlayUpperBody (0 links)

| # | Kind | From (node:pin) | Type | → To (node:pin) | Type |
|---|---|---|---|---|---|
