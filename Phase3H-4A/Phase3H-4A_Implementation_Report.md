# Phase3H-4A — Implementation Report

- 日期：2026-12-26；阶段结论：**PASS（核心 C++ 数据契约适配、编译与有限自动 PIE 验证）**。仍有明确标注的 unresolved 数据源/CVar/BlendStack 项（不阻塞本阶段数据契约目标，不代表完整 StateMachine 或 TurnInPlace 完成）。
- 只使用本地证据（Phase3H-R2/R3、源码、本地 DSL）；本阶段禁止的官方 Blueprint/Graph 读取、MCP 节点读取、GitHub 搜索均未做。未改任何 Blueprint、Skeleton/Mesh/Animation/PSD/Chooser、ACF Runtime 或 ACF 插件源码；未启用 Mover/NetworkPrediction/ChaosMover。未 PIE 真实键鼠。

## 实际修改的 C++（唯一源码改动）

- `ProjectA/Plugins/HyperRPGFramework/Source/HyperCharacterController/Private/Animation/HyperMotionMatchingAnimInstance.cpp`
- `ProjectA/Plugins/HyperRPGFramework/Source/HyperCharacterController/Public/Animation/HyperMotionMatchingAnimInstance.h`
- Diff：`Evidence/Code_Diff.patch`；文件前后哈希：`Evidence/Modified_Files.json`。
- 备份：`_backup/Phase3H-4A_20261226_PreWork/`（.cpp/.h/HyperMotionMatchingTypes.h/HyperMotionMatchingComponent.h）。未修改 Types/Component 源码。

## 已完成修改

1. **Rotation 语义**：在 AnimInstance 新增 BlueprintReadOnly Transient `OrientationIntent`、`AimingRotation`、`GroundNormal`。`RefreshMMEssentialValues` 中：
   - `OrientationIntent = CharacterOwner->GetActorRotation()`（官方 Get_PropertiesForAnimation 真实来源）
   - `AimingRotation = CharacterOwner->IsLocallyControlled() ? CharacterOwner->GetControlRotation() : CharacterOwner->GetBaseAimRotation()`
   - `GroundNormal = MovementComp->CurrentFloor.HitResult.ImpactNormal`
   - `Update_TargetRotation` 两模式均从 `OrientationIntent` 起算，Strafe 加现有 `Get_StrafeYawRotationOffset()`；不再用 ControlRotation 作为 OrientationIntent。
   - `Update_MovementDirection.CalculateDirection` 使用 `OrientationIntent`。
   - `Get_AOValue` 使用 `AimingRotation`（不再直接 ControlRotation）。
   - TargetRotationDelta 使用 RootTransform yaw（依据本地 R2 DSL NormalizedDeltaRotator(TargetRotation, RootTransform.Rotation)）；保留 TargetRotation 独立语义。
   - `PreviousDesiredControllerYaw` 仍用 ControlRotation 且仅 !IsMoving 更新；未验证替换，未改为 ActorRotation（官方 Trajectory 也使用 PreviousDesiredControllerYaw）。
2. **更新顺序**：`NativeThreadSafeUpdateAnimation` 改为 `Update_Trajectory → Update_EssentialValues → Update_States → (bUseExperimentalStateMachine ? Update_MovementDirection : Update_TargetRotation)`；保留尾部既有 legacy CVar/traversal 调用（CVar 空函数，不属官方已证链）。不再无条件同时调用 MovementDirection 与 TargetRotation。
3. **Trajectory**：未重写；保留 PoseSearchGenerateTransformTrajectory + HandleTransformTrajectoryWorldCollisions + Trj velocities；未改 ControlRotation 来源。
4. **CVar**：未实现猜测调用；`Update_CVarDrivenVariables` 仍为空 legacy no-op，仅文档差异。
5. **BlendStack**：核对现有 C++/Types 无 BlendStackInputs 结构；本阶段未新增未验证结构/字段，未实现 BlendStack，未假设 BlendCurve 写入源。

## 编译 / 验证

- UBT `ProjectAEditor Win64 Development`：**Result: Succeeded，UBT_EXIT=0**（787 actions，日志 `Evidence/Build_Log.txt`）。
- 有限自动 PIE（不是真实键鼠）：214 samples，error=None；Idle→Stand_Idles→Idle_Loop；Walk→Walk_Starts→Walk_Loops；Run→Run_Loops；Sprint→Sprint_Starts→Sprint_Loops；Sprint off→Run_Loops；Stop→Run_Stops；Jump→Jumps→Idle_Lands_Light→Idle_Loops；Trajectory 全 46；`LogChooser` error 未见；OrientationIntent/TargetRotation 随 Actor yaw 变化，AimingRotation/ControlRotation 与 OrientationIntent 分离。TurnInPlace 未在本阶段要求/PIE 仍 Idle（ControlRotation 未恢复，不报通过）。
- 受保护资产（官方 ABP/正式 ABP/Phase3G Chooser/官方 CHT）SHA256 前后全部 unchanged；详见 Asset Integrity Report。

## 未解决 / 后续

- 官方 EventGraph 调用时机（`Update_PropertiesFromCharacter`/`Update_CVarDrivenVariables` 调用者）、CVar 线程/频率仍 UNRESOLVED；未擅自插入 Update_Logic。
- `JustLanded`/`LandVelocity` 官方写入者、JustLanded 精确时序 UNRESOLVED（沿用现有 C++ 计算）。
- BlendStackInputs/BlendCurve 尚无 C++ 结构；官方 BlendCurve 写入源 UNRESOLVED，保持 Phase3H 结论，不猜。
- PoseSearch 库内部对标准 CMC 属性依赖/ACF 语义差异 NOT_VERIFIED；ControlRotation 未恢复（仍 0），未为消除 yaw=0 擅改 Controller；TurnInPlace/官方完整 StateMachine/EventGraph/AnimNotify 未完成。进入 Phase3H-4B 前需先接受这些未结项并完成官方 StateMachine 集成所需的兼容层。
