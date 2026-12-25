# Phase3G — ACF ↔ GASP 状态数据映射（基于真实 C++/PIE 读数）

- 日期：2026-12-25
- 结论：根 Chooser 的四个绑定属性在现有 `UHyperMotionMatchingAnimInstance` 继承链中真实存在并有实际值；Chooser 已成功以 `ABP_HyperUEFN_Player_C` 为 Context 对象返回 PSD。**TurnInPlace 所需 ControlRotation 未更新，是已定位的接口缺口。**
- 未改 C++ 父类/未改 ACF Runtime/未创建 CMC 或 Movement Component/未改 Skeleton 或 Retarget。

## 1. 实际数据流（C++ 源文件只读检查 + PIE）

```text
ACF UHyperCharacterMovementComponent
  ├─ Velocity / GetCurrentAcceleration / MaxAcceleration
  ├─ IsMovingOnGround() / IsFalling() / MovementMode
  ├─ GetCurrentLocomotionState() (ACF: E_IDLE/E_WALK/E_JOG/E_SPRINT)
  └─ bIsCrouched
            │
            ▼ (UHyperMotionMatchingAnimInstance::NativeThreadSafeUpdateAnimation)
Update_EssentialValues → Update_Trajectory → Update_States → Update_MovementDirection
  ├─ Speed2D / Velocity / VelocityAcceleration / AccelerationVector / AccelerationAmount
  ├─ MovementMode : EHyperMMMovementMode (OnGround / InAir / None)
  ├─ RotationMode : Strafe / OrientToMovement  (基于 CMC IsCharacterStrafing)
  ├─ MovementState: Moving / Idle  (IsMoving(): Velocity≠0 且 Trj_FutureVelocity≠0)
  ├─ Gait         : MotionComp->GetGait()，否则 ACF GetCurrentLocomotionState 映射
  ├─ Stance       : CharacterOwner->bIsCrouched ? Crouch : Stand
  └─ Trajectory   : PoseSearchGenerateTransformTrajectory + WorldCollision
            │
            ▼
Update_MotionMatching (C++ 已有接口)
  bUseDenseDB → DenseDatabaseChooser → UChooserFunctionLibrary::EvaluateChooserMulti(this, Chooser, UPoseSearchDatabase)
  Chooser(复制并 retarget 的 Dense) 读取 MovementMode / Stance / MovementState / Gait
            │
            ▼
TArray<UPoseSearchDatabase*> → SetDatabasesToSearch(MotionMatchingNode, Databases, Get_MMInterruptMode())
            │
            ▼
MotionMatching 实际选 AnimSequence；PostSelection 写 CurrentSelectedDatabase/Animation/Time/PlayRate/CurrentDatabaseTags
```

## 2. 根 Chooser 输入字段与现有实现

| Chooser 列绑定属性 | `UHyperMotionMatchingAnimInstance` 当前 C++ 实际来源 | ACF PIE 中实际观测 |
|---|---|---|
| `MovementMode` | `Update_States`: `IsFalling()`→InAir；`IsMovingOnGround()`→OnGround；否则 None | 地面阶段 Anim MovementMode `ON_GROUND`（示例样本）；Jump 后 CMC `MOVE_FALLING`、falling=True 12 采样；Chooser 正确路由到 `PSD_Dense_Jumps` / Land |
| `Stance` | `CharacterOwner->bIsCrouched ? Crouch : Stand` | 站立/移动阶段为 Stand；未做 Crouch 输入；Chooser 根表能够成功选择 Stand Idles/Walks/Runs/Sprint 嵌套，未落入 Crouch 嵌套 |
| `MovementState` | `IsMoving() ? Moving : Idle`（依赖 Velocity 与 Trj_FutureVelocity；不是读上一帧 MovementState） | 实测 IDLE/MOVING 切换；Idle 阶段 9/9 IDLE→`PSD_Dense_Stand_Idles`；Walk/Run/Sprint 阶段 MOVING→对应嵌套 |
| `Gait` | `MotionComp->GetGait()`（存在 HyperMotionMatchingComponent）否则按 ACF `GetCurrentLocomotionState` 映射 | PIE 记录 comp_gait：WALK（Idle/Walk）→RUN（Run）→SPRINT（Sprint）→RUN（Sprint off）→WALK（Stop 后/Idle）；对应 Chooser 返回 Stand Walks/Runs/Sprint 嵌套的对应 PSD |

## 3. 其他 GASP 数据来源（现有接口，不重写）

| GASP 数据 | 实际来源/现状 | 本阶段 PIE 证据 |
|---|---|---|
| Velocity / Speed | `RefreshMMEssentialValues`: `Velocity = MovementComp->Velocity`；`Speed2D = Velocity.Size2D()` | Walk max 180 / Run max 350 / Sprint max 550 uu/s；`speed2d` 相等 |
| Acceleration | `AccelerationVector=MovementComp->GetCurrentAcceleration()`；`AccelerationAmount=size/MaxAcceleration`；`VelocityAcceleration=(Velocity-last)/dt` | 本阶段未逐样本打印加速度数值，不作数值验收 |
| Movement Direction | `Update_MovementDirection` / `Update_TargetRotation` 使用 CharacterOwner/CMC 与 ControlRotation | 正向自动测试；Direction 阶段加入右向量后 actor_yaw 从 0 变到 -138…+150，选 Run_Reface/SpinTransition/Run_Loop_RL；Move 方向相对 Controller Yaw 的真实键鼠未测；ControlRotation 未更新（见 §4） |
| Grounded / Falling | CMC `IsFalling`/`IsMovingOnGround` 更新 MovementMode 和 `bJustLanded` | Jump 阶段 12 falling 采样，z 90.1→177.8→90.2；Chooser 选 Jumps→Idle_Lands_Light；Ground 阶段无 falling |
| Jump / Land | C++ `JustLanded_Light/Heavy`、`PlayLand`、`LandVelocity`、`bJustLanded`；CMC falling | Jump 阶段实际选 `M_Neutral_Jump_F_Start_Stand_Rfoot` / `PSD_Dense_Jumps` 12 采样，落地 `M_Neutral_Jump_F_Land_Stand_Light_Lfoot` / `PSD_Dense_Stand_Idle_Lands_Light` 5 采样，随后 `M_Neutral_Stand_Idle_Loop` / `PSD_Dense_Stand_Idles`（最终 Land 阶段 15 Lands_Light + 6 Idle_Loop） |
| Pose History | `PoseSearchHistoryCollector_0` tag=PoseHistory、TransformTrajectory=`PropertyAccess|Trajectory`、CollectedBones foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis；源为 MotionMatching 输出 | 最终 PIE `no trajectory` 警告计数 0；未直接读取 poseCount 内部计数；MotionMatching 实际选库/选动画且输出符合状态 |
| Trajectory | C++ `Update_Trajectory`：PoseSearchGenerateTransformTrajectory + HandleTransformTrajectoryWorldCollisions（50 samples? 实测 46） | 最终 220/220 采样 `traj_samples=46` 非空；`no trajectory` 警告 0 |
| Database | 本阶段使用复制的官方 Dense Chooser；正常返回单个官方 UEFN PSD 进入搜索池；无 18 无条件 fallback | 最终 PIE 每阶段 DB 见 Runtime Test Report；日志 `LogChooser: Error` 0；Chooser 返回正确类别的 PSD |

## 4. 已定位的接口缺口（未在本阶段修改 C++）

- `ControlRotation`：C++ 中仅被读取（`PreviousDesiredControllerYaw = ControlRotation.Yaw`、AimOffset、TargetRotation、`GetYawDifferenceFromRoot`），**没有 C++ 赋值**；官方 AnimBP 在其图中更新该值。当前最小 `ABP_HyperUEFN_Player` 没有 ControlRotation 更新节点/赋值，PIE 中即使测试脚本试图 `pc.set_control_rotation(...)`，`anim.control_rotation` 观测仍为 0（turn 阶段 20/20 control_yaw=0.0、actor_yaw=0）。
- 后果：`ShouldTurnInPlace()` 依赖 `ControlRotation.Yaw` 与 `GetYawDifferenceFromRoot()`（以及 `bStoppedTransition || RotationMode==Strafe`），当前恒不满足 → **TurnInPlace 没有在本次 PIE 被触发，TurnInPlace 子项 NOT VERIFIED**。这不是 Chooser Context Class 的问题，也不在原 12 条 Phase3G 完成标准里；属于后续需补的官方 AnimGraph 数据输入（应优先在 Blueprint/AnimGraph 中更新 ControlRotation，不首先改 C++）。
- 官方完整 StateMachine/BlendStack/Inertialization、`LocomotionSetup`、Steering/Orientation/StrideWarping、PostProcess 仍未接入新 ABP（Phase3C 缺口）；本次未改它们，不列入 Phase3G 完成声明。

## 5. 验证结论

在本阶段实际 ACF PIE 中，`MovementMode/Stance/MovementState/Gait` 四个根 Chooser 查询字段真实由现有 ACF CMC/AnimInstance 数据提供；正式使用复制并 retarget Context 的 Dense CHT 后，Idle/Walk/Run/Sprint/Stop/Jump/Fall/Land 的数据库选择均与状态一致。`ControlRotation`/TurnInPlace 是单独明确记录的未验证接口缺口。
