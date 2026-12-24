# Hyper Animation System 实施报告

日期：2026-12-24  
工程：`F:\Projects\UnrealEngine5\ProjectA`  
本轮目标：按用户最新澄清，基于 ACF 原生架构实现 Hyper Animation System C++，不引入 GASP Mover 2.0 运行时依赖。

## 1. 已完成的交付物

### 1.1 备份（用户先决要求）

已将旧 GASP Mover 2.0 + ACF 结合状态的**两个 C++ 插件**完整备份：

- 目录：`F:\Projects\UnrealEngine5\_backup\GASP2Mover_ACF_20261224`
- Zip：`F:\Projects\UnrealEngine5\_backup\GASP2Mover_ACF_20261224.zip`
- 内容：
  - `HyperRPGFramework/Source`（当前 GASP2/Mover 改造版，1,227 个文件）
  - `HyperRPGFramework/Config`、`HyperRPGFramework.uplugin`
  - `GASP-Refactored-2.0/Source`（126 个文件）、`Config`、`GASP.uplugin`
  - `ProjectContext/ProjectA.uproject`、`DefaultEngine.ini`、`DefaultGameplayTags.ini`
  - `README_BACKUP.txt`、`MANIFEST_SHA256.txt`（1,374 个文件的 SHA-256）
- 不包含 Content、Binaries、Intermediate。恢复时把对应 Source/Config/uplugin 放回 `ProjectA/Plugins`，恢复 `ProjectContext` 的三个文件，再重新生成工程并编译。
- 另：旧 ProjectA 内的 GASP2 插件目录已移到 `_backup/ProjectA_GASP-Refactored-2.0_removed_20261224`；该目录与上面的 Zip 独立保留。

### 1.2 审查与映射文档

- `ProjectA/Docs/HyperAnimationSystem_Audit.md`
  - ProjectA / HyperRPGFramework 结构、旧 GASP 2.0 遗留、ACF 原生类、Sample 两个蓝图的功能、GASP 1.12 可借鉴清单、继承方案、Tick/网络/AnimGraph 保留策略、风险。
  - 已按用户澄清修正命名：现有 `UHyperAnimInstance` 是原 `UACFAnimInstance` 的改名版本，保持不动；新类改名 `UHyperMotionMatchingAnimInstance : public UHyperAnimInstance`。
- `ProjectA/Docs/HyperAnimationSystem_MigrationMap.md`
  - ACFMotionMatchingComponentBP：全部 27 个 Function、17 个已实现 Event（另有 2 个样本未实现事件单独标注）、31 个 Variable 的逐项归宿。
  - ACF_MMTemplate_ABP：全部 77 个 Function、70 个 Variable、AnimGraph 保留节点表。
- `ProjectA/Docs/HyperAnimationSystem_ImplementationReport.md`（本文件）。

### 1.3 新增/修改的 C++

新增文件（位于 `ProjectA/Plugins/HyperRPGFramework/Source/HyperCharacterController`）：

- `Public/Animation/HyperMotionMatchingTypes.h`
  - `EHyperMMGait`、`EHyperMMStance`、`EHyperMMMovementState`、`EHyperMMMovementMode`、`EHyperMMRotationMode`、`EHyperMMAnalogStickBehavior`、`EHyperMMTraversalActionType`、`EHyperMMMovementDirectionBias`
  - `FHyperCharacterInputState`、`FHyperTraversalCheckInputs`、`FHyperTraversalCheckResult`、`FHyperTraversalMontageSet`、`FHyperTraversalChooserInputs/Outputs`、`FHyperMovementDirectionThresholds`
- `Public/Animation/HyperMotionMatchingComponent.h`
- `Private/Animation/HyperMotionMatchingComponent.cpp`
- `Public/Animation/HyperMotionMatchingAnimInstance.h`
- `Private/Animation/HyperMotionMatchingAnimInstance.cpp`

修改：

- `HyperCharacterController.Build.cs`：增加 `PoseSearch`、`Chooser`、`AnimationWarpingRuntime` 模块依赖（UE5.9 原生插件模块，不是 GASP/Mover）。

未修改：

- 没有修改 `UHyperAnimInstance : UAnimInstance`（原 ACFAnimInstance）原有实现。
- 没有修改 `UHyperCharacterMovementComponent` 核心实现。
- 没有修改 ACFSample、ACFTestV41 或 GASP 1.12 参考源码。

### 1.4 运行前验证与 AnimBP 脚手架（第二轮，2026-12-24）

- 使用 `UnrealEditor-Cmd.exe ... -run=pythonscript -unattended -nullrhi -nosplash` 运行验证脚本，通过 `unreal.load_class` 确认以下类及 CDO 已在 UE5.9 反射系统中注册：
  - `/Script/HyperCharacterController.HyperMotionMatchingComponent`
  - `/Script/HyperCharacterController.HyperMotionMatchingAnimInstance`
  - `/Script/HyperCharacterController.HyperAnimInstance`
  - `/Script/HyperCharacterController.HyperCharacterMovementComponent`
  - `/Script/HyperCombatFramework.HyperCharacter`
- 通过 `unreal.AnimBlueprintFactory` 创建并编译了轻量 AnimBP **脚手架**：
  - 资产：`/Game/HyperAnimation/HyperMM_AnimBP_Scaffold`  
    文件：`ProjectA/Content/HyperAnimation/HyperMM_AnimBP_Scaffold.uasset`
  - `parent_class` = `/Script/HyperCharacterController.HyperMotionMatchingAnimInstance`
  - `target_skeleton` = `/HyperRPGFramework/Mannequin/Character/Mesh/UE4_Mannequin_Skeleton`
  - `get_blueprint_parent_class()` 返回值名为 `HyperMotionMatchingAnimInstance`；`get_animation_graphs()` 返回 `['AnimGraph']`。
  - `unreal.BlueprintEditorLibrary.compile_blueprint` 返回 `True`，并生成 `HyperMM_AnimBP_Scaffold_C`；资产已保存。
  - 随后通过编辑器内 MCP `AnimBlueprintToolset.AnimBlueprintDslToolset.Write` 写入并迭代到以下轻量图，并用 `BlueprintToolset.CompileBlueprint` 编译、`EditorToolset.AssetToolset.SaveAsset` 保存：
    ```lisp
    (animgraph `AnimGraph`
      (bind MotionMatching_0 (`MotionMatching` :`BlendTime` 0.5 :`BlendOption` HermiteCubic :`bShouldFilterNotifies` true :`MaxBlendInTimeToOverrideAnimation` 0.03 :`PlayerDepthBlendInTimeMultiplier` 1.1))
      (bind PoseSearchHistoryCollector_0 (`PoseSearchHistoryCollector` :`Source` MotionMatching_0))
      (bind OffsetRootBone_0 (`OffsetRootBone` :`Source` PoseSearchHistoryCollector_0))
      (bind Root_0 (`Root` :`Result` OffsetRootBone_0)))
    ```
  - `CompileBlueprint` 返回 `[]`（无错误、无警告），保存成功。Read 回读的 canonical DSL 只显示非默认属性；样本节点的其余属性被按引擎规则归一化。`PoseSearchHistoryCollector_0` 的图节点 `tag` 已设为 `PoseHistory`，与样本一致。
  - 已按样本节点配置 `OffsetRootBone_0` 的非骨骼参数：`EvaluationMode=Graph`、`TranslationMode=Interpolate`、`RotationMode=Accumulate`、`TranslationHalflife=0.2`、`RotationHalfLife=0`、`MaxTranslationError=30`、`MaxRotationError=45`、`bOnGround=true`、`collisionTestingMode=Disabled`、`collisionTestShapeRadius=30`、`collisionTestShapeOffset=(0,0,60)`，以及速度钳制/半衰期相关标量。
  - 已按样本配置 `PoseSearchHistoryCollector_0`：`PoseCount=2`、`SamplingInterval=0`、`CollectedCurves=[Phase]`、`bResetOnBecomingRelevant=true`、`bStoreScales=false`、`RootBoneRecoveryTime=0.3`、`bGenerateTrajectory=false` 及轨迹采样计数字段。**`CollectedBones` 仍未设置**：样本使用 UEFN 骨架的 `foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis`，而当前 AnimBP 的 `target_skeleton` 是 `UE4_Mannequin_Skeleton`；待切换目标骨架后再配置骨骼列表。
  - 上述参数写入后再次 `CompileBlueprint`（返回 `[]`）并保存；Read 回读的 canonical DSL 已出现 `SamplingInterval=0`、`CollectedCurves=[Phase]`、`RootBoneRecoveryTime=0.3`、`RotationMode=Accumulate`、`TranslationHalflife=0.2`、`MaxTranslationError=30`、`MaxRotationError=45` 等字段。
  - MotionMatching 节点的内部 BlendStack 图当前为默认 `BlendStackInput_0 -> BlendStackResult_0`，尚未加入样本中的 Steering×2 / OrientationWarping / ResetRoot 管线。
- **该 AnimBP 现在有轻量姿势主链 `MotionMatching_0 → PoseSearchHistoryCollector_0 (tag=PoseHistory) → OffsetRootBone_0 → Root_0`，但 MotionMatching 节点的 `Database` 仍为 None，未配置内部 BlendStack 的 Steering/OrientationWarping、IK、StateMachine、Linked Anim Layers（回调引用见下一条）。因此它是结构脚手架，仍不能驱动完整 MM 动画；需要数据库资产与连线才能运行。**
- 通过 `EditorToolset.ObjectToolset.SetProperties` 向 MotionMatching 图节点写入 FMemberReference：`updateFunction.memberName=Update_MotionMatching`、`onMotionMatchingStateUpdatedFunction.memberName=Update_MotionMatching_PostSelection`（`bSelfContext=true`，其余保持默认）。`CompileBlueprint` 再次返回 `[]`，保存成功，节点属性回读确认 memberName 已写入。
  - 编译返回 `[]` 表示引擎的 `ValidateFunctionRef` 未报“无法解析/签名不兼容/非线程安全”错误（该类问题会作为编译错误返回）。但通过 ObjectToolset 读取图节点编辑器数据 `Node.OnMotionMatchingStateUpdated`（FAnimNodeFunctionRef）时 `className/functionName` 仍为 None；该字段可能是编译期瞬态 FoldProperty，读取结果不足以判断运行时绑定。尚需在 Details 面板或运行时日志确认回调确实被调用。
- **数据库迁移更新（第五轮）**：前一轮估算完整依赖闭包约 556 MB–1.09 GB 后暂缓；本轮改为只复制一个数据库的直接依赖子集：35 个文件、约 16.65 MB，并使数据库在 ProjectA 中成功加载（见 1.5）。主脚手架 `HyperMM_AnimBP_Scaffold` 的 `Database` 仍为 None；新建的 UEFN 测试 AnimBP 已配置数据库。
- 通过强制 AssetRegistry 扫描 `/HyperRPGFramework`（`scan_paths_synchronous`）确认插件 Content 中还存在旧 ACF 资产：`Blueprints/Components/ACFMotionMatchingComponentBP`、`Blueprints/Data/E_TraversalActionType`、`S_TraversalCheckInputs/Result`、`S_TraversalChooserInputs/Outputs` 等。它们被保留作参考，新 C++ 不依赖它们；完整 `/Game/FullSample/GASP` 资产仍未迁移，本轮只迁移了 1.5 所述最小子集。

### 1.5 最小 PoseSearch 样例与 UEFN 测试 AnimBP（第五轮）

- **最小资产子集**：从 `ACFSample/Content` 复制（不修改 ACFSample）到 `ProjectA/Content/FullSample/GASP/...`，共 **35 个 uasset、约 16.65 MB**，保持原 `/Game/FullSample/GASP/...` 路径：
  - `UEFN_Mannequin/Animations/MotionMatchingData/Databases/Dense/PSD_Dense_Stand_Run_Loops.uasset`（目标数据库）
  - `.../MotionMatchingData/Schemas/PSS_Default.uasset`、`.../MotionMatchingData/Normalization_Sets/PSN_Dense_All.uasset`
  - 18 个 `Run/` 相关动画序列（如 `M_Neutral_Run_Loop_*`、Run Shuffle/Transition）
  - `UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.uasset`（骨架，Skeleton）
  - 6 个 AnimModifier、3 个 Run Foley AnimNotify、FoleySide 枚举、AnimCurveCompressionSettings，以及 `PSD_SM_LocoLoops/PSD_SM_LocoTransitions`
- **加载验证**（Python commandlet，强制 AssetRegistry 扫描 `/Game`）：
  - `PSD_Dense_Stand_Run_Loops` 加载为 `PoseSearchDatabase`；`schema` 指向 `PSS_Default`，`normalization_set` 指向 `PSN_Dense_All`。
  - `M_Neutral_Run_Loop_B` 加载为 `AnimSequence`；`SK_UEFN_Mannequin` 加载为 `Skeleton`。
  - 存在缺失父类告警：`/Game/FullSample/GASP/Blueprints/AnimNotifies/BP_AnimNotify_FoleyEvent`（Run_L/R/Scuff_L 通知的父 BlueprintGeneratedClass）未复制，因此这些通知蓝图无法加载；核心 PoseSearch 数据库、Schema、动画、骨架仍加载成功。这是 Foley/通知侧的已知子集缺口，不影响搜索数据库加载验证，但可能影响动画通知/音效。
- **新建 UEFN 测试 AnimBP**：
  - 资产：`/Game/HyperAnimation/HyperMM_AnimBP_UEFN_Test`（`ProjectA/Content/HyperAnimation/HyperMM_AnimBP_UEFN_Test.uasset`）
  - 父类：`UHyperMotionMatchingAnimInstance`；目标骨架：`/Game/FullSample/GASP/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.SK_UEFN_Mannequin`
  - 经由 `AnimBlueprintFactory` 创建，初始 `compile_blueprint=True` 并保存。
  - 通过 MCP 写入与主脚手架相同的 `MotionMatching_0 → PoseSearchHistoryCollector_0 → OffsetRootBone_0 → Root_0` 图并设置样本节点参数。
  - `PoseSearchHistoryCollector_0` 的 `CollectedBones` 已写入样本骨架对应的 `foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis`；`tag=PoseHistory`，`PoseCount=2`、`SamplingInterval=0`、`CollectedCurves=[Phase]`、`RootBoneRecoveryTime=0.3`、`bGenerateTrajectory=false`。
  - MotionMatching 节点的 `Database` 属性已设为 `PSD_Dense_Stand_Run_Loops`；AnimInstance CDO 的 `FallbackDatabases` 也包含该数据库，供 C++ `Update_MotionMatching` 回调主动设置搜索数据库。
  - `updateFunction=Update_MotionMatching`、`onMotionMatchingStateUpdatedFunction=Update_MotionMatching_PostSelection` 的 FMemberReference 同样写入；`CompileBlueprint` 返回 `[]`，保存成功。
  - AnimInstance CDO 的 `TrajectoryGenerationData_Idle/Moving` 已按样本写入：Idle `rotateTowardsMovementSpeed=0, maxControllerYawRate=100`；Moving `rotateTowardsMovementSpeed=0, maxControllerYawRate=0`；两者 `bendVelocityTowardsAcceleration=0`，两条 remapping curve 均禁用。主脚手架 CDO 的这两个字段也同步设置。
- **两个 AnimBP 的当前定位**：
  - `HyperMM_AnimBP_Scaffold`：UE4_Mannequin 骨架，无数据库、无 CollectedBones，保留为待适配目标骨架的通用脚手架。
  - `HyperMM_AnimBP_UEFN_Test`：UEFN 骨架，已有有效 PoseSearch 数据库与样本参数，是最接近可运行的最小 MotionMatching 测试实例；内部 BlendStack 仍为默认 `BlendStackInput_0 -> BlendStackResult_0`，尚无 Steering/OrientationWarping 管线。

### 1.6 首次运行时验证与 Trajectory pin 绑定（第六轮）

- **回调诊断日志**：为确认上一轮“FMemberReference 写入但编译器缓存显示 None”的回调是否真正生效，在 `UHyperMotionMatchingAnimInstance::Update_MotionMatching` 与 `Update_MotionMatching_PostSelection` 中加入 `#if !UE_BUILD_SHIPPING` 的 `UE_LOG(LogTemp, Display, ...)`，每个进程最多记录 5 次，避免刷屏。Editor/Game Target 均在加入日志后重新构建成功。
- **UEFN 预览资产补充**：又复制了 UEFN 的 `SKM_UEFN_Mannequin`、Physics、材质 `M_UEFN_Mannequin` 与两张贴图。`ProjectA/Content/FullSample` 当前共 **40 个 uasset、约 22.48 MB**（初始数据库直接依赖 35 个 / 16.65 MB + 这 5 个预览资源）。
- **运行时测试关卡**：
  - `/Game/HyperAnimation/MMRuntimeTest`：`SkeletalMeshActor`，UEFN 网格 + `HyperMM_AnimBP_UEFN_Test_C`。
  - `/Game/HyperAnimation/MMRuntimeTest_Character`：`AHyperCharacter` + 方块地板，角色的骨骼网格设为 UEFN 网格，AnimClass 设为 `HyperMM_AnimBP_UEFN_Test_C`。通过 Python commandlet 确认该角色的 CMC 是 `HyperCharacterMovementComponent`。
- **首次 `-game -nullrhi`（`MMRuntimeTest`）**：日志出现 5 次 `HyperMM: Update_MotionMatching callback called, databases=1`，并出现 `PostSelection callback called, valid=true selected=PSD_Dense_Stand_Run_Loops`。这证明 C++ 回调 FMemberReference 实际在运行时被调用了，数据库也被 C++ `SetDatabasesToSearch` 设置并选中。由于该 Actor 的 `CharacterOwner`/`MovementComp` 为空，`NativeThreadSafeUpdateAnimation` 提前返回，没有生成 `Trajectory`；PoseSearch 随之记录 “PoseHistory has no trajectory” 告警。
- **Trajectory pin 修复**：通过 AnimGraph DSL 把 `PoseSearchHistoryCollector_0` 的 `TransformTrajectory` 输入 pin 绑定为 `(`PropertyAccess|Trajectory`)`（指向 C++ `UHyperMotionMatchingAnimInstance::Trajectory`）。Write 接受该绑定，canonical DSL 回读包含 `:``TransformTrajectory`` (`PropertyAccess|Trajectory`)`，`CompileBlueprint` 返回 `[]` 并保存。
- **第二次 `-game -nullrhi`（`MMRuntimeTest_Character`，真实 ACF Character）**：日志再次出现 `Update_MotionMatching callback called, databases=1` 与 `PostSelection ... valid=true selected=PSD_Dense_Stand_Run_Loops`。与第一次相比，**“has no trajectory” 告警数量为 0**，说明绑定到 `Trajectory` 属性的轨迹能够在 CharacterOwner/CMC 存在时由 C++ `Update_Trajectory` 生成并送入 PoseHistory。
  - 仍有 `LogPoseSearch` 的 AsyncBuildIndex 过渡期告警；以及两个 **可选复制的状态机数据库** `PSD_SM_LocoLoops` / `PSD_SM_LocoTransitions` 的 “BuildIndex failed because of invalid Schema” 错误。主数据库 `PSD_Dense_Stand_Run_Loops` 的搜索正常选中。
  - ACF CMC 在一个 bare-spawn 的 `HyperCharacter` 上触发了 handled ensure：`ARSStatisticsComponent.cpp:40 AddAttributeSetModifier ← UHyperCharacterMovementComponent::HandleStateChanged ← UpdateLocomotion`。该 ensure 来自测试角色未经过完整 ACF 初始化（缺少 statistics/attribute set 初始化），不是动画代码的断言；`-game` 进程继续运行约 38 秒后被手动结束。
- **组件运行时验证尚未覆盖**（第六轮时状态）：尝试用 Python 给测试角色添加 `UHyperMotionMatchingComponent`，但 `AHyperCharacter` 的 Python 包装没有 `add_component_by_class`（AttributeError），因此第六轮没有在测试关卡中运行该组件。第七轮已通过 `SubobjectDataSubsystem` 添加成功并完成 BeginPlay/Tick 运行时验证，见 1.7；Traversal/网络仍未覆盖。

### 1.7 组件运行时验证（第七轮）

- **添加组件**：通过 Python commandlet 加载 `/Game/HyperAnimation/MMRuntimeTest_Character`，用 `unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)` 的 `k2_gather_subobject_data_for_instance(actor)` 获取子对象句柄，再用 `AddNewSubobjectParams`（parent_handle=首个句柄、new_class=`HyperMotionMatchingComponent`，无 BlueprintContext）调用 `add_new_subobject`。返回有效句柄且 `actor.get_component_by_class(HyperMotionMatchingComponent)` 返回 `/Game/HyperAnimation/MMRuntimeTest_Character...HyperCharacter_0.HyperMotionMatching`；测试关卡已保存。
- **诊断日志**：为 `UHyperMotionMatchingComponent::BeginPlay` 与 `TickComponent` 增加 `#if !UE_BUILD_SHIPPING` 的限次日志（BeginPlay 一次；Tick 前 3 次），记录 owner、CMC、Mesh、Gait、Velocity。Editor Target 重编 4 actions / 10.37 秒；Game Target 重链 3 actions / 73.01 秒，均成功。
- **第三次 `-game -nullrhi`（`MMRuntimeTest_Character`，已含组件）**：
  - 出现 `HyperMM: Component BeginPlay owner=HyperCharacter_0 CMC=CharMoveComp Mesh=CharacterMesh0`，证明组件在运行时完成引用缓存（ACF Character + ACF CMC + Mesh）。
  - 出现 3 次 `HyperMM: Component Tick owner=HyperCharacter_0 gait=0 velocity=...`，证明 C++ 组件 Tick 真正运行，且 SyncACFData/UpdateMovement_PreCMC 路径被走到。
  - AnimInstance 回调日志仍出现 `valid=true selected=PSD_Dense_Stand_Run_Loops`；`has no trajectory` 告警计数仍为 0。
  - 同一 ACF `ARSStatisticsComponent.cpp:40` handled ensure 仍出现（bare-spawn 的测试角色缺少 statistics 初始化）；没有 Fatal error / Unhandled exception，进程运行至约 36 秒后由测试脚本主动终止。
- **仍未运行时覆盖**：Traversal 的检测/执行/网络 RPC、RepNotify、MotionWarping 窗口与 Montage 流程；测试角色未被玩家控制器控制，也未构造可控的 falling/traversal 场景。ACF Linked Anim Layers、内部 BlendStack Steering/OrientationWarping 也仍未完成。

## 2. 架构恢复结果

- `AHyperCharacter` 已恢复为 `public ACharacter`（不再是 `AGASPCharacter`）。
- `UHyperCharacterMovementComponent` 保持 `UCharacterMovementComponent` 派生。
- 已从当前 `HyperRPGFramework/Source` 移除 `HyperMoverComponent.h/.cpp`，并从所有 Build.cs 清除 GASP/Mover/NetworkPrediction 依赖；`HyperBossAIFramework.Build.cs` 的遗留 `GASP` 依赖也已移除。
- `ProjectA.uproject` 已移除 GASP 插件启用项；`HyperRPGFramework.uplugin` 已移除 GASP 插件依赖，描述改为 ACF 4.3.5 原生架构。
- `ProjectA/Plugins/GASP-Refactored-2.0` 已移出工程。
- `Binaries`、`Intermediate` 已清理，然后进行全新构建。
- 保留：此前为 ACF 改名资产生成的 CoreRedirects、ACF GameplayTag DataTable 合并配置（它们不是 GASP 依赖）。

## 3. 实现方案要点

### 3.1 继承与命名

```
AHyperCharacter : ACharacter                         (ACF 原生，已恢复)
UHyperCharacterMovementComponent : UCharacterMovementComponent
UHyperMotionMatchingComponent : UActorComponent      (新增)
UHyperAnimInstance : UAnimInstance                   (原 UACFAnimInstance，保持)
UHyperMotionMatchingAnimInstance : UHyperAnimInstance (新增 MM 动画实例)
```

- `UHyperMotionMatchingComponent` 不继承 `UGASPMoverComponent`。
- `UHyperMotionMatchingAnimInstance` 继承现有 ACF 原生 `UHyperAnimInstance`，不继承 GASP AnimInstance，保留父类的 Moveset/Overlay/Rider/Climbing/IK 与线程安全更新基础。
- 两个新类可在 Blueprint 中作为组件/ AnimInstance 父类使用。

### 3.2 组件

- 构造函数：`TickGroup=TG_DuringPhysics`、`EndTickGroup=TG_PrePhysics`、`bCanEverTick=true`、`bStartWithTickEnabled=true`、`bAllowTickOnDedicatedServer=true`、`bAutoActivate=false`、`SetIsReplicatedByDefault(true)`，与样本 CDO 对齐。
- BeginPlay：`UpdateReferences`，绑定 `ACharacter::LandedDelegate`；仅 `ROLE_SimulatedProxy` 绑定 `ACharacter::OnCharacterMovementUpdated`。
- Tick：`SyncACFData` → `UpdateMovement_PreCMC`；本地控制角色 Falling 时尝试 Traversal。SimulatedProxy 不做服务器 RPC。
- 网络：`TraversalResult` 使用 `ReplicatedUsing=OnRep_TraversalResult`；`CharacterInputState` 复制；`Traversal_Server` 和 `UpdateInputState_Server` 为 `UFUNCTION(Server, Reliable)`。
- 与 ACF 的边界：默认 `bApplyCalculatedMovementToCMC=false`、`bApplyRotationSettingsToCMC=false`，不抢占 ACF 原生 CMC 的 Walk/Run/Sprint/Gait/Rotation/Stance/SavedMove 机制；样本的速度/摩擦/加速计算仍保留为 C++ 方法，并可通过配置开关写回 CMC。
- 27 个样本 Function 均有对应 C++ 实现或 C++ 对应方法：`UpdateReferences`、`CanSprint`、`HasMovementInputVector`、`GetDesiredGait`、四个速度/加速度/摩擦计算、`UpdateMovement_PreCMC`、`UpdateRotation_PreCMC`、`GetMovementInputScaleValue`、`SyncACFData`、`CalculateObstacleHeight`、`GetTraversalCheckInputs`、`TryTraversalAction`、`PerformTraversalAction`、`OnTraversalStart/End`、`UpdateWarpTargets`、`SelectActionType`、`SelectActionTypeAndMontages`、`GenericTryTraversal`、`HandleLanded/HandleJumped/HandleWalkingOffLedge/PlayAudioEvent`、`UpdatedMovementSimulated` 等。
- 样本默认值已保留：`WalkSpeeds=(200,180,150)`、`RunSpeeds=(500,350,300)`、`SprintSpeeds=(700,700,700)`、`CrouchSpeeds=(225,200,180)`、`AnalogWalkRunThreshold=0.7`、`IgnoreCorrectionsDelay=0.2`、`TraversalHeightTreshaold=30`、`MaxMantleHeight=275` 等。
- 可选 Chooser：`TraversalAnimationsChooserTable` 使用 `FHyperTraversalChooserInputs/Outputs` 作为 C++ 结构参数；没有 Chooser 时回退到 `FallbackTraversalMontages`（由 `EHyperMMTraversalActionType` 映射到 Montage 集合）。
- 可选音效：`JumpSound`、`LandSound`；不再依赖样本 `DABP_FoleyAudioBank_C` 类型。

### 3.3 AnimInstance

- `UHyperMotionMatchingAnimInstance` 继承 `UHyperAnimInstance`，在 `NativeThreadSafeUpdateAnimation` 中先执行父类 ACF 更新，再更新 MM 数据。
- 数据：`MovementMode`、`RotationMode`、`MovementState`、`Gait`、`Stance` 及 LastFrame；`CharacterTransform`、`RootTransform`、`AccelerationVector`、`Velocity`、`Speed2D`、`VelocityAcceleration`、`LastNonZeroVelocity`、`HasVelocity/HasAcceleration`；`Trajectory`、`TrajectoryCollision`、`Trj_Past/Current/FutureVelocity`、`PreviousDesiredControllerYaw`；`CurrentSelectedDatabase`、`CurrentDatabaseTags`、`SearchCost` 等。
- 复用 ACF 已有数据（`Speed`、`WorldSpeed`、`OwnerRotation`、`ControlRotation`、`YawOffset`、`bIsInAir` 等）避免重算速度和旋转。
- `Update_Trajectory` 使用 UE5.9 原生 `UPoseSearchTrajectoryLibrary::PoseSearchGenerateTransformTrajectory` + `HandleTransformTrajectoryWorldCollisions` + `GetTransformTrajectoryVelocity`。
- `Update_MotionMatching` / `Update_MotionMatching_PostSelection` 是供原生 MotionMatching 节点回调的 UFUNCTION：可通过 Dense/Sparse Chooser 或 `FallbackDatabases` 设置搜索数据库，并读取 `SelectedDatabase`、`GetDatabaseTags`。
- 已实现/近似实现的方法：`IsMoving`、`IsStarting`、`IsPivoting`、`ShouldTurnInPlace`、`ShouldSpinTransition`、`JustTraversed`、`JustLanded_Light/Heavy`、`PlayLand`、`PlayMovingLand`、`EnableSteering`、`Enable_AO`、`Get_AOValue`、`Get_AO_Yaw`、`FromRotatorToAimOffset`、`CalculateRelativeAccelerationAmount`、`Get_LeanAmount`、`Get_TrajectoryTurnAngle`、`Get_LandVelocity`、`Get_DesiredFacing`、`Get_MMBlendTime`、`Get_MMInterruptMode`、`Get_MMNotifyRecencyTimeOut`、`Get_MovementDirectionThresholds`、`Get_StrafeYawRotationOffset`、`GetMountControlRot`、`Get/SInteractionTransform`、`Get_FootPlacement*Settings`、`Get_OffsetRoot*`、`Get_OrientationWarpingWarpingSpace`、`Update_EssentialValues`、`Update_States`、`Update_Trajectory`、`Update_MovementDirection`、`Update_TargetRotation`、`Update_CVarDrivenVariables`、`Update_Logic` 等。
- 18 个 Anim Layer 函数（`Moveset*`、`HandsIK`、`FeetIK`、`Overlay*`、`RidingState`、`LeaningAdditive` 等）保留给 ACF/AnimGraph；12 个 StateMachine/BlendStack 原生回调按迁移表暂不迁移，避免猜测导出资料不完整的 Transition。

### 3.4 UE5.9 适配差异

- `UPoseSearchTrajectoryLibrary` 在 UE5.9 的生成函数签名含额外的 `OutTrajectory` 参数；已按 UE5.9 头文件实现。
- `UPoseSearchLibrary::GetDatabaseTags` 在 UE5.9 返回 `TArray<FName>`，不是 `FGameplayTagContainer`；因此 `CurrentDatabaseTags` 属性和实现改为 `TArray<FName>`。迁移表中的类型说明需以本节为准。
- 为避开父类已有的 `float Acceleration` 字段，样本的向量 `Acceleration_0` 在新类中命名为 `AccelerationVector`；`AccelerationAmount` 保留为样本名称。
- 轨迹生成/碰撞 API 使用会触发 UE5.9 `C4996` experimental 警告（非本项目引入），但仍可编译；后续如 API 稳定需重新核对。

## 4. 已验证结果

以下构建均由 `ProjectA\BuildProjectA.cmd`（UE5.9 AutoSDK）执行：

1. **ACF 原生基线**（恢复 Source、移除 GASP/Mover 后）  
   `ProjectAEditor Win64 Development`：`Result: Succeeded`，784/784 actions。  
   证明恢复后的 ACF Character/CMC/AnimInstance 体系可在 UE5.9 编译。
2. **加入新类后的 Editor Target**  
   首次 UHT 报 `UFUNCTION` 参数使用 `TObjectPtr`，已移除该 UFUNCTION 标记并修复签名、API 适配；后续 `ProjectAEditor Win64 Development`：`Result: Succeeded`。
3. **Game Target**  
   `ProjectA Win64 Development`：`Result: Succeeded`，554/554 actions，输出 `ProjectA/Binaries/Win64/ProjectA.exe`。
4. 最后修改（移除线程安全更新中的组件查找、将 Foley Tag 从静态初始化改为按需获取）后再次执行 Editor Target：`Result: Succeeded`（5 actions：重新编译两个新 cpp、链接 HyperCharacterController、写 target metadata）。
5. **UE Python 反射验证**：上述 5 个类均 `FOUND`，CDO 可取得；验证脚本退出码 0（仅 Python 对私有/未暴露属性 `b_replicates/get_super_class` 的读取失败，不是构建/类加载错误）。
6. **AnimBP 脚手架与轻量动画图验证**：`AnimBlueprintFactory` 创建成功，父类核对正确，`get_animation_graphs()==['AnimGraph']`，生成类/CDO 可加载；初始资产曾用 `compile_blueprint==True` 验证。之后经 MCP DSL 迭代到 `MotionMatching → PoseSearchHistoryCollector → OffsetRootBone → Root`，`CompileBlueprint` 返回空错误列表，`SaveAsset` 成功，Read 回读图结构一致；`PoseSearchHistoryCollector_0.tag == PoseHistory`。又通过 ObjectToolset 写入两个回调的 FMemberReference、OffsetRootBone 参数、PoseHistory 参数后再次编译成功（返回 `[]`）并保存；`updateFunction`/`onMotionMatchingStateUpdatedFunction` 的 memberName 可读回且编译未报错，但 `Node.OnMotionMatchingStateUpdated` 仍为 None（待 Details/运行时确认）。
7. **最小 PoseSearch 子集与 UEFN 测试 AnimBP 验证**：复制 35 个文件（16.65 MB）后，`PSD_Dense_Stand_Run_Loops` 能加载为 `PoseSearchDatabase`（Schema/Normalization Set 已解析），`M_Neutral_Run_Loop_B` 能加载为 `AnimSequence`，`SK_UEFN_Mannequin` 能加载为 `Skeleton`。新建的 `HyperMM_AnimBP_UEFN_Test` 以 UEFN 骨架编译成功；写入图、Database、`CollectedBones`、FallbackDatabases、轨迹默认值及回调后再次 `CompileBlueprint` 返回 `[]` 并保存。存在 Foley AnimNotify 父类未复制的加载告警（详见 1.5）。
8. **首次运行时（headless `-game -nullrhi`）验证**：两个测试关卡运行日志均显示 C++ `Update_MotionMatching` / `Update_MotionMatching_PostSelection` 回调被调用，且 `PostSelection` 返回 `valid=true selected=PSD_Dense_Stand_Run_Loops`。给 `PoseSearchHistoryCollector.TransformTrajectory` 绑定 `PropertyAccess|Trajectory` 后，使用 ACF `HyperCharacter` 的第二次运行中 “has no trajectory” 告警为 0。未发生 fatal error/unhandled exception；存在一条 ACF statistics 初始化 related handled ensure（见 1.6）和两个可选状态机数据库的 invalid schema 错误。
9. **含 `UHyperMotionMatchingComponent` 的第三次 headless 运行时验证**：通过 `SubobjectDataSubsystem` 把组件添加到 `MMRuntimeTest_Character` 的 ACF Character 实例；日志确认 `Component BeginPlay` 解析到 owner=`HyperCharacter_0`、CMC=`CharMoveComp`、Mesh=`CharacterMesh0`，并有 3 次 `Component Tick` 记录；AnimInstance 回调仍有效、无 trajectory 告警。详见 1.7。

### 最终构建状态

- **第七轮（加入组件诊断日志后）Editor Target**：`ProjectAEditor Win64 Development` → `Result: Succeeded`，10.37 秒，4 actions（重新编译 HyperMotionMatchingComponent.cpp、链接 HyperCharacterController、写 metadata）。
- **第七轮（加入组件诊断日志后）Game Target**：`ProjectA Win64 Development` → `Result: Succeeded`，73.01 秒，3 actions（重新编译 HyperMotionMatchingComponent.cpp、链接 ProjectA.exe、写 metadata）。
- 唯一需要注意的编译告警是 UE5.9 将 `UPoseSearchTrajectoryLibrary::HandleTransformTrajectoryWorldCollisions` 标记为 experimental（C4996），不是错误。

## 5. 未完成 / 与原始蓝图的差异（必须如实知悉）

1. **最小 MotionMatching 测试 AnimBP 与 `UHyperMotionMatchingComponent` 已完成 headless 运行时验证，但内部图仍不完整，也未做完整 PIE**。`HyperMM_AnimBP_UEFN_Test`（UEFN 骨架）已有有效 `PSD_Dense_Stand_Run_Loops`、FallbackDatabases、样本骨骼历史采集、轨迹 pin 绑定与 Idle/Moving 轨迹默认值；`-game` 日志证明 `Update_MotionMatching` / `Update_MotionMatching_PostSelection` 回调被调用并选出数据库，且 `UHyperMotionMatchingComponent` 的 BeginPlay 与 Tick 已实际执行。主脚手架 `HyperMM_AnimBP_Scaffold`（UE4 骨架）仍无数据库、CollectedBones 与轨迹 pin 绑定。两个 AnimBP 的内部 BlendStack 仍是默认 Input→Result，缺少样本的 Steering/OrientationWarping/ResetRoot 管线；StateMachine、IK、ACF Linked Anim Layers 也未配置；组件的 Traversal/网络行为未测试。
2. **Traversal 检测是 C++ 近似实现，不是逐节点移植**。ACF 4.3.5 插件源码中不存在样本引用的 `LevelBlock_Traversable.GetLedgeTransforms` 和 `ACF_VaultFunctionLibrary_BP` C++ 类型；当前 C++ 使用自身的前方扫描/顶部探测/后缘与落地检测。因此 `TryTraversalAction`、`GenericTryTraversal` 的几何行为需要对照 ACFSample 逐场景验证；`ACF_VaultComponent` 仅作为可选缓存引用，不再提供样本 Vault 函数库的完整语义。
3. **`UpdateWarpTargets` 简化**：已设置 FrontLedge/BackLedge/BackFloor 的位置与旋转，但未实现样本中依赖 Montage `GetMotionWarpingWindowsForWarpTargetFromAnimation`、`Distance_From_Ledge` 曲线与窗口存在性判断的部分；BackFloor 的动画距离偏移未复现。
4. **资产相关逻辑缺口**：
   - `Get_StrafeYawRotationOffset` 直接返回 0；样本引用的 `StrafeOffsetCurveContainer` 资产在 ProjectA 中不存在。
   - `Update_CVarDrivenVariables` 当前为空操作（只把相关配置保留为 UPROPERTY）；样本中的 CVar 驱动逻辑未迁移。
   - `GetMountControlRot` 近似返回 `ControlRotation`，未接 ACF Mount/Rider 真实控制旋转。
   - `Get_FootPlacementPlantSettings` / `Get_FootPlacementInterpolationSettings` 固定返回 Default 配置；未按数据库 Stops 标签切换 Stops 配置。
   - Foley 由可选 `USoundBase` 替代；完整 FoleyAudioBank 事件、音量曲线未迁移。
   - 样本 `S_TraversalChooserInputs/Outputs` 是 UserDefinedStruct；新的 Chooser 使用 C++ 的 `FHyperTraversalChooserInputs/Outputs`，已有样本 Chooser 资产（不在 ProjectA）不能直接按原类型使用，需要重新绑定/重建。无 Chooser 时可使用 `FallbackTraversalMontages`。
   - 最小 PoseSearch 子集和样本 TrajectoryGenerationData 默认值已迁移（见 1.5）；但只复制了一个数据库的直接依赖，Foley AnimNotify 的父类等未复制而产生加载告警。BlendProfile、完整 Chooser、Montage 资产、Linked Anim Layers 资产仍未迁移。
5. **变量/函数的迁移分类是设计归宿，不代表全部逐行等价**：`MigrationMap` 中“C++ 完整迁移”的设计目标已大部分落实为同类方法，但其中 `Get_DesiredFacing`、目标旋转、AimOffset、Landing、MovementDirection 等是基于 GASP 1.12 与样本 DSL 的近似实现；需要运行时调试对齐。
6. **18 个 Anim Layer 函数与 12 个 StateMachine/BlendStack 回调未迁移**（按迁移表保留在 AnimGraph / ACF 原生层）；两个 AnimBP 目前均是 `MotionMatching → PoseHistory → OffsetRootBone → Root` 的轻量链（含 Update/PostSelection 回调引用），尚未配置这些层。
7. **运行时验证范围有限**：已完成 Editor/Game 编译、UE Python 类反射验证、AnimBP 编译、最小 PoseSearch 数据库加载，以及三个 headless `-game` 运行（证明 AnimInstance 回调、数据库选择、轨迹 pin 绑定、组件 BeginPlay/Tick 有效）。尚未做交互式 PIE，未测试 Walk/Run/Sprint、Strafe/Aim、Traversal、MotionWarping、MotionMatching 数据库切换、网络 Standalone/Listen Server/Client、ACF Linked Anim Layers；组件 Traversal/网络尚未运行时覆盖。运行时仍有一条 handled ensure（ACF statistics 初始化，见 1.6）和两个可选状态机数据库 invalid schema 错误，需要在正式验收前清理。
8. **线程安全风险需复测**：新 AnimInstance 的 `NativeThreadSafeUpdateAnimation` 读取缓存/父类字段并调用 PoseSearch/Curve API；已移除动画线程内 `FindComponentByClass` 查找，但仍需在 UE 的动画线程校验/Defender 下验证。`MotionComp` 只在 GameThread 的初始化/BeginPlay 中缓存。

## 6. 建议的下一步（按优先级）

1. 继续用已包含 `UHyperMotionMatchingComponent` 的 `/Game/HyperAnimation/MMRuntimeTest_Character` 做受控输入/网络测试：先补齐测试角色 ACF 初始化以消除 statistics ensure，再验证 Traversal 检测/RPC/RepNotify、MotionWarping 与 Montage；`HyperMM_AnimBP_UEFN_Test` 已通过 headless 回调/数据库/轨迹验证。
2. 清理两个可选状态机数据库的 invalid schema 错误、补齐/移除缺失的 Foley AnimNotify 父类；继续配置 MotionMatching 内部 BlendStack（Steering/OrientationWarping），再接入 ACF 原生 Linked Anim Layers 与 IK。主脚手架 `HyperMM_AnimBP_Scaffold` 仍需要按目标角色骨架适配数据库与轨迹 pin 绑定。
3. 用 PIE 对比样本：先验证 Gait/Speed/AnimInstance 状态，再验证 Traversal 几何与 Montage 播放，最后验证 MotionWarping 曲线窗口与后缘/后地面偏移。
4. 如要还原 LevelBlock/Vault 行为，为 ProjectA 实现/移植对应的 C++ 接口或资产类型；当前不得把 ACFSample 专有 Blueprint 类型作为运行时依赖。
5. 完成剩余 StateMachine/BlendStack 语义与动画资产迁移后，再更新 MigrationMap 的“暂不迁移”项。
6. 全量验证 Editor/Game 构建和 PIE 后，更新本报告中的验证章节。
