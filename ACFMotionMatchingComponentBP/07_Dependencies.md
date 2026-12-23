# 07 — Dependencies(外部依赖)

来源: `AssetTools.get_dependencies`(Asset Registry 硬依赖)。原生包(/Script/*)为代码模块引用,非内容资产。

## 内容资产依赖

| 资产 | 类型 | 用途(依据图数据) |
|---|---|---|
| `/Script/PhysicsCore` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/PhysicsCore |  |
| `/Script/GameplayTags` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/GameplayTags |  |
| `/Script/AnimGraph` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/AnimGraph |  |
| `/Script/AnimGraphRuntime` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/AnimGraphRuntime |  |
| `/Engine/EditorBlueprintResources/StandardMacros` | StandardMacros_C | IsValid 宏实例 (GetDesiredGait) |
| `/Script/AscentCombatFramework` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/AscentCombatFramewor |  |
| `/Script/CharacterController` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/CharacterController |  |
| `/Script/MotionWarping` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/MotionWarping |  |
| `/AscentCombatFramework/Blueprints/Components/ACFVaultComponentBP` | ACFVaultComponentBP_C | GetComponentByClass + Vault 相关变量/函数 (GenericTryTravesal) |
| `/AscentCombatFramework/Blueprints/Game/ACFEffectsManagerComponentBP` | ACFEffectsManagerComponentBP_C | PlayAudioEvent: GetComponentByClass → TriggerFootstep |
| `/Script/AnimationWarpingRuntime` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/AnimationWarpingRunt |  |
| `/AscentCombatFramework/CharacterController/ACF_VaultFunctionLibrary_BP` | ACF_VaultFunctionLibrary_BP_C | FindVaultableFrontEdge / FindVaultableBackEdge (GenericTryTravesal) |
| `/AscentCombatFramework/Blueprints/Game/EFeets` | UserDefinedEnum | 枚举引用 |
| `/Game/FullSample/GASP/LevelPrototyping/LevelBlock_Traversable` | LevelBlock_Traversable_C | CastToLevelBlock_Traversable (TryTraversalAction 前缘检测) |
| `/Game/FullSample/GASP/Blueprints/Data/S_TraversalCheckResult` | UserDefinedStruct | 核心遍历结果结构体 (全部 Traversal 函数) |
| `/Script/PoseSearch` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/PoseSearch |  |
| `/Script/Chooser` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/Chooser |  |
| `/Script/ChooserUncooked` | ERR: Tool error [get_asset_class]: Asset does not exist: /Script/ChooserUncooked |  |
| `/Game/FullSample/GASP/Audio/Foley/DABP_FoleyAudioBank` | DABP_FoleyAudioBank_C | PlayAudioEvent: GetSoundfromFoleyEvent |
| `/Game/FullSample/GASP/Audio/Foley/DefaultFoleyEventAudioBank` | DABP_FoleyAudioBank_C |  |
| `/Game/FullSample/GASP/Blueprints/Data/BPI_InteractionTransform` | BPI_InteractionTransform_C | 接口调用 SetInteractionTransform (TryTraversalAction) |
| `/Game/FullSample/GASP/Blueprints/Data/CharacterInputState` | UserDefinedStruct | 输入状态结构体 (Sprint/Aim/SetWantsWalk/UpdateInputState_Server) |
| `/Game/FullSample/GASP/Blueprints/Data/Curve_StrafeSpeedMap` | CurveFloat | StrafeSpeedMapCurve 变量 + CalculateMaxSpeed 系列 |
| `/Game/FullSample/GASP/Blueprints/Data/E_AnalogStickBehavior` | UserDefinedEnum | MovementStickMode 变量类型 |
| `/Game/FullSample/GASP/Blueprints/Data/E_Gait` | UserDefinedEnum | Gait 变量类型 |
| `/Game/FullSample/GASP/Blueprints/Data/E_TraversalActionType` | UserDefinedEnum | TraversalResult.actionType 类型 (SelectActionType) |
| `/Game/FullSample/GASP/Blueprints/Data/S_TraversalCheckInputs` | UserDefinedStruct | 遍历输入结构体 (GetTraversalCheckInputs / TryTraversalAction) |
| `/Game/FullSample/GASP/Blueprints/Data/S_TraversalChooserInputs` | UserDefinedStruct | EvaluateChooser 输入 (TryTraversalAction / Int_SelectActionTypeAndMontages) |
| `/Game/FullSample/GASP/Blueprints/Data/S_TraversalChooserOutputs` | UserDefinedStruct | EvaluateChooser 输出 (有效 Montage 列表) |
| `/Game/FullSample/GASP/UEFN_Mannequin/Animations/Traversal/CHT_TraversalAnims` | ChooserTable | Chooser 表: MotionMatch 结果选择 Montage |

## 原生模块依赖

/Script/PhysicsCore, /Script/GameplayTags, /Script/AnimGraph, /Script/AnimGraphRuntime, /Script/AscentCombatFramework, /Script/CharacterController (ACF), /Script/MotionWarping, /Script/AnimationWarpingRuntime, /Script/PoseSearch, /Script/Chooser, /Script/ChooserUncooked

## 被引用情况 (get_referencers)

- /Game/FullSample/GASP/Blueprints/ACF_MMFullPlayer_BP
- /Game/FullSample/GASP/Blueprints/ACF_MMTemplate_ABP
- /Game/FullSample/GASP/Blueprints/ACF_MMUltPlayer_BP

说明: 任务要求的 Motion Warping 相关资源 = `/Script/MotionWarping` 组件 + `UpdateWarpTargets` 函数;Interaction Transform 接口 = `BPI_InteractionTransform`;PoseSearch Database/Schema 通过 `CHT_TraversalAnims` Chooser 间接使用(TryTraversalAction 中 `MotionMatch` 返回 `SelectedDatabase`)。