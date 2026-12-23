# 13 — Dependencies(外部依赖,52 项)

## 内容资产(37)

| 资产路径 | 类型 |
|---|---|
| `/Engine/EditorBlueprintResources/StandardMacros` | StandardMacros_C |
| `/AscentCombatFramework/CharacterController/ACF_IK_ALI` | ACF_IK_ALI_C |
| `/AscentCombatFramework/Animation/ACF_IKLayer_ABP` | ACF_IKLayer_ABP_C |
| `/AscentCombatFramework/CharacterController/ACF_Overlay_ALI` | ACF_Overlay_ALI_C |
| `/AscentCombatFramework/CharacterController/ACF_Moveset_ALI` | ACF_Moveset_ALI_C |
| `/AscentCombatFramework/CharacterController/ACF_Riding_ALI` | ACF_Riding_ALI_C |
| `/Game/FullSample/Animations/AnimBPs/ACF_CarRiderLayer` | ACF_CarRiderLayer_C |
| `/Game/FullSample/Animations/AnimBPs/ACF_HorseRiderLayer` | ACF_HorseRiderLayer_C |
| `/Game/FullSample/Animations/AnimBPs/Overlays/ACF_UnarmedOverlay` | ACF_UnarmedOverlay_C |
| `/Game/FullSample/Animations/Locomotion/Unarmed/ACF_UnarmedMoveset` | ACF_UnarmedMoveset_C |
| `/Game/FullSample/GASP/Animations/Overlays/ACF_MMSwordOverlay` | ACF_MMSwordOverlay_C |
| `/Game/FullSample/GASP/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin` | Skeleton |
| `/Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP` | ACFMotionMatchingComponentBP_C |
| `/Game/FullSample/GASP/Blueprints/Data/BPI_InteractionTransform` | BPI_InteractionTransform_C |
| `/Game/FullSample/GASP/Blueprints/Data/E_Gait` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/BFL_DebugShapes` | BFL_DebugShapes_C |
| `/Game/FullSample/GASP/Blueprints/Data/E_ExperimentalStateMachineState` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_MovementDirection` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_MovementDirectionBias` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_MovementMode` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_MovementState` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_RotationMode` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/E_Stance` | UserDefinedEnum |
| `/Game/FullSample/GASP/Blueprints/Data/S_BlendStackInputs` | UserDefinedStruct |
| `/Game/FullSample/GASP/Blueprints/Data/S_ChooserOutputs` | UserDefinedStruct |
| `/Game/FullSample/GASP/Blueprints/Data/S_MovementDirectionThresholds` | UserDefinedStruct |
| `/Game/FullSample/GASP/UEFN_Mannequin/Rigs/MDT_UEFN_Mannequin` | MirrorDataTable |
| `/Game/FullSample/GASP/Animations/Overlays/Additive/ACF_BowAdditiveOverlay` | ACF_BowAdditiveOverlay_C |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/AimOffset/AO_Blend_Curve` | CurveFloat |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/AimOffset/BS_Neutral_AO_Stand` | BlendSpace |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/ExperimentalStateMachineData/CHT_AnimationsForStateMachine` | ChooserTable |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/ExperimentalStateMachineData/StrafeOffsetCurveContainer` | AnimSequence |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases` | ChooserTable |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases_Sparse` | ChooserTable |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/Run/BS1D_Additive_Lean_Run` | BlendSpace1D |
| `/Game/FullSample/GASP/Animations/Overlays/Additive/Weapons/Pistol/ACF_MMPistolAdditiveOverlay` | ACF_MMPistolAdditiveOverlay_C |
| `/Game/FullSample/GASP/Animations/Overlays/Additive/Weapons/Rifle/ACF_MMRifleAdditiveOverlay` | ACF_MMRifleAdditiveOverlay_C |

## 原生模块(15)

`/Script/GameplayTags`, `/Script/AnimGraph`, `/Script/AnimGraphRuntime`, `/Script/AscentCombatFramework`, `/Script/CharacterController`, `/Script/MountSystem`, `/Script/PropertyAccessNode`, `/Script/AnimationWarpingEditor`, `/Script/AnimationWarpingRuntime`, `/Script/PoseSearch`, `/Script/Chooser`, `/Script/ChooserUncooked`, `/Script/BlendStack`, `/Script/BlendStackEditor`, `/Script/PoseSearchEditor`

## 被引用情况(get_referencers)

- `/Game/FullSample/GASP/Blueprints/ACF_MMFullPlayer_BP`
- `/Game/FullSample/GASP/Blueprints/ACF_MMSparseTemplate_ABP`
- `/Game/FullSample/GASP/UEFN_Mannequin/Animations/ExperimentalStateMachineData/CHT_AnimationsForStateMachine`
- `/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases`
- `/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases_Sparse`
- `/Game/FullSample/GASP/Blueprints/ACF_MMUltPlayer_BP`
- `/Game/FullSample/GASP/Blueprints/AnimNotifies/BP_NotifyState_EarlyTransition`
- `/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases_Dense`

## 关键依赖分组

- **Motion Matching 生态**:`CHT_PoseSearchDatabases`(Dense)、`CHT_PoseSearchDatabases_Sparse`、`CHT_PoseSearchDatabases_Dense`(被引用)、`CHT_AnimationsForStateMachine`、`/Script/PoseSearch`、`/Script/Chooser`;`ACFMotionMatchingComponentBP`(组件本身)。
- **动画层**:接口 `ACF_Moveset_ALI`/`ACF_Overlay_ALI`/`ACF_Riding_ALI`/`ACF_IK_ALI` + 实现 8 个 ABP。
- **骨骼/镜像**:`SK_UEFN_Mannequin`(Skeleton)、`MDT_UEFN_Mannequin`(MirrorDataTable)。
- **数据结构**:`S_BlendStackInputs`、`S_ChooserOutputs`、`S_MovementDirectionThresholds`;枚举 `E_Gait`/`E_MovementMode`/`E_MovementState`/`E_RotationMode`/`E_Stance`/`E_MovementDirection`/`E_MovementDirectionBias`/`E_ExperimentalStateMachineState`。
- **动画资产**:`BS_Neutral_AO_Stand`(BlendSpace)、`BS1D_Additive_Lean_Run`(BlendSpace1D)、`AO_Blend_Curve`(CurveFloat)、`StrafeOffsetCurveContainer`(AnimSequence)。
- **接口**:`BPI_InteractionTransform`;**调试**:`BFL_DebugShapes`;**Notify**:`BP_NotifyState_EarlyTransition`(被引用者)。