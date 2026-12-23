# 02 — Variables (31 个成员变量)

来源: `list_variables` + `get_variable_category` + `get_variable_replication` + CDO 真实默认值(`get_properties` 按属性名批量读取)+ FiBData 解码(显示名/提示)。

| # | Name | 显示名 (FiB) | Category | Replication | 类型 | 默认值 (CDO 实测) | Tooltip (FiB) |
|---|---|---|---|---|---|---|---|
| 1 | `CharacterMovement` | Character Movement | Components | None | ObjRef /Script/CharacterController.ACFCharacterMovementComponent | None |  |
| 2 | `TraversalResult` | Traversal Result | Traversal | RepNotify | Struct S_TraversalCheckResult | {"actionType":"None","hasFrontLedge":false,"frontLedgeLocation":{"x":0,"y":0,"z":0},"frontLedgeNormal":{"x":0,"y":0,"z":0},"hasBackLedge":false,"backLedgeLocation":{"x":0,"y":0,"z":0},"backLedgeNormal":{"x":0,"y":0,"z":0},"hasBackFloor":false,"backFloorLocation":{"x":0,"y":0,"z":0},"obstacleHeight":0,"obstacleDepth":0,"backLedgeHeight":0,"hitComponent":"None","chosenMontage":"None","startTime":0,"playRate":0} |  |
| 3 | `DoingTraversalAction` | Doing Traversal Action | Traversal | None | Bool | false |  |
| 4 | `IgnoreCorrectionsDelay` | Ignore Corrections Delay | Traversal | None | Real | 0.20000000298023224 |  |
| 5 | `WasMovingOnGroundLastFrame_Simulated` | Was Moving on Ground Last Frame Simulated | Movement | None | Bool | true |  |
| 6 | `LastUpdateVelocity` | Last Update Velocity | Movement | None | Struct Vector | (0, 0, 0) |  |
| 7 | `StrafeSpeedMapCurve` | Strafe Speed Map Curve | Movement | None | ObjRef /Script/Engine.CurveFloat | /Game/FullSample/GASP/Blueprints/Data/Curve_StrafeSpeedMap.Curve_StrafeSpeedMap |  |
| 8 | `Gait` | Gait | Movement | None | Enum E_Gait | Run |  |
| 9 | `WalkSpeeds` | Walk Speeds | Movement | None | Struct Vector | (200, 180, 150) | X = Forward Speed, Y = Strafe Speed, Z = Backwards Speed |
| 10 | `RunSpeeds` | Run Speeds | Movement | None | Struct Vector | (500, 350, 300) |  |
| 11 | `SprintSpeeds` | Sprint Speeds | Movement | None | Struct Vector | (700, 700, 700) |  |
| 12 | `CrouchSpeeds` | Crouch Speeds | Movement | None | Struct Vector | (225, 200, 180) |  |
| 13 | `JustLanded` | Just Landed | Movement | None | Bool | false |  |
| 14 | `LandVelocity` | Land Velocity | Movement | None | Struct Vector | (0, 0, 0) |  |
| 15 | `UsingAttributeBasedRootMotion` | Using Attribute Based Root Motion | Movement | None | Bool | false |  |
| 16 | `CharacterInputState` | Character Input State | Input | Replicated | Struct CharacterInputState | {"wantsToSprint":false,"wantsToWalk":false,"wantsToStrafe":true,"wantsToAim":false} |  |
| 17 | `MotionWarping` | Motion Warping | Default | None | ObjRef /Script/MotionWarping.MotionWarpingComponent | None |  |
| 18 | `CharOwner` | Char Owner | Components | None | ObjRef /Script/Engine.Character | None |  |
| 19 | `MovementStickMode` | Movement Stick Mode | Input | None | Enum E_AnalogStickBehavior | Fixed Speed - Walk / Run |  |
| 20 | `AnalogWalk/RunThreshold` | Analog Walk/ Run Threshold | Input | None | Real | 0.699999988079071 |  |
| 21 | `FoleyAudioBank` | Foley Audio Bank | Audio | None | ObjRef /Game/FullSample/GASP/Audio/Foley/DABP_FoleyAudioBank.DABP_FoleyAudioBank_C | /Game/FullSample/GASP/Audio/Foley/DefaultFoleyEventAudioBank.DefaultFoleyEventAudioBank |  |
| 22 | `Mesh` | Mesh | Default | None | ObjRef /Script/Engine.SkeletalMeshComponent | None |  |
| 23 | `CapsuleComponent` | Capsule Component | Default | None | ObjRef /Script/Engine.CapsuleComponent | None |  |
| 24 | `InputVector` | Input Vector | Default | None | Struct Vector2D | (0, 0, ) |  |
| 25 | `Draw Debug ` | Draw Debug | Debug | None | Int | 0 |  |
| 26 | `Debug Duration` | Debug Duration | Debug | None | Real | 5 |  |
| 27 | `TryVaultEverything` | Try Vault Everything | Traversal | None | Bool | false |  |
| 28 | `ACF_VaultComponent_BP` | ACF Vault Component BP | Default | None | ObjRef /AscentCombatFramework/Blueprints/Components/ACFVaultComponentBP.ACFVaultComponentBP_C | None |  |
| 29 | `SkipBack` | Skip Back | Default | None | Bool | false |  |
| 30 | `ShowDebug` | Show Debug | Default | None | Bool | false |  |
| 31 | `TraversalHeightTreshaold` | Traversal Height Treshaold | Default | None | Real | 30 |  |

## 类型 schema 明细(CDO 层)

结构体/枚举的完整字段定义(CDO schema)已并入 `01_Component_Settings.md` 的 CDO JSON,并保留于采集附件 `cdo-properties.json`。

## 注记

- `Instance Editable` / `Expose on Spawn` / 复制条件等编辑器元数据 MCP 未提供读取接口(见 00 报告的限制章节)。
- `TraversalResult` 为 RepNotify(Replication 列已实测);OnRep 图: `Graphs/OnRep_TraversalResult.json`。
- `CharacterInputState` 为 Replicated(输入状态结构体整体复制,配合 `UpdateInputState_Server` RPC)。