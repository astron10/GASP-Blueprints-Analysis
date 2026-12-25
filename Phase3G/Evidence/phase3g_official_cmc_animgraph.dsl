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
