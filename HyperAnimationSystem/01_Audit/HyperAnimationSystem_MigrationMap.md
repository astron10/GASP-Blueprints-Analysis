# Hyper Animation System 迁移映射表
日期：2026-12-24  
配套审查：`HyperAnimationSystem_Audit.md`  
说明：本表按导出资料的原始名称逐一映射；分类仅使用任务规定的七种类别。

> **实施注解（2026-12-24）**：本表是迁移目标/归宿映射；实际完成度、近似实现与未完成项以 `HyperAnimationSystem_ImplementationReport.md` 为准。表中“C++ 完整迁移”不表示已逐行还原样本蓝图。实际实现中 Traversal 几何检测、`UpdateWarpTargets`、`Get_StrafeYawRotationOffset`、Foley、MountControlRot、FootPlacement Stops 和若干状态判定为近似/简化；轻量 AnimBP 资产尚未创建。`CurrentDatabaseTags` 在 UE5.9 中改为 `TArray<FName>`，`Acceleration_0` 向量在新 AnimInstance 中命名为 `AccelerationVector`（避开父类同名字段）。
## 1. ACFMotionMatchingComponentBP（27 Functions / 17 Events / 31 Variables）
### 1.1 Functions
| 原始函数 | 原始功能（文档） | 新 C++ 类 | 新函数/属性 | 迁移方式 | 是否保留蓝图 | 验证方式 |
|---|---|---|---|---|---|---|
| `OnRep_TraversalResult` | 见导出资料 | `UHyperMotionMatchingComponent` | `OnRep_TraversalResult` | C++ 完整迁移 | 否 | RepNotify 后调用 PerformTraversalAction；复制语义保留 |
| `PlayAudioEvent` | 见导出资料 | `UHyperMotionMatchingComponent` | `PlayAudioEvent` | C++ 重构迁移 | 否 | 接入 ACF 原生 EffectsManager/Footstep 音效，不复制样本 Foley 实现 |
| `GetTraversalCheckInputs` | 见导出资料 | `UHyperMotionMatchingComponent` | `GetTraversalCheckInputs` | C++ 完整迁移 | 否 | 从 ACF CMC/角色状态构造检测输入 |
| `OnTraversalStart` | 见导出资料 | `UHyperMotionMatchingComponent` | `OnTraversalStart` | C++ 完整迁移 | 否 | 进入 MOVE_Flying、关闭胶囊碰撞、保存状态 |
| `OnTraversalEnd` | 见导出资料 | `UHyperMotionMatchingComponent` | `OnTraversalEnd` | C++ 完整迁移 | 否 | 恢复移动模式、碰撞与状态 |
| `Traversal_ServerImplementation` | 见导出资料 | `UHyperMotionMatchingComponent` | `Traversal_Server_Implementation` | C++ 完整迁移 | 否 | Server RPC 实现；与 RepNotify 语义一致 |
| `UpdateWarpTargets` | 见导出资料 | `UHyperMotionMatchingComponent` | `UpdateWarpTargets` | C++ 完整迁移 | 否 | MotionWarping 目标 FrontLedge/BackLedge/BackFloor 更新 |
| `TryTraversalAction` | 见导出资料 | `UHyperMotionMatchingComponent` | `TryTraversalAction` | C++ 重构迁移 | 否 | 保留 ACF 前缘/后缘/可翻越语义并返回检查结果；依赖 GenericTryTravesal/SelectActionType |
| `CanSprint` | 见导出资料 | `UHyperMotionMatchingComponent` | `CanSprint` | C++ 重构迁移 | 否 | 读取 ACF CMC 状态与输入，耦合 ACF 原生 Sprint 逻辑 |
| `HasMovementInputVector` | 见导出资料 | `UHyperMotionMatchingComponent` | `HasMovementInputVector` | C++ 完整迁移 | 否 | 读取 ACF 角色输入向量 |
| `UpdatedMovementSimulated` | 见导出资料 | `UHyperMotionMatchingComponent` | `UpdatedMovementSimulated` | C++ 完整迁移 | 否 | SimulatedProxy 移动更新路径，绑定 ACharacter::OnCharacterMovementUpdated |
| `UpdateReferences` | 见导出资料 | `UHyperMotionMatchingComponent` | `UpdateReferences` | C++ 完整迁移 | 否 | 缓存 ACF Character/CMC/Mesh/Capsule/MotionWarping/Vault 引用 |
| `CalculateMaxCrouchSpeed` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateMaxCrouchSpeed` | C++ 重构迁移 | 否 | 使用 ACF CMC 蹲伏速度/曲线配置；不修改 ACF CMC 核心 |
| `CalculateMaxSpeed` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateMaxSpeed` | C++ 重构迁移 | 否 | 使用 ACF ELocomotionState 与 StrafeSpeedMapCurve |
| `CalculateGroundFriction` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateGroundFriction` | C++ 重构迁移 | 否 | 基于 ACF CMC 当前 GroundFriction 计算 |
| `CalculateBrakingFriction` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateBrakingFriction` | C++ 完整迁移 | 否 | 计算结果暴露给 CMC/动画，且可按配置选择写回 CMC |
| `CalculateBrakingDeceleration` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateBrakingDeceleration` | C++ 完整迁移 | 否 | 计算结果暴露给 CMC/动画 |
| `CalculateMaxAcceleration` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateMaxAcceleration` | C++ 完整迁移 | 否 | 计算结果暴露给 CMC/动画 |
| `GetDesiredGait` | 见导出资料 | `UHyperMotionMatchingComponent` | `GetDesiredGait` | C++ 重构迁移 | 否 | 以 ACF ELocomotionState/输入状态为唯一数据源 |
| `UpdateRotation_PreCMC` | 见导出资料 | `UHyperMotionMatchingComponent` | `UpdateRotation_PreCMC` | C++ 重构迁移 | 否 | 影响 ACF CMC 旋转模式/朝向；不得与 ACF 原生旋转重复 |
| `UpdateMovement_PreCMC` | 见导出资料 | `UHyperMotionMatchingComponent` | `UpdateMovement_PreCMC` | C++ 重构迁移 | 否 | 移动参数写回仅限显式配置；保留 ACF CMC 主实现 |
| `GetMovementInputScaleValue` | 见导出资料 | `UHyperMotionMatchingComponent` | `GetMovementInputScaleValue` | C++ 完整迁移 | 否 | 读取 ACF 移动输入 |
| `SyncACFData` | 见导出资料 | `UHyperMotionMatchingComponent` | `SyncACFData` | C++ 完整迁移 | 否 | 读取 ACF CMC Locomotion/Aim/Strafe/Sprint |
| `Int_CalculateObstacleHegiht` | 见导出资料 | `UHyperMotionMatchingComponent` | `CalculateObstacleHeight` | C++ 完整迁移 | 否 | 对应原 Bluperint Int_ 前缀函数 |
| `Int_SelectActionTypeAndMontages` | 见导出资料 | `UHyperMotionMatchingComponent` | `SelectActionTypeAndMontages` | C++ 重构迁移 | 否 | 保留 Hurdle/Vault/Mantle 选择与 Montage 列表配置 |
| `GenericTryTravesal` | 见导出资料 | `UHyperMotionMatchingComponent` | `GenericTryTraversal` | C++ 重构迁移 | 否 | VaultEverything 兜底检测，对接 ACF VaultComponent |
| `SelectActionType` | 见导出资料 | `UHyperMotionMatchingComponent` | `SelectActionType` | C++ 重构迁移 | 否 | 基于障碍高度/深度选择动作类型 |

> 注：上表“迁移方式”列中括号内为对原功能归属的补充说明；所有 27 个函数均有 C++ 归宿。
### 1.2 Events
| 原始事件 | 原始功能 | 新 C++ 位置 | 新实现 | 迁移方式 | 是否保留蓝图 | 验证方式 |
|---|---|---|---|---|---|---|
| `EventBeginPlay` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `BeginPlay()` | C++ 完整迁移 | 否 | UpdateReferences / 绑定 Landed / SimulatedProxy 绑定 OnCharacterMovementUpdated |
| `EventTick` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `TickComponent(DeltaSeconds, TickType, ThisTickFunction)` | C++ 完整迁移 | 否 | 保持 CDO TickGroup=TG_DuringPhysics、EndTickGroup=TG_PrePhysics；SyncACFData/UpdateMovement_PreCMC/Falling 检测 |
| `HandleLanded` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `HandleLanded(const FHitResult&)` | C++ 完整迁移 | 否 | 绑定 ACharacter::LandedDelegate |
| `PerformTraversalAction` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `PerformTraversalAction()` | C++ 完整迁移 | 否 | 蓝图可调用；开始 Montage/Warp/移动模式切换 |
| `OnJumped` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `HandleJumped()` | C++ 完整迁移 | 否 | 绑定 ACharacter::OnJumped（或通过 Landed/Jump 事件间接） |
| `CustomOnLandedEvent` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `HandleLandedInternal(const FVector& LandVelocity)` | C++ 完整迁移 | 否 | 保存落地速度/Foley/状态 |
| `CustomOnJumpedEvent` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `HandleJumpedInternal(float GroundSpeedBeforeJump)` | C++ 完整迁移 | 否 | 音频与状态 |
| `OnCharacterMovementUpdated_Event` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `HandleCharacterMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity)` | C++ 完整迁移 | 否 | 仅 SimulatedProxy 绑定 ACharacter::OnCharacterMovementUpdated |
| `Traversal_Server` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `Traversal_Server(FHyperTraversalCheckResult)` | C++ 完整迁移 | 否 | UFUNCTION(Server, Reliable) |
| `UpdateInputState_Server` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `UpdateInputState_Server(FHyperCharacterInputState)` | C++ 完整迁移 | 否 | UFUNCTION(Server, Reliable) |
| `OnWalkingOffLedge` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `NotifyWalkingOffLedge(const FVector&, const FVector&, const FVector&, float)` | C++ 完整迁移 | 否 | 对应样本卸载/UnCrouch 事件；由 ACF Character 或外部调用 |
| `SetWantsWalk` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `SetWantsWalk(bool)` | C++ 完整迁移 | 否 | BlueprintCallable 输入接口 |
| `Sprint` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `SetSprint(bool)` | C++ 完整迁移 | 否 | BlueprintCallable 输入接口 |
| `TriggerTraversal` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `TriggerTraversal()` | C++ 完整迁移 | 否 | BlueprintCallable；触发检测并执行 |
| `StartTraversal` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `StartTraversal()` | C++ 完整迁移 | 否 | BlueprintCallable；失败时 Jump 兜底 |
| `Aim` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `SetWantsAim(bool)` | C++ 完整迁移 | 否 | BlueprintCallable |
| `SetInput` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `SetInput(const FVector2D&)` | C++ 完整迁移 | 否 | BlueprintCallable |
| `ReceiveEndPlay` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `EndPlay(const EEndPlayReason::Type)` | 暂不迁移 | 否 | 样本中未实现；C++ 需要时实现清理 |
| `ReceiveAsyncPhysicsTick` | 见 EventGraph 导出 | `UHyperMotionMatchingComponent` | `AsyncPhysicsTick` | 暂不迁移 | 否 | 样本中未实现；不迁移 |
### 1.3 Variables
| 原始变量 | 原始类型/默认值 | 新 C++ 类 | 新属性 | 迁移方式 | 是否保留蓝图 | 验证方式 |
|---|---|---|---|---|---|---|
| `CharacterMovement` | `ObjRef /Script/CharacterController.ACFCharacterMovementComponent` / `None` | `UHyperMotionMatchingComponent` | `UHyperCharacterMovementComponent*` | C++ 完整迁移 | 否 | C++ 缓存引用（ActorComponent 生命周期内弱/强引用） |
| `TraversalResult` | `Struct S_TraversalCheckResult` / `{"actionType":"None","hasFrontLedge":false,"frontLedgeLocation":{"x":0,"y":0,"z"` | `UHyperMotionMatchingComponent` | `FHyperTraversalCheckResult` | C++ 完整迁移 | 否 | C++ USTRUCT + ReplicatedUsing=OnRep_TraversalResult |
| `DoingTraversalAction` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `IgnoreCorrectionsDelay` | `Real` / `0.20000000298023224` | `UHyperMotionMatchingComponent` | `float` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 0.2 |
| `WasMovingOnGroundLastFrame_Simulated` | `Bool` / `true` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `LastUpdateVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `StrafeSpeedMapCurve` | `ObjRef /Script/Engine.CurveFloat` / `/Game/FullSample/GASP/Blueprints/Data/Curve_StrafeSpeedMap.Curve_StrafeSpeedMap` | `UHyperMotionMatchingComponent` | `UCurveFloat*` | 保留资产配置 | 否 | C++ UPROPERTY EditAnywhere（资产配置） |
| `Gait` | `Enum E_Gait` / `Run` | `UHyperMotionMatchingComponent` | `EHyperMMGait` | C++ 完整迁移 | 否 | C++ UPROPERTY（映射 ACF ELocomotionState） |
| `WalkSpeeds` | `Struct Vector` / `(200, 180, 150)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 (200,180,150) |
| `RunSpeeds` | `Struct Vector` / `(500, 350, 300)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 (500,350,300) |
| `SprintSpeeds` | `Struct Vector` / `(700, 700, 700)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 (700,700,700) |
| `CrouchSpeeds` | `Struct Vector` / `(225, 200, 180)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 (225,200,180) |
| `JustLanded` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `LandVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingComponent` | `FVector` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `UsingAttributeBasedRootMotion` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `CharacterInputState` | `Struct CharacterInputState` / `{"wantsToSprint":false,"wantsToWalk":false,"wantsToStrafe":true,"wantsToAim":fal` | `UHyperMotionMatchingComponent` | `FHyperCharacterInputState` | C++ 完整迁移 | 否 | C++ USTRUCT，Replicated |
| `MotionWarping` | `ObjRef /Script/MotionWarping.MotionWarpingComponent` / `None` | `UHyperMotionMatchingComponent` | `UMotionWarpingComponent*` | C++ 完整迁移 | 否 | C++ 缓存引用，复用 ACF/GASP 同名 ACF MotionWarping 组件 |
| `CharOwner` | `ObjRef /Script/Engine.Character` / `None` | `UHyperMotionMatchingComponent` | `ACharacter*` | C++ 完整迁移 | 否 | C++ 缓存引用（ACF Character） |
| `MovementStickMode` | `Enum E_AnalogStickBehavior` / `Fixed Speed - Walk / Run` | `UHyperMotionMatchingComponent` | `EHyperMMAnalogStickBehavior` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `AnalogWalk/RunThreshold` | `Real` / `0.699999988079071` | `UHyperMotionMatchingComponent` | `float` | C++ 完整迁移 | 否 | C++ 属性 AnalogWalkRunThreshold，默认 0.7 |
| `FoleyAudioBank` | `ObjRef /Game/FullSample/GASP/Audio/Foley/DABP_FoleyAudioBank.DABP_FoleyAudioBank_C` / `/Game/FullSample/GASP/Audio/Foley/DefaultFoleyEventAudioBank.DefaultFoleyEventAu` | `UHyperMotionMatchingComponent` | `Reuse ACF Effects` | 保留 ACF 原生功能 | 否 | 保留 ACF 原生 Footstep/Effects；不重复实现样本 Foley 资产类 |
| `Mesh` | `ObjRef /Script/Engine.SkeletalMeshComponent` / `None` | `UHyperMotionMatchingComponent` | `USkeletalMeshComponent*` | C++ 完整迁移 | 否 | C++ 缓存引用 |
| `CapsuleComponent` | `ObjRef /Script/Engine.CapsuleComponent` / `None` | `UHyperMotionMatchingComponent` | `UCapsuleComponent*` | C++ 完整迁移 | 否 | C++ 缓存引用 |
| `InputVector` | `Struct Vector2D` / `(0, 0, )` | `UHyperMotionMatchingComponent` | `FVector2D` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `Draw Debug ` | `Int` / `0` | `UHyperMotionMatchingComponent` | `int32` | C++ 完整迁移 | 否 | C++ 属性 DrawDebugLevel |
| `Debug Duration` | `Real` / `5` | `UHyperMotionMatchingComponent` | `float` | C++ 完整迁移 | 否 | C++ 属性 DebugDuration，默认 5 |
| `TryVaultEverything` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `ACF_VaultComponent_BP` | `ObjRef /AscentCombatFramework/Blueprints/Components/ACFVaultComponentBP.ACFVaultComponentBP_C` / `None` | `UHyperMotionMatchingComponent` | `UHyperVaultComponent*` | C++ 完整迁移 | 否 | C++ 引用 ACF 原生 VaultComponent，替代 Sample 蓝图组件 |
| `SkipBack` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `ShowDebug` | `Bool` / `false` | `UHyperMotionMatchingComponent` | `bool` | C++ 完整迁移 | 否 | C++ UPROPERTY |
| `TraversalHeightTreshaold` | `Real` / `30` | `UHyperMotionMatchingComponent` | `float` | C++ 完整迁移 | 否 | C++ UPROPERTY，默认 30（保留原拼写别名 TraversalHeightTreshaold） |

## 2. ACF_MMTemplate_ABP（77 Functions / 70 Variables + AnimGraph）
### 2.1 Functions
| 原始函数 | 原始功能/参数（文档） | 新 C++ 类 | 新函数 | 迁移方式 | 是否保留蓝图 | 验证方式 |
|---|---|---|---|---|---|---|
| `SetReferences` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `SetReferences` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用并扩展 ACF 原生 UHyperAnimInstance::SetReferences，缓存 MM Component |
| `EnableSteering` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `EnableSteering` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Update_Trajectory` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_Trajectory` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Update_EssentialValues` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `NativeThreadSafeUpdateAnimation / UpdateLocation/Rotation/Velocity/Acceleration` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF 原生 Essential Values，补齐 RootTransform/Acceleration 等缓存 |
| `IsMoving` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `IsMoving` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `IsStarting` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `IsStarting` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Update_MotionMatching` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_MotionMatching` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ UFUNCTION 供原生 MotionMatching 节点 update callback 调用；设置数据库与中断模式 |
| `Update_States` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_States` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_DesiredFacing` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Get_DesiredFacing` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `IsPivoting` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `IsPivoting` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `CalculateRelativeAccelerationAmount` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `CalculateRelativeAccelerationAmount` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `ShouldTurnInPlace` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `ShouldTurnInPlace` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `ShouldSpinTransition` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `ShouldSpinTransition` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `JustTraversed` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `JustTraversed` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `JustLanded_Light` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `JustLanded_Light` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Enable_AO` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `IsEnabledAO` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF 原生 Aim Offset/Overlay 数据 |
| `Get_AOValue` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetAOValue` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 扩展 ACF 原生 Aim Offset 接口 |
| `Update_MotionMatching_PostSelection` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_MotionMatching_PostSelection` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ UFUNCTION 供节点 post-selection callback 调用；读取 SearchResult/Tags |
| `Get_MMBlendTime` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetMMBlendTime` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 与原生 MotionMatching 节点 BlendTime 绑定 |
| `Get_MMInterruptMode` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetMMInterruptMode` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 与原生 MotionMatching 节点 InterruptMode 绑定 |
| `Get_LeanAmount` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Get_LeanAmount` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `JustLanded_Heavy` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `JustLanded_Heavy` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_LandVelocity` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Get_LandVelocity` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_OffsetRootRotationMode` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetOffsetRootRotationMode` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 配置；OffsetRootBone 阶段仍保留 |
| `Get_OffsetRootTranslationMode` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetOffsetRootTranslationMode` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 配置；OffsetRootBone 阶段仍保留 |
| `Get_OffsetRootTranslationHalfLife` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetOffsetRootTranslationHalfLife` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 配置 |
| `Get_OffsetRootTranslationRadius` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetOffsetRootTranslationRadius` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 配置 |
| `Get_OrientationWarpingWarpingSpace` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetOrientationWarpingWarpingSpace` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 配置；OrientationWarping 节点保留 |
| `SetBlendStackAnimFromChooser` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `IsAnimationAlmostComplete` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `Get_DynamicPlayRate` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_IdleLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_TransitionToIdleLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_LocomotionLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_TransitionToLocomotionLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnUpdate_TransitionToLocomotionLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_InAirLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_TransitionToInAirLoop` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `OnStateEntry_IdleBreak` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `Update_MovementDirection` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_MovementDirection` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_MovementDirectionThresholds` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetMovementDirectionThresholds` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | C++ 配置访问器 |
| `Get_FootPlacementPlantSettings` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetFootPlacementPlantSettings` | 保留资产配置 | 否（或仅 AnimGraph 节点） | C++ 返回 UPROPERTY 配置；FootPlacement AnimGraph 节点保留 |
| `Get_FootPlacementInterpolationSettings` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetFootPlacementInterpolationSettings` | 保留资产配置 | 否（或仅 AnimGraph 节点） | C++ 返回 UPROPERTY 配置；AnimGraph 节点保留 |
| `Get_TrajectoryTurnAngle` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Get_TrajectoryTurnAngle` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Update_TargetRotation` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_TargetRotation` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_StrafeYawRotationOffset` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Get_StrafeYawRotationOffset` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Debug_ExperimentalStateMachine` | BlendStack/StateMachine 原生动画回调 | AnimGraph 保留 | 暂不迁移到 C++ | 暂不迁移 | 是（AnimGraph 状态机/BlendStack） | 导出资料不能完整确认所有 Transition，不猜测重建；后续按需替换 |
| `Get_MMNotifyRecencyTimeOut` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetMMNotifyRecencyTimeOut` | C++ 重构迁移 | 否（AnimGraph 节点保留） | C++ 与节点 NotifyRecencyTimeOut 绑定 |
| `PlayLand` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `PlayLand` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Update_CVarDrivenVariables` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_CVarDrivenVariables` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `BlueprintThreadSafeUpdateAnimation` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `NativeThreadSafeUpdateAnimation` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | ACF 原生线程安全更新入口；不保留蓝图函数 |
| `Update_Logic` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `Update_Logic` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `PlayMovingLand` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `PlayMovingLand` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 完整迁移至 UHyperMotionMatchingAnimInstance，AnimGraph 仅保留节点配置 |
| `Get_AO_Yaw` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetAO_Yaw` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 配置访问器 |
| `GetGait` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `ELocomotionState / EHyperMMGait 转换` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF CMC 状态，不重复采样 |
| `FromRotatorToAimOffset` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `FromRotatorToAimOffset` | C++ 完整迁移 | 否（或仅 AnimGraph 节点） | C++ 数学辅助函数 |
| `GetMountControlRot` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetMountControlRot` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF Mount/Rider 组件数据 |
| `GetInteractionTransform` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `GetInteractionTransform` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF 交互/遍历接口 |
| `SetInteractionTransform` | 见函数导出 | `UHyperMotionMatchingAnimInstance` | `SetInteractionTransform` | C++ 重构迁移 | 否（或仅 AnimGraph 节点） | 复用 ACF BPI_InteractionTransform 兼容桥接 |
| `HandsIK` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `FeetIK` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetSwimming` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `LeaningAdditive` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetJumpStartLoopState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetFallLoopState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetFallLandState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetJumpApexState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetJumpStartState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetPivotState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetStopState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetLoopState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetStartState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetIdleState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `MovesetAdditives` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `RidingState` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `OverlayAimOffset` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
| `OverlayUpperBody` | Anim Layer 函数 | ACF 原生/AnimGraph | 保留原 ACF Linked Anim Layer | 保留 ACF 原生功能 | 是（AnimGraph Layer） | 保持 Moveset/Overlay/Riding/IK 层；在 AnimBP 中不重复实现 |
### 2.2 Variables
| 原始变量 | 原始类型/默认值（摘录） | 新 C++ 类 | 新属性/处理 | 迁移方式 | 是否保留蓝图 | 验证方式 |
|---|---|---|---|---|---|---|
| `Character` | `Struct /Script/AscentCombatFramework.ACFCharacter` / `None` | `ACF Native` | `AHyperCharacter* CachedCharacter（继承 ACF 原生缓存；恢复 ACharacter 架构后）` | 复用 ACF 原生功能 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `CharacterMovement` | `Struct /Script/CharacterController.ACFCharacterMovementComponent` / `None` | `ACF Native` | `UHyperCharacterMovementComponent* CachedMovement` | 复用 ACF 原生功能 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementMode` | `Enum E_MovementMode` / `OnGround` | `UHyperMotionMatchingAnimInstance` | `EHyperMMMovementMode MovementMode` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementMode_LastFrame` | `Enum E_MovementMode` / `OnGround` | `UHyperMotionMatchingAnimInstance` | `EHyperMMMovementMode MovementMode_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `RotationMode` | `Enum E_RotationMode` / `OrientToMovement` | `UHyperMotionMatchingAnimInstance` | `ERotationMode RotationMode（复用 ACF 枚举）` | C++ 重构迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `RotationMode_LastFrame` | `Enum E_RotationMode` / `OrientToMovement` | `UHyperMotionMatchingAnimInstance` | `ERotationMode RotationMode_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementState` | `Enum E_MovementState` / `Idle` | `UHyperMotionMatchingAnimInstance` | `EHyperMMMovementState MovementState` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementState_LastFrame` | `Enum E_MovementState` / `Moving` | `UHyperMotionMatchingAnimInstance` | `EHyperMMMovementState MovementState_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Gait` | `Enum E_Gait` / `Walk` | `UHyperMotionMatchingAnimInstance` | `EHyperMMGait Gait` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Gait_LastFrame` | `Enum E_Gait` / `Walk` | `UHyperMotionMatchingAnimInstance` | `EHyperMMGait Gait_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Stance` | `Enum E_Stance` / `Stand` | `UHyperMotionMatchingAnimInstance` | `EHyperMMStance Stance` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Stance_LastFrame` | `Enum E_Stance` / `Stand` | `UHyperMotionMatchingAnimInstance` | `EHyperMMStance Stance_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `CharacterTransform` | `Struct ToolsetTransform` / `{"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0` | `UHyperMotionMatchingAnimInstance` | `FTransform CharacterTransform` | C++ 重构迁移（复用 ACF OwnerLocation/Transform 缓存） | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `CharacterTransform_LastFrame` | `Struct ToolsetTransform` / `{"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0` | `UHyperMotionMatchingAnimInstance` | `FTransform CharacterTransform_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `RootTransform` | `Struct ToolsetTransform` / `{"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0` | `UHyperMotionMatchingAnimInstance` | `FTransform RootTransform` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `HasAcceleration` | `Bool` / `false` | `UHyperMotionMatchingAnimInstance` | `bool bHasAcceleration` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Acceleration_0` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Acceleration` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Acceleration_LastFrame` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Acceleration_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `AccelerationAmount` | `Real` / `0` | `UHyperMotionMatchingAnimInstance` | `float AccelerationAmount` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `HasVelocity` | `Bool` / `false` | `UHyperMotionMatchingAnimInstance` | `bool bHasVelocity` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Velocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Velocity` | C++ 重构迁移（复用 ACF WorldSpeed） | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Velocity_LastFrame` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Velocity_LastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `VelocityAcceleration` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector VelocityAcceleration` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `LastNonZeroVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector LastNonZeroVelocity` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Speed2D` | `Real` / `0` | `UHyperMotionMatchingAnimInstance` | `float Speed2D` | C++ 重构迁移（复用 ACF Speed/WorldSpeed2D） | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TrajectoryGenerationData_Idle` | `Struct PoseSearchTrajectoryData` / `{"rotateTowardsMovementSpeed":0,"maxControllerYawRate":100,"bendVeloci` | `UHyperMotionMatchingAnimInstance` | `FPoseSearchTrajectoryData TrajectoryGenerationData_Idle（UPROPERTY 配置）` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TrajectoryGenerationData_Moving` | `Struct PoseSearchTrajectoryData` / `{"rotateTowardsMovementSpeed":0,"maxControllerYawRate":0,"bendVelocity` | `UHyperMotionMatchingAnimInstance` | `FPoseSearchTrajectoryData TrajectoryGenerationData_Moving` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Trajectory` | `Struct TransformTrajectory` / `{"samples":[]}` | `UHyperMotionMatchingAnimInstance` | `FTransformTrajectory Trajectory` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TrajectoryCollision` | `Struct PoseSearchTrajectory_WorldCollisionResults` / `{"timeToLand":0,"landSpeed":0}` | `UHyperMotionMatchingAnimInstance` | `FPoseSearchTrajectory_WorldCollisionResults TrajectoryCollision` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `PreviousDesiredControllerYaw` | `Real` / `0` | `UHyperMotionMatchingAnimInstance` | `float PreviousDesiredControllerYaw` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MMDatabaseLOD` | `Int` / `0` | `UHyperMotionMatchingAnimInstance` | `int32 MMDatabaseLOD` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `CurrentSelectedDatabase` | `Struct /Script/PoseSearch.PoseSearchDatabase` / `None` | `UHyperMotionMatchingAnimInstance` | `TObjectPtr<UPoseSearchDatabase> CurrentSelectedDatabase` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `CurrentDatabaseTags` | `` / `[]` | `UHyperMotionMatchingAnimInstance` | `FGameplayTagContainer CurrentDatabaseTags` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `HeavyLandSpeedThreshold` | `Real` / `700` | `UHyperMotionMatchingAnimInstance` | `float HeavyLandSpeedThreshold（默认 700）` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `InteractionTransform` | `Struct ToolsetTransform` / `{"location":{"x":0,"y":0,"z":0},"rotation":{"pitch":0,"yaw":0,"roll":0` | `UHyperMotionMatchingAnimInstance` | `FTransform InteractionTransform` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Trj_PastVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Trj_PastVelocity` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Trj_CurrentVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Trj_CurrentVelocity` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Trj_FutureVelocity` | `Struct Vector` / `(0, 0, 0)` | `UHyperMotionMatchingAnimInstance` | `FVector Trj_FutureVelocity` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `OffsetRootBoneEnabled` | `Bool` / `true` | `UHyperMotionMatchingAnimInstance` | `bool bOffsetRootBoneEnabled` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `BlendStackInputs` | `None` / `Struct S_BlendStackInputs` | `AnimGraph/BlendStack` | `保留 AnimGraph 状态数据；C++ 读取 MotionMatching/BlendStack 结果` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Previous_BlendStackInputs` | `None` / `Struct S_BlendStackInputs` | `AnimGraph/BlendStack` | `保留 AnimGraph 状态数据` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `StateMachineState` | `None` / `Enum E_ExperimentalStateMachineState` | `AnimGraph/StateMachine` | `保留原生 AnimGraph 状态机状态；C++ 提供判定数据` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `NoValidAnim` | `None` / `Bool` | `AnimGraph/StateMachine` | `保留原生 AnimGraph 状态机变量` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `NotifyTransition_Re-Transition` | `None` / `Bool` | `AnimGraph/StateMachine` | `保留原生 AnimGraph 状态机变量` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `NotifyTransition_ToLoop` | `None` / `Bool` | `AnimGraph/StateMachine` | `保留原生 AnimGraph 状态机变量` | 暂不迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `DebugExperimentalStateMachine` | `None` / `Bool` | `UHyperMotionMatchingAnimInstance` | `bool bDebugExperimentalStateMachine` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `UseExperimentalStateMachine` | `Bool` / `false` | `UHyperMotionMatchingAnimInstance` | `bool bUseExperimentalStateMachine` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `PlantSettings_Default` | `Struct FootPlacementPlantSettings` / `{"speedThreshold":60,"distanceToGround":10,"lockType":"PivotAroundBall` | `UHyperMotionMatchingAnimInstance` | `FFootPlacementPlantSettings PlantSettings_Default` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `PlantSettings_Stops` | `Struct FootPlacementPlantSettings` / `{"speedThreshold":20,"distanceToGround":10,"lockType":"PivotAroundBall` | `UHyperMotionMatchingAnimInstance` | `FFootPlacementPlantSettings PlantSettings_Stops` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `InterpolationSettings_Default` | `Struct FootPlacementInterpolationSettings` / `{"unplantLinearStiffness":100,"unplantLinearDamping":1,"unplantAngular` | `UHyperMotionMatchingAnimInstance` | `FFootPlacementInterpolationSettings InterpolationSettings_Default` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `InterpolationSettings_Stops` | `Struct FootPlacementInterpolationSettings` / `{"unplantLinearStiffness":250,"unplantLinearDamping":1,"unplantAngular` | `UHyperMotionMatchingAnimInstance` | `FFootPlacementInterpolationSettings InterpolationSettings_Stops` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementDirection` | `None` / `Enum E_MovementDirection` | `UHyperMotionMatchingAnimInstance` | `EHyperDirection MovementDirection` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementDirectionLastFrame` | `None` / `Enum E_MovementDirection` | `UHyperMotionMatchingAnimInstance` | `EHyperDirection MovementDirectionLastFrame` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementDirectionBias` | `None` / `Enum E_MovementDirectionBias` | `UHyperMotionMatchingAnimInstance` | `EHyperMMMovementDirectionBias MovementDirectionBias` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MovementDirectionThresholds` | `None` / `Struct S_MovementDirectionThresholds` | `UHyperMotionMatchingAnimInstance` | `FHyperMovementDirectionThresholds MovementDirectionThresholds` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TargetRotation` | `None` / `Struct Rotator` | `UHyperMotionMatchingAnimInstance` | `FRotator TargetRotation` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TargetRotationOnTransitionStart` | `None` / `Struct Rotator` | `UHyperMotionMatchingAnimInstance` | `FRotator TargetRotationOnTransitionStart` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `OffsetRootTranslationRadius` | `Real` / `30` | `UHyperMotionMatchingAnimInstance` | `float OffsetRootTranslationRadius` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `IsSandboxCharacterValid` | `Bool` / `false` | `UHyperMotionMatchingAnimInstance` | `bool bIsSandboxCharacterValid` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `UseThreadSafeUpdateAnimation` | `Bool` / `true` | `UHyperMotionMatchingAnimInstance` | `不保留；始终使用原生线程安全更新路径` | C++ 重构迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Search Cost` | `None` / `Real` | `UHyperMotionMatchingAnimInstance` | `float SearchCost` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TargetRotationDelta` | `None` / `Real` | `UHyperMotionMatchingAnimInstance` | `float TargetRotationDelta` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `MotionComp` | `Struct /Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP.ACFMotionMatchingComponentBP_C` / `None` | `UHyperMotionMatchingAnimInstance` | `TObjectPtr<UHyperMotionMatchingComponent> MotionComp` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Riding` | `Bool` / `false` | `ACF Native` | `复用 ACF RiderComponent/Riding 状态` | 保留 ACF 原生功能 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `RidingComp` | `Struct /Script/MountSystem.ACFRiderComponent` / `None` | `ACF Native` | `UHyperRiderComponent*（ACF 挂载系统）` | 保留 ACF 原生功能 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `TurnInPlaceMaxAngle` | `Real` / `50` | `UHyperMotionMatchingAnimInstance` | `float TurnInPlaceMaxAngle` | 保留资产配置 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `UseDenseDB` | `Bool` / `true` | `UHyperMotionMatchingAnimInstance` | `bool bUseDenseDB` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `EnableIK` | `Bool` / `false` | `UHyperMotionMatchingAnimInstance` | `bool bEnableIK` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `HandL_IK_Alpha` | `Real` / `0` | `UHyperMotionMatchingAnimInstance` | `float HandL_IK_Alpha` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |
| `Max Rotation Error` | `Real` / `90` | `UHyperMotionMatchingAnimInstance` | `float MaxRotationError` | C++ 完整迁移 | 否（除非 AnimGraph 保留） | 值与 ACF/样本导出默认值逐项对齐 |

### 2.3 AnimGraph 保留节点映射
| 原始节点/组 | 迁移后位置 | 迁移方式 | 说明 |
|---|---|---|---|
| `AnimGraphNode_MotionMatching_0` | AnimGraph | 保留 UE 原生 AnimGraph 节点 | Database 运行时由 C++ 设置；update/post-selection 回调绑定 UHyperMotionMatchingAnimInstance UFUNCTION |
| `AnimGraphNode_BlendStack_0 / BlendStack 内部图` | AnimGraph/BlendStack | 保留 UE 原生 AnimGraph 节点 | 姿势混合与过渡由 UE 原生 BlendStack 负责 |
| `AnimGraphNode_StateMachine_1 / State Controller` | AnimGraph/StateMachine | 保留 UE 原生 AnimGraph 节点 | 导出资料无法确认全部 Transition Source/Target，不重建 |
| `OffsetRootBone、FootPlacement、LegIK、TwoBoneIK、BlendSpace、AimOffset、ApplyMeshSpaceAdditive、DeadBlending、Inertialization` | AnimGraph | 保留 UE 原生 AnimGraph 节点 | C++ 提供配置 getter 和状态数据 |
| `CachedPose、Slot（DefaultSlot/UpperBody/LowerBody/UpperBody_Add）、PoseSearchHistoryCollector` | AnimGraph | 保留 UE 原生 AnimGraph 节点 | 姿势缓存与历史采集必须保留 |
| `LinkedAnimLayers：MovesetSwimming/OverlayUpperBody/OverlayAimOffset/RidingState` | ACF Linked Anim Layers | 保留 ACF 原生功能 | ACF 原生 Moveset/Overlay/Riding 层 |
| `HandsIK、FeetIK、Moveset*、LeaningAdditive、RidingState、Overlay* 图层函数` | ACF/LinkedAnimLayer | 保留 ACF 原生功能 | 不能把 Linked Anim Layer 接口重写为 C++ UAnimInstance 函数 |

## 3. 迁移方式和待办统计
- Component：27/27 Functions 有 C++ 归宿；17/17 样本已实现事件有 C++ 归宿；31/31 Variables 有 UPROPERTY/ACF 资产映射。
- AnimBP：77 个函数全部列出；18 个 Anim Layer 函数保留 ACF 原生，12 个 StateMachine/BlendStack 原生回调暂不迁移，其余迁移到 UHyperMotionMatchingAnimInstance。70 个变量全部列出。
- 仍需进一步调查：
  1. StateMachine Transition 的 Source/Target 在所有文档中是否完整（导出报告自述部分不确定）。
  2. ACFSample 专有资产（CHT_PoseSearchDatabases、CHT_TraversalAnims、LevelBlock_Traversable、ACF_VaultFunctionLibrary_BP、UserDefinedStruct/Enum、FoleyAudioBank 等）在 ProjectA 中的替代/迁移方式。
  3. 命名澄清已确认：现有 `UHyperAnimInstance`（原 UACFAnimInstance）保持，新建 `UHyperMotionMatchingAnimInstance : public UHyperAnimInstance`（本表按此编写）。

## 4. 实施后状态（第二轮，2026-12-24）

- 已创建 AnimBP 脚手架 `/Game/HyperAnimation/HyperMM_AnimBP_Scaffold`，其 `parent_class` 为 `UHyperMotionMatchingAnimInstance`；已通过 MCP `AnimBlueprintDslToolset` 写入 `MotionMatching → PoseSearchHistoryCollector(tag=PoseHistory) → OffsetRootBone → Root` 并编译、保存。另已写入 `updateFunction` / `onMotionMatchingStateUpdatedFunction` 的 FMemberReference 并编译通过（是否被运行时解析仍待确认）。MotionMatching 的 Database 仍为 None，本表所列内部 BlendStack 的 Steering/OrientationWarping、StateMachine、IK、Linked Anim Layers 等节点尚未配置。
- 插件 Content 中的旧 `ACFMotionMatchingComponentBP`、`E_TraversalActionType`、`S_TraversalCheckInputs/Result`、`S_TraversalChooserInputs/Outputs` 等 ACF 资产仍存在但不作为新 C++ 依赖。
- 实际实现差异和未完成项见 `HyperAnimationSystem_ImplementationReport.md` 第 4-6 节。

## 5. 第五轮补充：最小数据库与测试 AnimBP

- 已迁移 `PSD_Dense_Stand_Run_Loops` 的最小直接依赖子集（35 文件、约 16.65 MB）：数据库、`PSS_Default`、`PSN_Dense_All`、18 个 Run 动画、`SK_UEFN_Mannequin` 骨架、部分 AnimModifier/AnimNotify 等；完整约 1 GB 依赖闭包未迁移。
- 已新建 `/Game/HyperAnimation/HyperMM_AnimBP_UEFN_Test`（UEFN 骨架），配置 `MotionMatching → PoseSearchHistoryCollector(tag=PoseHistory, CollectedBones=样本6根骨骼) → OffsetRootBone → Root`，设置 `Database=PSD_Dense_Stand_Run_Loops`、`FallbackDatabases`、回调引用与样本 `TrajectoryGenerationData_Idle/Moving` 默认值；`CompileBlueprint` 返回 `[]`，保存成功。
- 仍未配置内部 BlendStack 的 Steering/OrientationWarping、StateMachine、IK、Linked Anim Layers，也未完成 PIE/运行时验证。主脚手架 `HyperMM_AnimBP_Scaffold` 仍无数据库，父类/目标骨架与测试 ABP 不同。

## 6. 第六轮补充：运行时验证与 Trajectory pin

- 在 UEFN 测试 AnimBP 上通过 AnimGraph DSL 绑定 `PoseSearchHistoryCollector_0.TransformTrajectory = PropertyAccess|Trajectory`，将 C++ `UHyperMotionMatchingAnimInstance::Trajectory` 属性送入 PoseHistory。
- 两个 headless `-game -nullrhi` 测试关卡（`MMRuntimeTest`、`MMRuntimeTest_Character`）日志证明 `Update_MotionMatching` / `Update_MotionMatching_PostSelection` 回调确实被调用并选出 `PSD_Dense_Stand_Run_Loops`。绑定并用 ACF Character 运行后，PoseHistory no-trajectory 告警为 0。
- 仍未完成：内部 BlendStack Steering/OrientationWarping、StateMachine、IK、Linked Anim Layers；`UHyperMotionMatchingComponent` 运行时/Traversal/网络验证。测试中存在两项非动画错误/告警：可选状态机数据库 invalid schema，以及 bare-spawn ACF Character 的统计组件 handled ensure。

## 7. 第七轮补充：组件运行时验证

- 已通过 Python `SubobjectDataSubsystem` 将 `UHyperMotionMatchingComponent` 加入 `/Game/HyperAnimation/MMRuntimeTest_Character` 的 ACF `HyperCharacter` 实例。
- `-game -nullrhi` 日志确认组件 BeginPlay 已解析 owner/CMC/Mesh，Tick 实际执行（3 次限次日志）；AnimInstance 回调仍被调用并选出 `PSD_Dense_Stand_Run_Loops`，无 trajectory 告警。Editor 与 Game Target 均重新构建成功。
- 组件 Traversal/网络/RepNotify、MotionWarping/Montage 仍未运行时验证；内部 BlendStack Steering/OrientationWarping、StateMachine、IK、Linked Anim Layers 仍未配置。
