# Hyper Animation System 审查报告（阶段一）

日期：2026-12-24  
目标工程：`F:\Projects\UnrealEngine5\ProjectA`  
本次目标：基于 ACF 原生架构，新建/扩展 Hyper Animation System C++ 实现，**不使用 GASP Mover 2.0**。

## 1. 当前 ProjectA 工程结构

- EngineAssociation：`5.9`；项目模块：`ProjectA`（Game/Editor Target 均使用 UE5.9 和 `WindowsCompiler.VisualStudio2022`）。
- 当前 ProjectA.uproject 启用插件：`ModelingToolsEditorMode`、`Kimodo`、`AnimGenOffline`、`HyperRPGFramework`、`GASP`。
- 主要插件：`ProjectA/Plugins/HyperRPGFramework`，源码目录共 49 个模块（ACF 4.3.5 机械重命名版 + `HyperBossAIFramework`）。
- HyperRPGFramework 当前 uplugin 仍包含 `GASP` 插件依赖；Plugin Content 已复制到 `/HyperRPGFramework/`。
- 当前 ProjectA 的 ACF 标签表已在项目 `Config/DefaultGameplayTags.ini` 中接入（15 个 DataTable 标签表）；这是之前迁移留下的修复，应保留。
- 关键参考目录：
  - ACF Sample 蓝图导出：`ACFSample/Docs/ACFMotionMatchingComponentBP`、`ACFSample/Docs/ACF_MMTemplate_ABP`。
  - GASP 1.12 源码参考：`ACFTestV41/Plugins/GASP-Refactored-1.12`（只读参考，不迁移为运行时依赖）。
  - 旧方案源码备份：`_backup/HyperRPGFramework_Source_pre_gasp2`（ACF 原生 Character/CMC/AnimInstance 状态）。

## 2. HyperRPGFramework 当前状态与旧 GASP 2.0 遗留（必须先隔离/恢复）

当前源码不是 ACF 原生状态，而是上一阶段“GASP 2.0 Mover 结合方案”的中间结果。审计确认的遗留如下：

| 位置 | 当前状态 | 影响 |
|---|---|---|
| `HyperCombatFramework/Public/Actors/HyperCharacter.h` | `AHyperCharacter : public AGASPCharacter`（备份为 `ACharacter`） | ACF Character 不再是 ACharacter，违反映新要求 |
| `HyperCharacterController/Public/Components/HyperMoverComponent.h/.cpp` | 新增 `UHyperMoverComponent : UGASPMoverComponent` | GASP Mover 2.0 兼容层 |
| `HyperCharacterController/Build.cs` | 依赖 `GASP`、`Mover`、`NetworkPrediction` | 不应保留的运行时依赖 |
| `HyperCombatFramework/Build.cs` | 依赖 `GASP`，并加入 `Mover` | 必须恢复 |
| `HyperActionsSystem/AIFramework/ComboGraph/InventorySystem/SpellActions/StatusEffectSystem` 等 Build.cs | 增加 `GASP` 依赖 | 必须恢复 |
| `HyperRPGFramework.uplugin` | 插件依赖包含 `GASP` | 必须移除 |
| `ProjectA.uproject` | 启用 `GASP` | 必须移除 |
| `HyperCharacter.cpp` | Glider/Ragdoll/Input/Crouch 改为 GASP 调用；新增 GASP* 输入函数 | 需恢复 ACF 原生行为，保留 ACF 原生 CMC |
| `HyperStatusEffectSystem`、`HyperInventorySystem`、`HyperEffectsManagerComponent` 等 | 多处从 `ACharacter*` 改为 `AGASPCharacter*` | 需要恢复为 ACF `ACharacter`/`AHyperCharacter` |
| `HyperCharacterController/HyperMoverComponent` | 新增文件 | 将在确认引用关系后移除或归档，不直接删除 |

审计扫描显示当前有 9 个模块的 Build.cs 直接依赖 GASP/Mover/NetworkPrediction，大量 ACF 代码引用 `AGASPCharacter`；这些引用必须纳入恢复清单，而不是继续沿旧方案开发。

## 3. ACF 原生类继承关系（以备份和当前源码交叉确认）

| 类 | 原生父类 | 说明 |
|---|---|---|
| `AHyperCharacter`（备份 `_backup/HyperRPGFramework_Source_pre_gasp2`） | `ACharacter` | ACF Character，包含 Actions/Statistics/Collision/Equipment/Effects/Damage/Ragdoll 等组件 |
| `UHyperCharacterMovementComponent` | `UCharacterMovementComponent` | ACF CMC，包含 LocomotionStates、Sprint/Jog/Walk、RotationMode、Aim、Climbing 集成、SavedMove/NetworkMoveData 相关逻辑 |
| `UHyperAnimInstance` | `UAnimInstance` | **关键发现**：ACF 4.3.5 机械重命名后原生动画实例已经叫 `UHyperAnimInstance`（原 ACFAnimInstance），带有 Moveset/Overlay/Rider/Climbing layers、`NativeThreadSafeUpdateAnimation` 和数据更新函数 |
| `UHyperMotionMatchingComponent` | 不存在 | 目前无 ACF 原生 MM Component；需新建 |
| `UHyperMotionMatchingAnimInstance` | `UHyperAnimInstance` | 新建 MM 动画实例；继承现有 ACF 原生 UHyperAnimInstance（原 UACFAnimInstance） |
| `UHyperVaultComponent` | `UBoxComponent` | ACF 原生 Vault 组件；插件源码无 `ACF Vault Function Library` 同名 C++ 类 |

### 3.1 命名澄清与结论（用户已确认）

用户澄清：`UACFAnimInstance` 在 ProjectA 历史迁移中已被重命名为 `UHyperAnimInstance`，所以前次任务中的“新建 UHyperAnimInstance（继承 ACF 原生 AnimInstance）”实际对应“新建类继承当前 `UHyperAnimInstance`”。因此本报告采用并由用户确认的方案是：

- **保持现有 `UHyperAnimInstance`（原 UACFAnimInstance）不变**，继续承担 ACF 原生 Moveset/Overlay/Rider/Climbing/IK/线程安全数据更新。
- **新建 `UHyperMotionMatchingAnimInstance : public UHyperAnimInstance`**，承载 ACF_MMTemplate_ABP 迁移逻辑。
- 原任务中的交付文件 `UHyperAnimInstance.h/.cpp` 对应为 `UHyperMotionMatchingAnimInstance.h/.cpp`；现有 `HyperAnimInstance.h/.cpp` 仍是 ACF 原生基类。
- 该方案不需要修改或重命名 ACF 核心动画类，也不破坏现有 ACF 资产引用。

## 4. Sample 蓝图的真实继承关系与功能范围

### 4.1 ACFMotionMatchingComponentBP

- 资产路径：`/Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP`
- 父类：`ActorComponent`
- 生成类：`ACFMotionMatchingComponentBP_C`
- 统计：28 个 Graph（EventGraph + 27 Function）、27 个 Function、17 个已实现事件 + 2 个未实现事件、31 个变量、822 节点、2528 Pin、942 连接。
- 主要职责：缓存 ACF Character/CMC/Mesh/Capsule/MotionWarping；读取 ACF 状态（Gait、TargetLocomotionState、Strafe、Aim、Sprint）；计算移动参数；Traversal 检测与 Chooser Montage 选择；Client/Server RPC 与 RepNotify Traversal；Motion Warping 目标更新；对 SimulatedProxy 使用 CharacterMovementUpdated 路径。
- EventBeginPlay：`UpdateReferences`、绑定 `LandedDelegate`、SimulatedProxy 绑定 `OnCharacterMovementUpdated`。
- EventTick：`SyncACFData` → `UpdateMovement_PreCMC` → Falling 时 `TryTraversalAction`；CDO Tick：`TG_DuringPhysics`、`EndTickGroup=TG_PrePhysics`、`bCanEverTick=true`、`bStartWithTickEnabled=true`、`bAllowTickOnDedicatedServer=true`、`bReplicates=true`、`bAutoActivate=false`。
- Traversal 核心：`TryTraversalAction`（264 节点）、`GenericTryTravesal`（64 节点）、`SelectActionType`（28 节点）、`Int_SelectActionTypeAndMontages`、`UpdateWarpTargets`（67 节点）、`PerformTraversalAction`、`Traversal_Server`/`Traversal_ServerImplementation`、`OnRep_TraversalResult`、`OnTraversalStart`/`OnTraversalEnd`；使用 `LevelBlock_Traversable.GetLedgeTransforms`、Chooser `CHT_TraversalAnims`、`PoseSearchLibrary.MotionMatch`、MotionWarping、`BPI_InteractionTransform`。
- 输入事件：`SetWantsWalk`、`Sprint`、`TriggerTraversal`、`StartTraversal`、`Aim`、`SetInput`、`UpdateInputState_Server`；网络：`Traversal_Server`、`UpdateInputState_Server`、`TraversalResult` RepNotify、`CharacterInputState` Replicated。
- 变量：31 个，详细见 `HyperAnimationSystem_MigrationMap.md`；其中 `StrafeSpeedMapCurve`、`FoleyAudioBank`、`ACF_VaultComponent_BP` 为样本资产引用，速度向量为 `WalkSpeeds (200,180,150)`、`RunSpeeds (500,350,300)`、`SprintSpeeds (700,700,700)`、`CrouchSpeeds (225,200,180)`。

### 4.2 ACF_MMTemplate_ABP

- 资产：`/Game/FullSample/GASP/Blueprints/ACF_MMTemplate_ABP`（由导出者标注 77 个函数图 + AnimGraph + GetDirectionFromAngle 无独立图）。
- 父类：文档确认属于 ACF 原生动画实例体系（`/Script/CharacterController.ACFAnimInstance` 引用），**不是** GASP AnimInstance。
- 统计：77 个函数（含 18 个 Anim Layer 函数）、70 个变量（含状态、Essential Values、Trajectory、IK、BlendStack、StateMachine、AimOffset、FootPlacement 配置等）。
- EventGraph：`BlueprintInitializeAnimation` 获取 CharacterOwner、查找 `ACFRiderComponent`、绑定 `OnRidingStateChanged`；`BlueprintUpdateAnimation` 检查 MotionComp 并在无效时 `SetReferences`；`PostEvaluateAnimation` 为空。
- 核心更新链：`SetReferences` → `Update_EssentialValues` → `Update_Trajectory` → `Update_States` → `Update_MotionMatching` → `Update_MotionMatching_PostSelection`；还有 `EnableSteering`、`IsMoving`、`IsStarting`、`Get_DesiredFacing`、`IsPivoting`、`ShouldTurnInPlace`、`ShouldSpinTransition`、`JustTraversed`、`JustLanded_Light/Heavy`、`Update_MovementDirection`、`Update_TargetRotation` 等辅助判定。
- Trajectory：`PoseSearchGenerateTrajectory(forCharacter)` + `HandleTrajectoryWorldCollisions` + `GetTrajectoryVelocity`（Past/Current/Future），输入来自 `TrajectoryGenerationData_Idle/Moving`。
- Motion Matching 节点：`AnimGraphNode_MotionMatching` 的 `Database` 初始 None；`updateFunction=Update_MotionMatching`，`onMotionMatchingStateUpdated=Update_MotionMatching_PostSelection`；数据库通过 Chooser `CHT_PoseSearchDatabases`（按 `UseDenseDB` 区分 Dense/Sparse）动态选择；搜索后读取 `GetMotionMatchingSearchResult` 和 `GetDatabaseTags`。
- AnimGraph：MotionMatching、BlendStack、StateMachine("State Controller")、OffsetRootBone、FootPlacement、LegIK、TwoBoneIK(hand_l)、BlendSpace（AimOffset/Lean）、BlendList/TwoWayBlend、ApplyMeshSpaceAdditive、DeadBlending、Inertialization、CachedPose、Slots、LinkedAnimLayers（Moveset/Overlay/Riding/IK），以及姿势历史采集节点。保留这些 UE 原生节点是必需的。
- ACF 原生层：Linked Anim Layers 接口资产（ACF_Moveset_ALI、ACF_Overlay_ALI、ACF_Riding_ALI、ACF_IK_ALI）与图层资产；需要保持 ACF Moveset/Overlay/Linked Layers 机制。
- 风险记录：文档无法完全确认某些 StateMachine Transition 的 Source/Target state、部分变量类型为空（被标成 None）、Foley 等样本资产只在 ACFSample 项目中存在；因此不能在 ProjectA 中盲目重建 StateMachine。

## 5. GASP 1.12 可借鉴清单（仅源码参考，不作运行时依赖）

已审查 `GASP-Refactored-1.12/Source/GASP`：

- `GASPAnimInstance`：`NativeInitializeAnimation`/`NativeBeginPlay`/`NativeThreadSafeUpdateAnimation`/`NativeUpdateAnimation` 的阶段拆分；`RefreshEssentialValues`、`RefreshTrajectory`、`RefreshMovementDirection`、`RefreshMatchingPostSelection`、`GetTrajectoryTurnAngle`、`GetDesiredFacing`、`GetAOValue`、`IsMoving/IsStarting/IsPivoting`、`NativeThreadSafeUpdateAnimation` 的缓存模式。
- `GASPCharacterMovementComponent`：`AllowedGait`/`Gait`、`RotationMode`、`Stance`、`GaitSettings`、`MovementSettings`、`RefreshGaitSettings`、`GetMaxAcceleration`/`GetMaxBrakingDeceleration` 的实现方式；用于理解“如何从 CMC 获取状态”的架构，**不复制其 Mover 替代**。
- `GASPCharacter`：输入状态与动画数据之间的数据流（只借鉴输入→状态的数据结构思路；ProjectA 保持 ACF Character/CMC）。
- Trajectory/TrajectoryGenerationData/`PoseSearchGenerateTransformTrajectory`、`HandleTransformTrajectoryWorldCollisions` 的调用模式，可在 ACF AnimInstance 中改为原生 PoseSearch API（UE5.9 API 已确认存在于 `PoseSearchTrajectoryLibrary.h`）。
- 线程安全层：把 GameThread 采集和 AnimationThread 计算分离；新代码遵循 UE5.9 的 `NativeThreadSafeUpdateAnimation` 模式，不引入 Mover/TrajectoryPredictor。

GASP 1.12 中与 ACF 重复/冲突、不借鉴的内容：GASPCharacterMovementComponent 作为主移动组件、GASPCharacter 的 CMC/Mover 输入状态、GASP 自己的 Traversal 组件/接口、GASP 的 Overlay/Pose 数据库选择、GASP 的 Mover/TrajectoryPredictor、GASP 的 Character/AnimInstance 基类。ProjectA 不能把这些作为运行时依赖。

## 6. 建议继承关系

```
AHyperCharacter : ACharacter                     (恢复 ACF 原生)
  └── UHyperCharacterMovementComponent : UCharacterMovementComponent   (保持)
  └── UHyperMotionMatchingComponent : UActorComponent                  (新增)
        └── 缓存 AHyperCharacter / UHyperCharacterMovementComponent
        └── 读取 ACF 状态、Traversal 检测、Chooser、MotionWarping
  └── UHyperAnimInstance : UAnimInstance        (现有 ACF 原生动画实例，原 UACFAnimInstance，保持)
        └── 复用 Moveset/Overlay/Linked Layers
  └── UHyperMotionMatchingAnimInstance : UHyperAnimInstance   (新增 MM 动画实例)
        └── Essential Values/Trajectory/Motion Matching 数据与回放回调
        └── 复用父类 Moveset/Overlay/Linked Layers
```

`UHyperMotionMatchingComponent` 不继承 `UGASPMoverComponent`，不包含 Mover 依赖；`UHyperMotionMatchingAnimInstance` 继承 `UHyperAnimInstance`，不继承 `UGASPAnimInstance`。

## 7. 函数迁移映射概览

- ACFMotionMatchingComponentBP：27 个函数全部有明确 C++ 归宿，详见 MigrationMap 第 1 节。
- ACF_MMTemplate_ABP：77 个函数全部有归宿；其中 18 个 Anim Layer 函数保留 ACF/AnimGraph，12 个状态机/BlendStack 原生回调暂不迁移，其余迁移到 `UHyperMotionMatchingAnimInstance`。
- 变量：组件 31 个、AnimBP 70 个，逐项映射见 MigrationMap 第 2-3 节。

## 8. 网络与 Tick 迁移方案

### 8.1 组件 Tick 与网络

- 保留样本 CDO 的 `PrimaryComponentTick.TickGroup = TG_DuringPhysics`、`EndTickGroup = TG_PrePhysics`、`bCanEverTick=true`、`bStartWithTickEnabled=true`、`bAllowTickOnDedicatedServer=true`、`bReplicates=true`、`bAutoActivate=false`。
- `BeginPlay`：UpdateReferences；绑定 ACharacter `LandedDelegate`；如 `GetLocalRole()==ROLE_SimulatedProxy`，绑定 `ACharacter::OnCharacterMovementUpdated` 到 `UpdatedMovementSimulated`。
- `TickComponent`：`SyncACFData` → `UpdateMovement_PreCMC` → Falling 时 `TryTraversalAction(默认输入, 无 Debug)`，行为顺序与样本 EventTick 一致。
- 保留 `GetLocalRole`/`HasAuthority` 分支：`Traversal_Server` 与 `UpdateInputState_Server` 采用 Server RPC；`TraversalResult` 使用 RepNotify；`CharacterInputState` 复制；`OnRep_TraversalResult` 只在客户端触发 `PerformTraversalAction`。不得把 RepNotify 改成普通属性同步。

### 8.2 AnimInstance Tick 与线程

- 保留 ACF 原生 `UHyperAnimInstance::NativeThreadSafeUpdateAnimation`；在 `UHyperMotionMatchingAnimInstance` 中扩展动画线程更新入口，新增数据先写入缓存字段，动画线程只读取缓存，不访问 UWorld/UObject 的非线程安全 API。
- 轨迹由 `UPoseSearchTrajectoryLibrary`（UE5.9）在动画更新阶段生成；碰撞处理按引擎 API 要求安排，避免在动画线程直接调用需要世界查询的代码。
- `NativeUpdateAnimation` 仅做 Game Thread 必需同步；GameThread/AnimThread 缓存分离，避免与 ACF 原字段重复。

## 9. AnimGraph 保留方案

保留以下原生节点与必要的 ACF 动画层：

- MotionMatching（Database 运行时由 C++ 设置；update/post-selection 回调指向 `UHyperMotionMatchingAnimInstance` 的 UFUNCTION）
- BlendStack、StateMachine（暂保留，不在 C++ 重新实现 UE 原生状态机）
- OffsetRootBone、FootPlacement、LegIK、TwoBoneIK、Steering/OrientationWarping（如样本使用）
- BlendSpace 播放器、AimOffset、ApplyMeshSpaceAdditive、DeadBlending、Inertialization
- CachedPose、Slot（DefaultSlot/UpperBody/LowerBody/UpperBody_Add）、PoseSearchHistoryCollector
- ACF Linked Anim Layers：Moveset / Overlay / Riding / IK
- 样本变量中的状态机/BlendStack 节点内部变量（如 BlendStackInputs、StateMachineState）暂保留在 AnimGraph；其余数据迁移到 C++，由 AnimGraph 通过 getter 读取。

## 10. 技术风险

1. **UHyperAnimInstance 命名澄清**：用户已确认现有 `UHyperAnimInstance` 是原 ACFAnimInstance；新 MM 类定名 `UHyperMotionMatchingAnimInstance : public UHyperAnimInstance`，已无命名冲突。
2. **旧 GASP 2.0 遗留**：ProjectA 当前有很多 `AGASPCharacter`/`UHyperMoverComponent` 引用，且 GASP2 插件仍启用；必须先恢复 ACF 原生架构，否则 ACF Character 与 Sample 迁移代码无法正确对接。
3. **Sample 资产依赖**：`/Game/FullSample/GASP/...` 的 Chooser、UserDefinedStruct/Enum、`LevelBlock_Traversable`、`ACF_VaultFunctionLibrary_BP` 等并不在 ProjectA 的插件源码中；C++ 会使用 ACF 原生 Vault/接口或软引用，缺少的资产需单独迁移/创建。
4. **Traversal 依赖差异**：ACF 4.3.5 当前源码有 `UHyperVaultComponent`，但没有 Sample 文档中的 `ACF_VaultFunctionLibrary_BP` 类；需要实现 C++ 检测逻辑或用软资产/接口桥接，并暴露可配置 Chooser/数据库引用。
5. **UE5.9 vs 样本 5.8.2 / GASP1.12**：PoseSearch/Chooser/MotionWarping API 需逐个核对 UE5.9 头文件；不能直接复制 5.8 蓝图 DSL 或 GASP1.12 的 UE5.7 代码。
6. **StateMachine 信息不完整**：导出报告明确部分 Transition Source/Target State 无法完全确认；保持 AnimGraph 状态机原样，避免猜测重建。
7. **线程安全**：ACF 现有 NativeThreadSafeUpdateAnimation 直接读取 owner/CMC；新增逻辑要避免在动画线程调用世界查询/对象创建等非线程安全操作，必要时拆 GameThread 预取。
8. **重复计算**：ACF 原生已计算 Direction/Speed/WMS/Acceleration 等；新组件与 AnimInstance 必须复用缓存，避免双写 CMC。

## 11. 编译与验证计划

- 恢复 ACF 原生 Character/CMC/AnimInstance 架构并移除 GASP 2.0 依赖后，先编译 `HyperRPGFramework` 全部 Runtime 模块。
- 编译 `ProjectAEditor Win64 Development` 与 `ProjectA Win64 Development`（使用 `ProjectA/BuildProjectA.cmd`，UE5.9 AutoSDK）。
- 启动 Unreal Editor，确认 ACF Character/CMC/AnimInstance/旧资产正常加载，C++ Component 可添加到 ACF Character，新 MM AnimBP 以 `UHyperMotionMatchingAnimInstance` 为父类。
- 编辑器人工验证：Walk/Run/Sprint、Strafe/Aim、停步/转身、落地/跳跃、Traversal Hurdle/Vault/Mantle、MotionWarping、MotionMatching 数据库切换、Linked Anim Layers、网络 Standalone/Listen Server/Client 角色表现。
- 需要自动化验证的部分：组件和 AnimInstance 状态在单帧/多帧下的数值一致性、RepNotify/RPC 在本地 listen server 的调用顺序、动画线程无 UObject 非法访问（Defender/PIE）。
- 未能在无 Sample 资产/无运行环境的阶段自动测试的功能，将在 ImplementationReport 中列为人工验证清单，不虚报通过。

## 12. 第二阶段输入

下一步先建立 `HyperAnimationSystem_MigrationMap.md`（本报告的配套文件），然后恢复 ACF 原生架构、创建 `UHyperMotionMatchingComponent`、新建 `UHyperMotionMatchingAnimInstance : public UHyperAnimInstance`，并通过 MCP/Python 创建轻量 AnimBP。

## 13. 实施阶段补充（第二轮，2026-12-24）

- 已通过 UE5.9 Python 命令台确认新增类和 CDO 在反射系统中存在，已完成 Editor/Game 构建。
- 已创建轻量 AnimBP 脚手架 `/Game/HyperAnimation/HyperMM_AnimBP_Scaffold`（父类 `UHyperMotionMatchingAnimInstance`，目标骨架 `UE4_Mannequin_Skeleton`）。通过 MCP `AnimBlueprintDslToolset` 写入 `MotionMatching → PoseSearchHistoryCollector(tag=PoseHistory) → OffsetRootBone → Root` 并保存；也已通过 ObjectToolset 写入 `updateFunction` / `onMotionMatchingStateUpdatedFunction` 的 FMemberReference 并编译通过，但编译后节点缓存的 `Node.OnMotionMatchingStateUpdated` 仍为 None，需在 Details 面板或运行时确认是否生效。MotionMatching 的 Database 仍为 None，内部 BlendStack 的 Steering/OrientationWarping、IK、Linked Anim Layers 等尚未配置。
- 通过 AssetRegistry 强制扫描确认：插件 Content 自带旧 `Blueprints/Components/ACFMotionMatchingComponentBP` 及 `E_TraversalActionType`、`S_TraversalCheckInputs/Result`、`S_TraversalChooserInputs/Outputs` 等 ACF 资产；它们保留作参考，新 C++ 不依赖。完整 `/Game/FullSample/GASP` 的 PoseSearch 数据库、Chooser、UEFN 动画蒙太奇等仍未迁移到 ProjectA。
- 因此，“Sample 资产完全不在 ProjectA”应细化为：完整 GASP 动画资产不在 ProjectA；ACF 自带的 MotionMatching Blueprint 与部分遍历数据结构存在。

## 14. 第五轮补充：最小 PoseSearch 子集与 UEFN 测试 AnimBP

- 已从 ACFSample 仅复制 `PSD_Dense_Stand_Run_Loops` 的**直接依赖子集**（35 个 uasset，约 16.65 MB，保持 `/Game/FullSample/GASP/...` 路径），不复制完整的约 1 GB 传递闭包。数据库、Schema `PSS_Default`、归一化集 `PSN_Dense_All`、18 个 Run 动画、UEFN 骨架及部分 AnimModifier/Notify 资产已进入 ProjectA。
- 已确认数据库在 ProjectA 中加载为 `PoseSearchDatabase`，动画加载为 `AnimSequence`，`SK_UEFN_Mannequin` 加载为 `Skeleton`；缺失的 `BP_AnimNotify_FoleyEvent` 父类产生加载告警，属于 Foley 通知的子集缺口。
- 新建 `/Game/HyperAnimation/HyperMM_AnimBP_UEFN_Test`（父类 `UHyperMotionMatchingAnimInstance`，目标骨架 UEFN）：写入相同的 `MotionMatching → PoseSearchHistoryCollector(tag=PoseHistory) → OffsetRootBone → Root` 轻量图，并配置 `Database=PSD_Dense_Stand_Run_Loops`、`FallbackDatabases`、样本的 6 根 `CollectedBones`、样本节点参数与 `TrajectoryGenerationData_Idle/Moving` 默认值。编译返回 `[]`，保存成功。
- 主脚手架 `/Game/HyperAnimation/HyperMM_AnimBP_Scaffold` 仍是 UE4_Mannequin 骨架且无数据库，供后续适配目标骨架；UEFN 测试 AnimBP 是最接近可运行的最小 MotionMatching 实例。但两个 AnimBP 的内部 BlendStack 仍为默认 Input→Result，未配置 Steering/OrientationWarping，也未做 PIE。

## 15. 第六轮补充：首次 headless 运行时验证

- 为 `UHyperMotionMatchingAnimInstance` 的两个 C++ 回调加入限次数（每进程 5 次）的 `UE_LOG` 诊断输出；Editor（4 actions）与 Game（3 actions / 250 秒）Target 均重新构建成功。
- 新建两个测试关卡 `/Game/HyperAnimation/MMRuntimeTest`（UEFN `SkeletalMeshActor`）与 `/Game/HyperAnimation/MMRuntimeTest_Character`（ACF `HyperCharacter` + 地板 + UEFN 网格 + 测试 AnimBP）。共补充 UEFN Mesh/Physics/Material/Textures 5 个资源后，`FullSample` 子集为 40 文件 / 约 22.48 MB。
- `-game -nullrhi` 运行日志证明：`Update_MotionMatching` 与 `Update_MotionMatching_PostSelection` 的确被运行时调用；`PostSelection` returned `valid=true selected=PSD_Dense_Stand_Run_Loops`。
- 首次用非 Character 的 SkeletalMeshActor 运行时出现 PoseHistory no-trajectory 告警（因为 AnimInstance 的 CharacterOwner/MovementComp 为空，`Update_Trajectory` 不执行）。随后通过 AnimGraph DSL 把 PoseSearchHistoryCollector 的 `TransformTrajectory` pin 绑定到 `PropertyAccess|Trajectory`，编译/保存。再用 ACF `HyperCharacter` 的 `-game` 运行：`has no trajectory` 告警计数为 0，证明 C++ 生成的 Trajectory 能进入 PoseHistory。
- 运行仍有：两个可选复制的状态机数据库 invalid schema 错误；bare-spawn ACF Character 的 ARSStatisticsComponent handled ensure（源于 CMC 的 AddAttributeSetModifier，测试角色缺少 ACF 初始化，不是动画断言）。`UHyperMotionMatchingComponent` 未成功加入测试角色（Python 无 `add_component_by_class`），其运行时行为仍未验证。

## 16. 第七轮补充：组件运行时验证

- 通过 `unreal.SubobjectDataSubsystem` 的 `k2_gather_subobject_data_for_instance` + `AddNewSubobjectParams` + `add_new_subobject` 成功将 `UHyperMotionMatchingComponent` 添加到 `MMRuntimeTest_Character` 的 `HyperCharacter` 实例并保存。
- 为组件 BeginPlay/Tick 添加受 `#if !UE_BUILD_SHIPPING` 保护、限次的诊断日志；Editor（10.37s）与 Game（73.01s）重编成功。
- 第三次 `-game -nullrhi` 运行日志确认：`HyperMM: Component BeginPlay owner=HyperCharacter_0 CMC=CharMoveComp Mesh=CharacterMesh0`，并出现 3 次 `Component Tick ... gait=0 velocity=...`；AnimInstance 回调继续被调用并选出数据库，无 trajectory 告警。
- 仍未运行时覆盖：组件 Traversal 检测/RPC/RepNotify、MotionWarping/Montage；测试角色没有玩家控制器，也不是受控 falling/traversal 场景。ACF statistics handled ensure 仍存在（测试角色缺少 ACF 初始化，非动画断言）。
