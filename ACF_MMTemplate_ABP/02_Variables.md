# 02 — Variables (70 个成员变量)

来源: `list_variables` + `get_variable_category` + `get_variable_replication` + CDO 实测默认值 + FiBData 解码(显示名/提示,已按预期显示名验证)。

| # | Name | 显示名 (FiB) | Category | Replication | 类型 | 默认值 (CDO 实测) | Tooltip (FiB) |
|---|---|---|---|---|---|---|---|
| 1 | `Character` | Character | References | None | Struct /Script/AscentCombatFramework.ACFCharacter | None |  |
| 2 | `CharacterMovement` | Character Movement | References | None | Struct /Script/CharacterController.ACFCharacterMovementComponent | None |  |
| 3 | `MovementMode` | Movement Mode | States | None | Enum E_MovementMode | OnGround |  |
| 4 | `MovementMode_LastFrame` | Movement Mode Last Frame | States | None | Enum E_MovementMode | OnGround |  |
| 5 | `RotationMode` | Rotation Mode | States | None | Enum E_RotationMode | OrientToMovement |  |
| 6 | `RotationMode_LastFrame` | Rotation Mode Last Frame | States | None | Enum E_RotationMode | OrientToMovement |  |
| 7 | `MovementState` | Movement State | States | None | Enum E_MovementState | Idle |  |
| 8 | `MovementState_LastFrame` | Movement State Last Frame | States | None | Enum E_MovementState | Moving |  |
| 9 | `Gait` | Gait | States | None | Enum E_Gait | Walk |  |
| 10 | `Gait_LastFrame` | Gait Last Frame | States | None | Enum E_Gait | Walk |  |
| 11 | `Stance` | Stance | States | None | Enum E_Stance | Stand |  |
| 12 | `Stance_LastFrame` | Stance Last Frame | States | None | Enum E_Stance | Stand |  |
| 13 | `CharacterTransform` | Character Transform | Essential Values | None | Struct ToolsetTransform | {"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0},"scale":{"x":1,"y":1,"z":1}} |  |
| 14 | `CharacterTransform_LastFrame` | Character Transform Last Frame | Essential Values | None | Struct ToolsetTransform | {"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0},"scale":{"x":1,"y":1,"z":1}} |  |
| 15 | `RootTransform` | Root Transform | Essential Values | None | Struct ToolsetTransform | {"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0},"scale":{"x":1,"y":1,"z":1}} |  |
| 16 | `HasAcceleration` | Has Acceleration | Essential Values | None | Bool | false |  |
| 17 | `Acceleration_0` | Acceleration 0 | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 18 | `Acceleration_LastFrame` | Acceleration Last Frame | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 19 | `AccelerationAmount` | Acceleration Amount | Essential Values | None | Real | 0 |  |
| 20 | `HasVelocity` | Has Velocity | Essential Values | None | Bool | false |  |
| 21 | `Velocity` | Velocity | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 22 | `Velocity_LastFrame` | Velocity Last Frame | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 23 | `VelocityAcceleration` | Velocity Acceleration | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 24 | `LastNonZeroVelocity` | Last Non Zero Velocity | Essential Values | None | Struct Vector | (0, 0, 0) |  |
| 25 | `Speed2D` | Speed2D | Essential Values | None | Real | 0 |  |
| 26 | `TrajectoryGenerationData_Idle` | Trajectory Generation Data Idle | Trajectory | None | Struct PoseSearchTrajectoryData | {"rotateTowardsMovementSpeed":0,"maxControllerYawRate":100,"bendVelocityTowardsAcceleration":0,"bUseSpeedRemappingCur… |  |
| 27 | `TrajectoryGenerationData_Moving` | Trajectory Generation Data Moving | Trajectory | None | Struct PoseSearchTrajectoryData | {"rotateTowardsMovementSpeed":0,"maxControllerYawRate":0,"bendVelocityTowardsAcceleration":0,"bUseSpeedRemappingCurve… |  |
| 28 | `Trajectory` | Trajectory | Trajectory | None | Struct TransformTrajectory | {"samples":[]} |  |
| 29 | `TrajectoryCollision` | Trajectory Collision | Trajectory | None | Struct PoseSearchTrajectory_WorldCollisionResults | {"timeToLand":0,"landSpeed":0} |  |
| 30 | `PreviousDesiredControllerYaw` | Previous Desired Controller Yaw | Trajectory | None | Real | 0 |  |
| 31 | `MMDatabaseLOD` | MMDatabase LOD | Essential Values | None | Int | 0 |  |
| 32 | `CurrentSelectedDatabase` | Current Selected Database | Essential Values | None | Struct /Script/PoseSearch.PoseSearchDatabase | None |  |
| 33 | `CurrentDatabaseTags` | Current Database Tags | Essential Values | None |  | [] |  |
| 34 | `HeavyLandSpeedThreshold` | Heavy Land Speed Threshold | Essential Values | None | Real | 700 |  |
| 35 | `InteractionTransform` | Interaction Transform | Essential Values | None | Struct ToolsetTransform | {"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0},"scale":{"x":1,"y":1,"z":1}} |  |
| 36 | `Trj_PastVelocity` | Trj Past Velocity | Trajectory | None | Struct Vector | (0, 0, 0) |  |
| 37 | `Trj_CurrentVelocity` | Trj Current Velocity | Trajectory | None | Struct Vector | (0, 0, 0) |  |
| 38 | `Trj_FutureVelocity` | Trj Future Velocity | Trajectory | None | Struct Vector | (0, 0, 0) |  |
| 39 | `OffsetRootBoneEnabled` | Offset Root Bone Enabled | Essential Values | None | Bool | true |  |
| 40 | `BlendStackInputs` | Blend Stack Inputs | State Machine (Experimental) | AnimGraph | None | Struct S_BlendStackInputs | {"anim":"None","loop":false,"start Time":0,"blend Time":0,"blend Profile":"None","tags":[]} |  |
| 41 | `Previous_BlendStackInputs` | Previous Blend Stack Inputs | State Machine (Experimental) | AnimGraph | None | Struct S_BlendStackInputs | {"anim":"None","loop":false,"start Time":0,"blend Time":0,"blend Profile":"None","tags":[]} |  |
| 42 | `StateMachineState` | State Machine State | State Machine (Experimental) | AnimGraph | None | Enum E_ExperimentalStateMachineState | Idle Loop |  |
| 43 | `NoValidAnim` | No Valid Anim | State Machine (Experimental) | AnimGraph | None | Bool | true |  |
| 44 | `NotifyTransition_Re-Transition` | NotifyTransition_Re-Transition | State Machine (Experimental) | AnimGraph | None | Bool | false | Set the "State Machine State" from the function's input. This is used within the choose… |
| 45 | `NotifyTransition_ToLoop` | NotifyTransition_ToLoop | State Machine (Experimental) | AnimGraph | None | Bool | false | Set the "State Machine State" from the function's input. This is used within the choose… |
| 46 | `DebugExperimentalStateMachine` | Debug Experimental State Machine | State Machine (Experimental) | Debug | None | Bool | false |  |
| 47 | `UseExperimentalStateMachine` | Use Experimental State Machine | State Machine (Experimental) | None | Bool | false |  |
| 48 | `PlantSettings_Default` | Plant Settings Default | Foot Placement | None | Struct FootPlacementPlantSettings | {"speedThreshold":60,"distanceToGround":10,"lockType":"PivotAroundBall","unplantRadius":20,"replantRadiusRatio":0.200… |  |
| 49 | `PlantSettings_Stops` | Plant Settings Stops | Foot Placement | None | Struct FootPlacementPlantSettings | {"speedThreshold":20,"distanceToGround":10,"lockType":"PivotAroundBall","unplantRadius":40,"replantRadiusRatio":0.75,… |  |
| 50 | `InterpolationSettings_Default` | Interpolation Settings Default | Foot Placement | None | Struct FootPlacementInterpolationSettings | {"unplantLinearStiffness":100,"unplantLinearDamping":1,"unplantAngularStiffness":450,"unplantAngularDamping":1,"separ… |  |
| 51 | `InterpolationSettings_Stops` | Interpolation Settings Stops | Foot Placement | None | Struct FootPlacementInterpolationSettings | {"unplantLinearStiffness":250,"unplantLinearDamping":1,"unplantAngularStiffness":450,"unplantAngularDamping":1,"separ… |  |
| 52 | `MovementDirection` | Movement Direction | State Machine (Experimental) | Movement Direction | None | Enum E_MovementDirection | F |  |
| 53 | `MovementDirectionLastFrame` | Movement Direction Last Frame | State Machine (Experimental) | Movement Direction | None | Enum E_MovementDirection | F |  |
| 54 | `MovementDirectionBias` | Movement Direction Bias | State Machine (Experimental) | Movement Direction | None | Enum E_MovementDirectionBias | LeftFootForward |  |
| 55 | `MovementDirectionThresholds` | Movement Direction Thresholds | State Machine (Experimental) | Movement Direction | None | Struct S_MovementDirectionThresholds | {"fL":-60,"fR":60,"bL":-120,"bR":120} |  |
| 56 | `TargetRotation` | Target Rotation | State Machine (Experimental) | Target Rotation | None | Struct Rotator | {"pitch":0,"yaw":0,"roll":0} |  |
| 57 | `TargetRotationOnTransitionStart` | TargetRotationOnTransitionStart | State Machine (Experimental) | Target Rotation | None | Struct Rotator | {"pitch":0,"yaw":0,"roll":0} |  |
| 58 | `OffsetRootTranslationRadius` | Offset Root Translation Radius | Root Offset | None | Real | 30 |  |
| 59 | `IsSandboxCharacterValid` | Is Sandbox Character Valid | ACF | None | Bool | false |  |
| 60 | `UseThreadSafeUpdateAnimation` | Use Thread Safe Update Animation | ACF | None | Bool | true |  |
| 61 | `Search Cost` | Search Cost | State Machine (Experimental)|Anim Graph | None | Real | 0 |  |
| 62 | `TargetRotationDelta` | Target Rotation Delta | State Machine (Experimental) | Target Rotation | None | Real | 0 |  |
| 63 | `MotionComp` | Motion Comp | References | None | Struct /Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP.ACFMotionMatchingComponentBP_C | None |  |
| 64 | `Riding` | Riding | ACF | None | Bool | false |  |
| 65 | `RidingComp` | Riding Comp | Default | None | Struct /Script/MountSystem.ACFRiderComponent | None |  |
| 66 | `TurnInPlaceMaxAngle` | TurnInPlaceMaxAngle | ACF | None | Real | 50 |  |
| 67 | `UseDenseDB` | Use Dense DB | ACF | None | Bool | true |  |
| 68 | `EnableIK` | Enable IK | ACF | None | Bool | false |  |
| 69 | `HandL_IK_Alpha` | Hand L IK Alpha | Default | None | Real | 0 |  |
| 70 | `Max Rotation Error` | Max Rotation Error | Default | None | Real | 90 |  |

## 关键变量与 Motion Matching / Traversal 的关系(依据节点连接,非名称推测)

- `Motion Comp` (motionComp):类型为 `ACFMotionMatchingComponentBP_C` — AnimBP 持有运动匹配组件引用(FiB 类型索引证实)。
- `Current Selected Database` / `MM Database LOD` / `Use Dense DB` / `Current Database Tags`:PoseSearch 数据库运行时选择(3 个 Chooser 表 `CHT_PoseSearchDatabases*`)。
- `Blend Stack Inputs` / `Previous Blend Stack Inputs` (`S_BlendStackInputs`):BlendStack 系统输入;`NodeReference:StateMachineBlendStackInput`/`MMBlendStackInput` 节点在图内引用。
- `Interaction Transform` (`interactionTransform`):Traversal 交互变换,由 `SetInteractionTransform`(接口实现)写入。
- `Trajectory Generation Data Idle/Moving` + `Trj Past/Current/Future Velocity`:运动匹配 Trajectory 输入(Update_Trajectory 维护)。
- `State Machine State` (`E_ExperimentalStateMachineState`)+ `Use Experimental State Machine` + `Debug Experimental State Machine`:实验状态机开关与状态。
- `Moveset Layers` / `Overlay Layers` / `Rider Layers` / `IK Layer` + `Current Moveset/Overlay/Rider Instance`:Linked Anim Layer 动态绑定(映射表变量)。
- `Plant Settings *` / `Interpolation Settings *` (`FootPlacementPlantSettings`/`FootPlacementInterpolationSettings`):FootPlacement 节点配置。
- `Offset Root Bone Enabled` / `Offset Root Translation Radius`:OffsetRootBone 节点控制。
- `Enable IK` / `Hand L IK Alpha` / `Max Rotation Error`:IK 开关与参数。
