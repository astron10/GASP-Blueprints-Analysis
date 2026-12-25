(animgraph `AnimGraph`
  (bind MotionMatching_0 (`MotionMatching` :`NotifyRecencyTimeOut` (`PropertyAccess|Get_MMNotifyRecencyTimeOut`) :`BlendTime` (`PropertyAccess|Get_MMBlendTime`) :`BlendProfile` /Game/Characters/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.SK_UEFN_Mannequin:FastFeet+Root_Weight :`BlendOption` HermiteCubic :`PlayRate` (struct :`Min` 0.85 :`Max` 1.15) :`bShouldFilterNotifies` true :`MaxBlendInTimeToOverrideAnimation` 0.03 :`PlayerDepthBlendInTimeMultiplier` 1.1))
  (bind StateMachine_2 (`StateMachine` :`Machine` `State Controller` :`bAllowConduitEntryStates` true))
  (bind Inertialization_1 (`Inertialization` :`Source` StateMachine_2))
  (bind BlendStack_3 (`BlendStack` :`AnimationAsset` (`PropertyAccess|BlendStackInputs.Anim_3_CE8F6C8948855759C43A24A538203DDC`) :`AnimationTime` (`PropertyAccess|BlendStackInputs.StartTime_13_FF14272D469780193CB17C9AB22D7074`) :`bLoop` (`PropertyAccess|BlendStackInputs.Loop_10_8449993743CEC16731CC8FAB59BD2480`) :`BlendTime` (`PropertyAccess|BlendStackInputs.BlendTime_15_691FD40340AB54CA80B6E7A78476F549`) :`BlendProfile` (`PropertyAccess|BlendStackInputs.BlendProfile_30_766A68204211AB10459C6FA24253AF8D`) :`BlendOption` QuadraticInOut :`MirrorDataTable` /Game/Characters/UEFN_Mannequin/Rigs/MDT_UEFN_Mannequin.MDT_UEFN_Mannequin :`bShouldFilterNotifies` true :`NotifyRecencyTimeOut` 0.0))
  (bind TwoWayBlend_2 (`TwoWayBlend` :`A` Inertialization_1 :`B` BlendStack_3 :`bAlwaysUpdateChildren` true :`Alpha` 1.0 :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind BlendListByInt_0 (`BlendListByInt` :`BlendPose_0` MotionMatching_0 :`BlendPose_1` TwoWayBlend_2 :`ActiveChildIndex` (`PropertyAccess|LocomotionSetup`) :`BlendTime` [0.0 0.0] :`BlendType` Linear))
  (bind BlendSpacePlayer_0 (`BlendSpacePlayer` :`X` (`PropertyAccess|Get_LeanAmount.X`) :`BlendSpace` /Game/Characters/UEFN_Mannequin/Animations/Poses/BS1D_Additive_Lean_Run.BS1D_Additive_Lean_Run))
  (bind ApplyMeshSpaceAdditive_2 (`ApplyMeshSpaceAdditive` :`Base` BlendListByInt_0 :`Additive` BlendSpacePlayer_0 :`bAlphaBoolEnabled` (`PropertyAccess|IsMoving`) :`AlphaInputType` Bool :`AlphaBoolBlend` (struct :`BlendInTime` 0.2 :`BlendOutTime` 0.2)))
  (bind BlendSpacePlayer_1 (`BlendSpacePlayer` :`X` (`PropertyAccess|Get_AOValue.X`) :`Y` (`PropertyAccess|Get_AOValue.Y`) :`BlendSpace` /Game/Characters/UEFN_Mannequin/Animations/AimOffset/BS_Neutral_AO_Stand.BS_Neutral_AO_Stand))
  (bind IdentityPose_1 (`IdentityPose`))
  (bind BlendListByBool_0 (`BlendListByBool` :`BlendPose_0` BlendSpacePlayer_1 :`BlendPose_1` IdentityPose_1 :`bActiveValue` (`PropertyAccess|Enable_AO`) :`TransitionType` Inertialization :`BlendType` Custom :`ChildUpateMode` ResetChildOnActivate :`CustomBlendCurve` /Game/Characters/UEFN_Mannequin/Animations/AimOffset/AO_Blend_Curve.AO_Blend_Curve :`BlendProfile` /Game/Characters/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.SK_UEFN_Mannequin:FastHead_Weight))
  (bind DeadBlending_0 (`DeadBlending` :`Source` BlendListByBool_0 :`DefaultBlendMode` Cubic))
  (bind ApplyMeshSpaceAdditive_0 (`ApplyMeshSpaceAdditive` :`Base` ApplyMeshSpaceAdditive_2 :`Additive` DeadBlending_0 :`AlphaBoolBlend` (struct :`BlendOption` Linear))) ; Aim Offset
  (bind Slot_0 (`Slot` :`Source` ApplyMeshSpaceAdditive_0))
  (bind OffsetRootBone_0 (`OffsetRootBone` :`Source` Slot_0 :`TranslationMode` (`PropertyAccess|Get_OffsetRootTranslationMode@Batched_GameThreadPostEventGraph`) :`RotationMode` (`PropertyAccess|Get_OffsetRootRotationMode@Batched_GameThreadPostEventGraph`) :`TranslationHalflife` (`PropertyAccess|Get_OffsetRootTranslationHalfLife@Batched_GameThreadPostEventGraph`) :`MaxTranslationError` (`PropertyAccess|Get_OffsetRootTranslationRadius`) :`bClampToTranslationVelocity` (`PropertyAccess|IsMoving@Batched_GameThreadPostEventGraph`) :`RotationHalfLife` 0.1))
  (bind RemapCurves_0 (`RemapCurves` :`SourcePose` OffsetRootBone_0 :`ExpressionList` (struct :`AssignmentExpressions` "contact_l=(1-contact_l)*100
contact_r=(1-contact_r)*100")))
  (bind LocalToComponentSpace_0 (`LocalToComponentSpace` :`LocalPose` RemapCurves_0))
  (bind FootPlacement_0 (`FootPlacement` :`ComponentPose` LocalToComponentSpace_0 :`PlantSettings` (`PropertyAccess|Get_FootPlacementPlantSettings`) :`InterpolationSettings` (`PropertyAccess|Get_FootPlacementInterpolationSettings`) :`IKFootRootBone` (struct :`BoneName` ik_foot_root) :`PelvisBone` (struct :`BoneName` pelvis) :`PelvisSettings` (struct :`MaxOffset` 250.0 :`LinearStiffness` 100.0) :`LegDefinitions` [(struct :`FKFootBone` (struct :`BoneName` foot_r) :`IKFootBone` (struct :`BoneName` ik_foot_r) :`BallBone` (struct :`BoneName` ball_r) :`SpeedCurveName` contact_r) (struct :`FKFootBone` (struct :`BoneName` foot_l) :`IKFootBone` (struct :`BoneName` ik_foot_l) :`BallBone` (struct :`BoneName` ball_l) :`SpeedCurveName` contact_l)] :`TraceSettings` (struct :`MaxGroundPenetration` 20.0) :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind LegIK_1 (`LegIK` :`ComponentPose` FootPlacement_0 :`SoftPercentLength` 0.99 :`LegsDefinition` [(struct :`IKFootBone` (struct :`BoneName` ik_foot_l) :`FKFootBone` (struct :`BoneName` foot_l) :`HingeRotationAxis` Z :`bEnableRotationLimit` true) (struct :`IKFootBone` (struct :`BoneName` ik_foot_r) :`FKFootBone` (struct :`BoneName` foot_r) :`HingeRotationAxis` Z :`bEnableRotationLimit` true)] :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind ComponentToLocalSpace_2 (`ComponentToLocalSpace` :`ComponentPose` LegIK_1))
  (bind PoseSearchHistoryCollector_0 (`PoseSearchHistoryCollector` :`Source` ComponentToLocalSpace_2 :`TransformTrajectory` (`PropertyAccess|Trajectory`) :`SamplingInterval` 0.0 :`CollectedBones` [(struct :`BoneName` foot_r) (struct :`BoneName` foot_l) (struct :`BoneName` thigh_r) (struct :`BoneName` thigh_l) (struct :`BoneName` spine_05) (struct :`BoneName` pelvis)] :`CollectedCurves` [Phase] :`RootBoneRecoveryTime` 0.3)) ; Pose History Node\nThis is the second major node for Motion Mathing. This node contains the trajectory we query the data against (in this instance we're pumping in a trajectory from the Generate Trajectory Function).  It also contains the settings on how often we sample the query, and a list of bones we want to sample from.
  (bind Root_0 (`Root` :`Result` PoseSearchHistoryCollector_0))
  (comment "Motion Matching Node:

This node is the primary AnimGraph node that drives pose selection in a Motion Matching system.

The Motion Matching node requires two key components:

1. A Pose Search Database, which contains the animation data the node will use to make selections. Additionally, Pose Search Database assets use a Pose Search Schema asset which defines what pose and trajectory data is used to make the selection.

2. A Pose History node, which contains the pose and Character Trajectory data that will be used to query and match animation data against.

In this example setup, the Pose Search Database asset is set in the Update Motion Matching Function, which can be viewed in the node’s Details panel in the On Update property.

In addition to the required inputs, the node has some additional notable features.

On the Motion Matching node you can use the Blend Time float input to dynamically change the blend time. This can be helpful when different kinds of animations need to blend at different speeds. In this example setup, the Blend Time input is set using the Get_MMBlendTime function.

The Motion Matching node also has two AnimNode Functions that are applied to the node:

1. On Update which calls the Update_MotionMatching function.

2. On Motion Matching State Update which calls the Update_MotionMatching_PostSelection function.

The Update_MotionMatching function is evaluating a Chooser asset and outputs an array of Motion Matching Databases. This allows us to separate our locomotion data into multiple databases and allows the Chooser to filter the pool of animation data the Motion Matching node can search in any given frame, to only relevant animations. This implementation can increase both your control over the final selection and reduce your project’s performance cost.

The Update_MotionMatching_PostSelection function allows us to perform additional logic based on the result of the Motion Matching selection. In this case, we cache the database the selected animation is in so that we can grab any tags it has, which can be used for future selection logic. The tags are grabbed in the event graph (due to a thread safety issue). See \"CurrentDatabaseTags\".

You can also double-click the Motion Matching Node to open up it's Blend Stack Graph, which is an internal graph applied to each animation where we're handling Orientation Warping and Steering." MotionMatching_0 :`Width` 1024 :`Height` 1712 :`CommentColor` (struct :`R` 0.3 :`G` 1.0 :`B` 0.3 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Offset Root Bone (Experimental!):

The Offset Root Bone node dynamically applies an offset to the character’s root bone in order to keep the mesh more planted when capsule movement and animation data do not match.

For Translation, the root is allowed to deviate from the capsule within a fixed radius during locomotion, which is most noticeable during starts and pivots. When stopping, the offset will Release, or blend out, so that the character stays at the capsule center when idle.

See the Get_OffsetRootTranslationMode function for more information.

For Rotation, the root bone is allowed to rotate independently from the capsule, so that rotation is entirely controlled with root motion, which gets steered within the motion matching node to always align toward the target. This makes it easier to perform more complex rotational animations like turn in places, turn starts, and turn pivots.

See the Get_OffsetRootRotationMode function for more information.

Known Issues that will be fixed in future releases:

-Translation offset has no collision checks, so it can clip into geometry.

-When a montage plays, we release the offset, however the release in conjunction with motion warping in the montage might cause undesired movements.

-How the offset is interpolated out is hardcoded at the moment.
" OffsetRootBone_0 :`Width` 480 :`Height` 1824 :`CommentColor` (struct :`R` 1.0 :`G` 0.83077 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Pose History Node:

This node is the second Motion Matching related AnimGraph node that is critical for Motion Matching to function.

This node contains a reference to the trajectory (or optionally generates the trajectory itself) which is needed in order to match animation data against it, as well as a cache of previous pose data, which is also used by the Motion Matching query.

This node contains settings on how often poses are collected, how many previous poses can be stored, and a list of bones we want to sample from." PoseSearchHistoryCollector_0 :`Width` 416 :`Height` 848 :`CommentColor` (struct :`R` 0.3 :`G` 1.0 :`B` 0.3 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Simple Additive Lean:

This Apply Mesh Space Additive node, applies a left and right lean to the mesh based on the lateral acceleration of the character, using the 1D Blendspace node as the pose input. The lateral acceleration is calculated using the Get_LeanAmount function. This pose is then applied additively to all locomotion animations. 

Upon the addition of arc animation coverage, this additive pose application would need to be adjusted so that it doesn't apply too much lean to the character during arcs." ApplyMeshSpaceAdditive_2 BlendSpacePlayer_0 :`Width` 640 :`Height` 752 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Simple Aim Offset:

This Apply Mesh Space Additive node makes the character look toward the camera’s facing direction when the camera and character are aligned within a set threshold. This threshold is defined in the Enable_AO function. The character’s additive aiming poses are contained within a BlendSpace, which uses the Get_AOValue function to determine the axis based on the delta between the character’s rotation and the camera rotation.

This example set up also uses a Dead Blending node, which is an advanced type of inertialization blend node that supports blend curves, and is used so that the Aim Offset can be reset when blending in without popping. This setup ensures the blend is always smooth, otherwise blending into the offset while is simultaneously blending out would cause blend issues." ApplyMeshSpaceAdditive_0 BlendListByBool_0 BlendSpacePlayer_1 DeadBlending_0 IdentityPose_1 :`Width` 1376 :`Height` 768 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Ground alignment and foot locking (Experimental!):

1. The foot placement node will lock the feet in place when the speed and height of the foot is low in the source animation.

2. This node will also align the feet to the ground, by doing a physics trace for each foot. The pelvis of the character will then be moved up/down so that the foot can reach the ground." FootPlacement_0 LocalToComponentSpace_0 RemapCurves_0 :`Width` 800 :`Height` 640 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Simple Leg IK Process:

The Leg IK node pins the feet to the IK foot bone locations, which often get warped via pose warping nodes.

The Local To Component and Component to Local nodes simply switch the space the pose is in in order to apply the Leg IK logic.
" LegIK_1 :`Width` 512 :`Height` 640 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Default Slot Node:

This Slot Node is where the traversal Animation Montages are injected into the graph." Slot_0 :`Width` 336 :`Height` 352 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "State Machine + Choosers + Motion Matching + Blendstack (Experimental!):

This is a highly experimental setup that aims to combine the controllability of State Machines, the scalability of Choosers, the power of Motion Matching, and the blending behavior of Blend Stack, all in an effort to build a flexible locomotion system that is artist friendly and easy to control.

The state machine below is used as a purely logical state machine, and outputs no pose. Its job is to write to the Blend Stack using \"On State Entry\" anim node functions. The Two Way Blend node allows only the Blend Stack pose to pass through, but is set to \"always update children\", enabling the State Machine to run its logic before the Blend Stack.

The main purpose of this setup is to inform future tool development and experiment with workflow questions such as \"what could we do if state machines used a blend stack internally, and could easily handle state re-entry?\" Although the current workflow is far from ideal, we felt it'd be great to show this off anyway." BlendStack_3 Inertialization_1 StateMachine_2 TwoWayBlend_2 :`Width` 1024 :`Height` 992 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false))

(statemachine `State Controller`
  (entry `Transition to Idle`)
  (state `Idle Break` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `Idle Loop` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `In Air Loop` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `Locomotion Loop` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `Transition to Idle` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `Transition to In Air` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (state `Transition to Locomotion` :`bAlwaysResetOnEntry` true
    (bind StateResult_0 (`StateResult`)))
  (conduit `Conduit` (rule true))
  (alias `-> Grounded` (of `In Air Loop` `Transition to In Air`))
  (alias `-> In Air` (of `Idle Break` `Idle Loop` `Locomotion Loop` `Transition to Idle` `Transition to Locomotion`))
  (alias `Idle -> Locomotion` (of `Idle Break` `Idle Loop` `Transition to Idle`))
  (alias `Locomotion -> Idle` (of `Locomotion Loop` `Transition to Locomotion`))
  (alias `Re-Enter` (of `Locomotion Loop` `Transition to Locomotion`))
  (alias `Re-Enter ` (of `Idle Break` `Idle Loop` `Transition to Idle`))
  (transition `-> Grounded` `Conduit` (rule (`|EnumEquality` (`self.MovementMode`) "NewEnumerator4")))
  (transition `-> In Air` `Transition to In Air` (rule (`|EnumEquality` (`self.MovementMode`) "NewEnumerator5")))
  (transition `Conduit` `Transition to Idle` (rule (not (`self.IsMoving`))))
  (transition `Conduit` `Transition to Locomotion` (rule (`self.IsMoving`)))
  (transition `Idle -> Locomotion` `Transition to Locomotion` (rule (`self.IsMoving`)))
  (transition `Idle Break` `Idle Loop` :`SharedRules` "General - Animation Almost Complete" (rule (and (`self.IsAnimationAlmostComplete`) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "This acts simliar to the \"Automatic Rule\" condition in typical state machines, which triggers the transition automatically whenever the animation is almost over. Since this state machine is purely logical and contains no animations, we need to do this manually by looking at the current animation in the blendstack." :`Width` 928 :`Height` 368 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Idle Break` `Idle Loop` :`SharedRules` "General - No Valid Anim" (rule (or (`self.NoValidAnim`) (`.Loop_10_8449993743CEC16731CC8FAB59BD2480` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))))) (comment "If no animations were found when entering into the transition state, this transition takes us straight to the looping state.

In addition, if a looping animation was chosen when searching for transition animations, then that should force us into the looping state. This allows us to do things like perform a motion match between a transition and a looping animation. If the looping animation wins, we enter into the looping state." :`Width` 880 :`Height` 416 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Idle Loop` `Idle Break` (rule (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 3.0)))
  (transition `Locomotion -> Idle` `Transition to Idle` (rule (not (`self.IsMoving`))))
  (transition `Re-Enter` `Transition to Locomotion` :`bAllowInertializationForSelfTransitions` true :`SharedRules` "Loco - State Changed" (rule (and (or (`|EnumInequality` (`self.MovementDirection`) (`self.MovementDirectionLastFrame`)) (`|EnumInequality` (`self.Stance`) (`self.Stance_LastFrame`)) (`|EnumInequality` (`self.Gait`) (`self.Gait_LastFrame`))) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "If any of these states have changed, we know we need to reselect a locomotion animation. Therefore, transition to (or re-start) the \"Transition to Locomotion Loop\" state.

Checking to see if the current state time is greater than 0 prevents this transition from firing multiple times per frame." :`Width` 1152 :`Height` 624 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Re-Enter` `Transition to Locomotion` :`bAllowInertializationForSelfTransitions` true :`SharedRules` "Loco - Pivot" (rule (bind ((`BlendCurve_33_AB7092AF401C249A0E2A368257ABD445` _blend_curve) (`Tags_19_18D941324A799DF19CBC80B5DC420349` _tags)) (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))) (and (`self.IsPivoting`) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) (select `bool` (or (`KismetArrayLibrary.Array_Contains` _tags "Pivot") (`KismetArrayLibrary.Array_Contains` _tags "Start")) :`true` 0.5)))) (comment "If \"Is Pivoting\" is true, and we are not playing the beginning of a pivot or start animation, then transition into the \"Transition to Locomotion Loop\" state. Since \"Is Pivoting\" is also used in the chooser, a pivoting animation will likely be chosen.

If other conditions in the chooser prevent a pivot from being chosen, or no pivot animation is found, then the transition state will be skipped. HOWEVER, as long as the \"Is Pivoting\" condition is true and no pivot animation is playing, this transition will trigger once per frame, allowing a pivot to be selected if conditions change on subsequent frames." :`Width` 1840 :`Height` 656))
  (transition `Re-Enter` `Transition to Locomotion` :`bAllowInertializationForSelfTransitions` true (rule (`self.NotifyTransition_Re-Transition`)) (comment "This condition is set using the \"BP_NotifyState_EarlyTransition\" notify state. This notify state allows us to transition out of animations early depending on the conditions in the notify." :`Width` 512 :`Height` 288 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Re-Enter` `Transition to Locomotion` :`PriorityOrder` 2 :`bAllowInertializationForSelfTransitions` true (rule (bind _returnvalue (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`)) (bind ((`BlendCurve_33_AB7092AF401C249A0E2A368257ABD445` _blend_curve) (`Tags_19_18D941324A799DF19CBC80B5DC420349` _tags)) (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))) (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` (`self.TargetRotation`) (`self.TargetRotationOnTransitionStart`)))) (and (> (`KismetMathLibrary.Abs` _returnvalue_yaw) 90.0) (and (< _returnvalue 0.5) (> _returnvalue 0.0)) (or (`KismetArrayLibrary.Array_Contains` _tags "Pivot") (`KismetArrayLibrary.Array_Contains` _tags "Start")))) (comment "This transition handles the concept of \"breaking\" a rotational animation.

Sometimes, right after a start or a pivot is triggered, the Target Rotation changes rapidly on the following frames. For instance, say you perform a 90 degree pivot, but then quickly rotate the input further to perform a 180 (happens frequently on gamepad), or begin a forward start but then quickly rotate to the left or right. In these cases, we want to perform a reselction since the current anim is likely no longer a good choice.

In order to do this, we cache the value of the Target Rotation whenever a transition begins into a second rotator \"Target Rotation on Transition Start\" (set within the \"OnstateEntry\" anim node function). Then, on following frames we interpolate that rotator toward the Target Rotation in the \"OnUpdate\" anim node function. Becuase this value is interpolated, if the target rotation changes slowly, the delta between the two will stay small. But it is changes quickly enough, the delta will be large. Therefore, If the delta is greater than 60 degrees and we are still in the beginning of a start or pivot (we can know this by checking the current tags and the current state time), then we should trigger a reselection by restarting this state.

The \"sensitivity\" of the break can be tuned by modifying the interp speed as well as the angle threshold." :`Width` 1568 :`Height` 960 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Re-Enter ` `Transition to Idle` :`bAllowInertializationForSelfTransitions` true :`SharedRules` "Idle - TurnInPlace" (rule (bind ((`BlendCurve_33_AB7092AF401C249A0E2A368257ABD445` _blend_curve) (`Tags_19_18D941324A799DF19CBC80B5DC420349` _tags)) (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))) (and (`self.ShouldTurnInPlace`) (select `bool` (`KismetArrayLibrary.Array_Contains` _tags "TurnInPlace") :`false` true :`true` (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.75)))) (comment "This transition is very simliar to the pivot transition in the locomotion states. If \"Should Turn in Place\" is true, and we are not playing the beginning of a TurnInPlace animation, then transition into the \"Transition to Idle Loop\" state. Since \"ShouldTurnInPlace\" is also used in the chooser, a turn in place animation will be chosen.

If we play more than .75 seconds of a turn, and \"Should Turn in Place\" is still true, then we should re-trigger a turn in place animation. At the moment, all of our turn in place animations have a similar turning duration, which lets us use a fixed time." :`Width` 1520 :`Height` 560 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Re-Enter ` `Transition to Idle` :`bAllowInertializationForSelfTransitions` true :`SharedRules` "Idle - State Changed" (rule (and (`|EnumInequality` (`self.Stance`) (`self.Stance_LastFrame`)) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "If any of these states have changed, we know we need to reselect an idle animation. Therefore, transition to (or re-start) the \"Transition to Idle Loop\" state.

Checking to see if the current state time is greater than 0 prevents this transition from firing multiple times per frame." :`Width` 1024 :`Height` 496 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to Idle` `Idle Loop` :`CrossfadeDuration` 0.0 :`SharedRules` "General - No Valid Anim" (rule (or (`self.NoValidAnim`) (`.Loop_10_8449993743CEC16731CC8FAB59BD2480` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))))) (comment "If no animations were found when entering into the transition state, this transition takes us straight to the looping state.

In addition, if a looping animation was chosen when searching for transition animations, then that should force us into the looping state. This allows us to do things like perform a motion match between a transition and a looping animation. If the looping animation wins, we enter into the looping state." :`Width` 880 :`Height` 416 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to Idle` `Idle Loop` :`CrossfadeDuration` 0.0 :`SharedRules` "General - Animation Almost Complete" (rule (and (`self.IsAnimationAlmostComplete`) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "This acts simliar to the \"Automatic Rule\" condition in typical state machines, which triggers the transition automatically whenever the animation is almost over. Since this state machine is purely logical and contains no animations, we need to do this manually by looking at the current animation in the blendstack." :`Width` 928 :`Height` 368 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to In Air` `In Air Loop` :`CrossfadeDuration` 0.0 :`SharedRules` "General - Animation Almost Complete" (rule (and (`self.IsAnimationAlmostComplete`) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "This acts simliar to the \"Automatic Rule\" condition in typical state machines, which triggers the transition automatically whenever the animation is almost over. Since this state machine is purely logical and contains no animations, we need to do this manually by looking at the current animation in the blendstack." :`Width` 928 :`Height` 368 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to In Air` `In Air Loop` :`CrossfadeDuration` 0.0 :`SharedRules` "General - No Valid Anim" (rule (or (`self.NoValidAnim`) (`.Loop_10_8449993743CEC16731CC8FAB59BD2480` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))))) (comment "If no animations were found when entering into the transition state, this transition takes us straight to the looping state.

In addition, if a looping animation was chosen when searching for transition animations, then that should force us into the looping state. This allows us to do things like perform a motion match between a transition and a looping animation. If the looping animation wins, we enter into the looping state." :`Width` 880 :`Height` 416 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to Locomotion` `Locomotion Loop` (rule (`self.NotifyTransition_ToLoop`)) (comment "This condition is set using the \"BP_NotifyState_EarlyTransition\" notify state. This notify state allows us to transition out of animations early depending on the conditions in the notify." :`Width` 512 :`Height` 288 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to Locomotion` `Locomotion Loop` :`PriorityOrder` 2 :`CrossfadeDuration` 0.0 :`SharedRules` "General - Animation Almost Complete" (rule (and (`self.IsAnimationAlmostComplete`) (> (`AnimGetter|GetInstanceCurrentStateElapsedTime@State Controller`) 0.0))) (comment "This acts simliar to the \"Automatic Rule\" condition in typical state machines, which triggers the transition automatically whenever the animation is almost over. Since this state machine is purely logical and contains no animations, we need to do this manually by looking at the current animation in the blendstack." :`Width` 928 :`Height` 368 :`bCommentBubbleVisible_InDetailsPanel` false))
  (transition `Transition to Locomotion` `Locomotion Loop` :`PriorityOrder` 2 :`CrossfadeDuration` 0.0 :`SharedRules` "General - No Valid Anim" (rule (or (`self.NoValidAnim`) (`.Loop_10_8449993743CEC16731CC8FAB59BD2480` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))))) (comment "If no animations were found when entering into the transition state, this transition takes us straight to the looping state.

In addition, if a looping animation was chosen when searching for transition animations, then that should force us into the looping state. This allows us to do things like perform a motion match between a transition and a looping animation. If the looping animation wins, we enter into the looping state." :`Width` 880 :`Height` 416 :`bCommentBubbleVisible_InDetailsPanel` false))
  (comment "On Ground States" Conduit `Idle -> Locomotion` `Idle Loop` `Locomotion -> Idle` `Locomotion Loop` Re-Enter `Re-Enter ` `Transition to Idle` `Transition to Locomotion` :`Width` 1120 :`Height` 864 :`CommentColor` (struct :`R` 1.0 :`G` 1.0 :`B` 1.0 :`A` 0.2) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "In Air States" `-> In Air` `In Air Loop` `Transition to In Air` :`Width` 896 :`Height` 240 :`CommentColor` (struct :`R` 1.0 :`G` 1.0 :`B` 1.0 :`A` 0.2) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Locomotion States" `Locomotion Loop` Re-Enter `Transition to Locomotion` :`Width` 736 :`Height` 320 :`CommentColor` (struct :`R` 1.0 :`G` 1.0 :`B` 1.0 :`A` 0.2) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Idle States" `Idle Loop` `Re-Enter ` `Transition to Idle` :`Width` 768 :`Height` 320 :`CommentColor` (struct :`R` 1.0 :`G` 1.0 :`B` 1.0 :`A` 0.2) :`bCommentBubbleVisible_InDetailsPanel` false))

(blendstack `AnimGraph/BlendStack_3`
  (bind _value (`AnimNodeReference|State Machine Blend Stack Input`))
  (bind _value_2 (`AnimNodeReference|State Machine Blend Stack Input`))
  (bind _value_3 (`AnimNodeReference|State Machine Blend Stack Input`))
  (bind _value_4 (`AnimNodeReference|State Machine Blend Stack Input`))
  (bind BlendStackInput_0 (`BlendStackInput` :`PlayRate` (`self.Get_DynamicPlayRate` (`AnimNodeReference|State Machine Blend Stack Input`)) :`bOverridePlayRate` true))
  (bind LocalToComponentSpace_0 (`LocalToComponentSpace` :`LocalPose` BlendStackInput_0))
  (bind Steering_1 (`Steering` :`ComponentPose` LocalToComponentSpace_0 :`bAlphaBoolEnabled` (`self.EnableSteering` _value_2) :`TargetOrientation` (`self.Get_DesiredFacing`) :`CurrentAnimAsset` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value_2) :`CurrentAnimAssetTime` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value_2) :`AnimatedTargetTime` 3.0 :`DisableSteeringBelowSpeed` 10.0 :`AlphaInputType` Bool :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind Steering_2 (`Steering` :`ComponentPose` Steering_1 :`Alpha` (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (cast `AnimSequence` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value_4) :!pure true) "Enable_TurnInPlaceSteering" (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value_4)) :`TargetOrientation` (`self.Get_DesiredFacing`) :`CurrentAnimAsset` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value) :`CurrentAnimAssetTime` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value) :`ProceduralTargetTime` 100000.0 :`AnimatedTargetTime` 0.5 :`DisableSteeringBelowSpeed` -1.0 :`AlphaBoolBlend` (struct :`BlendInTime` 0.1 :`BlendOutTime` 0.1 :`BlendOption` Linear)))
  (bind OrientationWarping_1 (`OrientationWarping` :`ComponentPose` Steering_2 :`Alpha` (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (cast `AnimSequence` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value_3) :!pure true) "Enable_Warping" (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value_3)) :`LocomotionDirection` (`self.LastNonZeroVelocity`) :`Mode` Graph :`TargetTime` 0.0 :`LocomotionAngleDeltaThreshold` 160.0 :`SpineBones` [(struct :`BoneName` spine_01) (struct :`BoneName` spine_02) (struct :`BoneName` spine_03) (struct :`BoneName` spine_04) (struct :`BoneName` spine_05) (struct :`BoneName` neck_01) (struct :`BoneName` neck_02) (struct :`BoneName` head)] :`IKFootRootBone` (struct :`BoneName` ik_foot_root) :`IKFootBones` [(struct :`BoneName` ik_foot_l) (struct :`BoneName` ik_foot_r)] :`RotationInterpSpeed` 8.0 :`WarpingSpace` RootBoneTransform :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind ResetRoot_0 (`ResetRoot` :`ComponentPose` OrientationWarping_1 :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind ComponentToLocalSpace_0 (`ComponentToLocalSpace` :`ComponentPose` ResetRoot_0))
  (bind BlendStackResult_0 (`BlendStackResult` :`Result` ComponentToLocalSpace_0))
  (comment "Apply Orientation Warping (Strafe Warping is a better descriptor) to the motion matching output, which causes the feet to move in different directions based on the locomotion direction. This can allow a forward walk to \"strafe\" at different angles, which reduces foot sliding.

Currently there is an issue with orientation warping when the animation is not moving in a straight line, which is why we use an anim curve to only enable orientation warping during sections of the animations where the motion is straight, This should be fixed in future releases." OrientationWarping_1 ResetRoot_0 :`Width` 1792 :`Height` 544 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Steering (Experimental!): This node applies additional rotation to the animation's root motion in order to steer it toward a target. The root motion is consumed by the Offset Root Bone node, which is handles the actual rotation of the root. This node is heavily work in progress and there are some unwanted behaviors that will be fixed in future releases." BlendStackInput_0 LocalToComponentSpace_0 Steering_1 :`Width` 960 :`Height` 624 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Steering (Experimental!): A second steering node is needed for turn in places, since certain properties on this node are not yet pinnable. This will be removed in future releases." Steering_2 :`Width` 1616 :`Height` 512 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false))

(blendstack `AnimGraph/MotionMatching_0`
  (bind _value (`AnimNodeReference|MMBlendStackInput`))
  (bind _value_2 (`AnimNodeReference|MMBlendStackInput`))
  (bind _value_3 (`AnimNodeReference|MMBlendStackInput`))
  (bind _returnvalue (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value_2))
  (bind _asanim_sequence (cast `AnimSequence` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value_2) :!pure true))
  (bind BlendStackInput_0 (`BlendStackInput`))
  (bind LocalToComponentSpace_0 (`LocalToComponentSpace` :`LocalPose` BlendStackInput_0))
  (bind OrientationWarping_1 (`OrientationWarping` :`ComponentPose` LocalToComponentSpace_0 :`Alpha` (`AnimationWarpingLibrary.GetCurveValueFromAnimation` _asanim_sequence "Enable_Warping" _returnvalue) :`LocomotionDirection` (`self.LastNonZeroVelocity`) :`CurrentAnimAsset` _asanim_sequence :`CurrentAnimAssetTime` _returnvalue :`WarpingSpace` (`PropertyAccess|Get_OrientationWarpingWarpingSpace`) :`Mode` Graph :`TargetTime` 0.0 :`LocomotionAngleDeltaThreshold` 135.0 :`SpineBones` [(struct :`BoneName` spine_01) (struct :`BoneName` spine_02) (struct :`BoneName` spine_03) (struct :`BoneName` spine_04) (struct :`BoneName` spine_05)] :`IKFootRootBone` (struct :`BoneName` ik_foot_root) :`IKFootBones` [(struct :`BoneName` ik_foot_l) (struct :`BoneName` ik_foot_r)] :`RotationInterpSpeed` 8.0 :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind ResetRoot_0 (`ResetRoot` :`ComponentPose` OrientationWarping_1 :`AlphaBoolBlend` (struct :`BlendOption` Linear)))
  (bind Steering_1 (`Steering` :`ComponentPose` ResetRoot_0 :`bAlphaBoolEnabled` (`self.EnableSteering` _value_3) :`TargetOrientation` (`self.Get_DesiredFacing`) :`CurrentAnimAsset` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value_3) :`CurrentAnimAssetTime` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value_3) :`ProceduralTargetTime` 0.4 :`DisableSteeringBelowSpeed` 10.0 :`AlphaInputType` Bool :`AlphaBoolBlend` (struct :`BlendInTime` 0.1 :`BlendOutTime` 0.1 :`BlendOption` Linear)))
  (bind Steering_0 (`Steering` :`ComponentPose` Steering_1 :`bAlphaBoolEnabled` (`KismetArrayLibrary.Array_Contains` (`self.CurrentDatabaseTags`) "TurnInPlace") :`TargetOrientation` (`self.Get_DesiredFacing`) :`CurrentAnimAsset` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` _value) :`CurrentAnimAssetTime` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` _value) :`ProceduralTargetTime` 1000000.0 :`DisableSteeringBelowSpeed` -1.0 :`AlphaInputType` Bool :`AlphaBoolBlend` (struct :`BlendInTime` 0.1 :`BlendOutTime` 0.1 :`BlendOption` Linear)))
  (bind ComponentToLocalSpace_0 (`ComponentToLocalSpace` :`ComponentPose` Steering_0))
  (bind BlendStackResult_0 (`BlendStackResult` :`Result` ComponentToLocalSpace_0))
  (comment "This is the internal graph of the motion matching node. A new instance of this graph is used for each animation that gets played, meaning anything done here gets applied to a single animation, not the blended result. This improves warping and blending behaviors." BlendStackInput_0 BlendStackResult_0 ComponentToLocalSpace_0 LocalToComponentSpace_0 OrientationWarping_1 ResetRoot_0 Steering_0 Steering_1 :`Width` 3504 :`Height` 1312 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Apply Orientation Warping (Strafe Warping is a better descriptor) to the motion matching output, which causes the feet to move in different directions based on the locomotion direction. This can allow a forward walk to \"strafe\" at different angles, which reduces foot sliding.

Currently there is an issue with orientation warping when the animation is not moving in a straight line, which is why we use an anim curve to only enable orientation warping during sections of the animations where the motion is straight, This should be fixed in future releases." LocalToComponentSpace_0 OrientationWarping_1 :`Width` 1552 :`Height` 608 :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Steering (Experimental!): This node applies additional rotation to the animation's root motion in order to steer it toward a target. The root motion is consumed by the Offset Root Bone node, which is handles the actual rotation of the root. This node is heavily work in progress and there are some unwanted behaviors that will be fixed in future releases." ResetRoot_0 Steering_1 :`Width` 880 :`Height` 608 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false)
  (comment "Steering (Experimental!): A second steering node is needed for turn in places, since certain properties on this node are not yet pinnable. This will be removed in future releases." Steering_0 :`Width` 1008 :`Height` 480 :`CommentColor` (struct :`R` 1.0 :`G` 0.833333 :`A` 1.0) :`bCommentBubbleVisible_InDetailsPanel` false))
