# Phase3H — 官方 GASP Locomotion AnimGraph 迁移报告（阻断，未完成）

- 日期：2026-12-25
- 阶段判定：**FAIL / NOT COMPLETED（迁移未落地）**。保留了 Phase3G 已通过验证的 ABP；没有伪报官方完整 AnimGraph 已恢复。
- 备份：`_backup/Phase3H_20261225_PreWork/ABP_HyperUEFN_Player.Phase3G.uasset`、`CHT_PoseSearchDatabases_Dense_HyperUEFN.Phase3G.uasset`。
- 最终 ABP SHA256：`4FBBC8AF2A6C11173E10DA07115A0FC12EC57BFDC40E7C14E80F1FEA319BE383`（与备份 byte-identical）。

## 1. 读取到的官方真实 AnimGraph 结构

读取官方 `/Game/Blueprints/SandboxCharacter_CMC_ABP` 整资产 DSL（`AnimBlueprintDslToolset.Read scope=""`）：**40,297 字符、324 行、4 个顶层 entry**：

1. `AnimGraph`
2. `statemachine State Controller`（含状态/Conduit/Transition Rules）
3. `blendstack AnimGraph/BlendStack_3`（官方 BlendStack 内部图）
4. `blendstack AnimGraph/MotionMatching_0`（官方 MotionMatching 内部 BlendStack图，含 Orientation Warping/Steering）

官方 AnimGraph 外部结构（已完整读出）：

- `MotionMatching_0`：NotifyRecencyTimeOut=`Get_MMNotifyRecencyTimeOut`、BlendTime=`Get_MMBlendTime`、BlendProfile=`SK_UEFN_Mannequin:FastFeet+Root_Weight`、BlendOption=HermiteCubic、PlayRate struct(Min .85 Max 1.15)、bShouldFilterNotifies=true、MaxBlendInTimeToOverrideAnimation=.03、PlayerDepthBlendInTimeMultiplier=1.1。
- `StateMachine_2`：Machine=`State Controller`，bAllowConduitEntryStates=true
- `Inertialization_1`（Source=StateMachine_2）
- `BlendStack_3`（AnimationAsset/Time/Loop/BlendTime/BlendProfile via `BlendStackInputs.<field>`，BlendOption=QuadraticInOut，MirrorDataTable=`MDT_UEFN_Mannequin`，bShouldFilterNotifies=true）
- `TwoWayBlend_2`（A=Inertialization_1，B=BlendStack_3，bAlwaysUpdateChildren=true，Alpha=1.0）
- `BlendListByInt_0`（BlendPose_0=MotionMatching_0，BlendPose_1=TwoWayBlend_2，ActiveChildIndex=`LocomotionSetup`，BlendTime [0.0 0.0]，BlendType Linear）
- `PoseSearchHistoryCollector_0`（Source=`ComponentToLocalSpace_2`、TransformTrajectory=`PropertyAccess|Trajectory`、SamplingInterval 0、CollectedBones foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis、CollectedCurves Phase、RootBoneRecoveryTime .3）
- `Root_0`（Result=PoseSearchHistoryCollector_0）
- 官方 Transition Rules 中实际包含 `ShouldTurnInPlace`、`IsPivoting`、`NoValidAnim`、`IsAnimationAlmostComplete`、`EnableSteering`、`NotifyTransition_Re-Transition`、`NotifyTransition_ToLoop`、`NotifyTransition_ToLoop`、`Get_DynamicPlayRate` 等判断，以及 `BlendStackInputs` 的 `Anim_*`/`StartTime_*`/`Loop_*`/`BlendTime_*`/`BlendProfile_*` 字段（真实匿名结构字段名）；官方还包括 Idle Break→Idle Loop、Re-Enter→Transition to Locomotion、Re-Enter→Transition to Idle、Transition to Idle→Idle Loop、Transition to In Air→In Air Loop、Transition to Locomotion→Locomotion Loop 等 transition 规则。

当前 `ABP_HyperUEFN_Player` 仍为 Phase3G 的 **4 节点最小图**（MotionMatching→PoseSearchHistoryCollector→OffsetRootBone→Root），没有任何上述官方 StateMachine/BlendStack 外部结构（见 `phase3h_ours_whole.dsl` 约 1KB）。

## 2. 尝试写入官方整资产 DSL 的结果（事务性，未落地）

按用户要求，以官方整资产 DSL 为目标直接 `Write` 到现有 ABP（不新建 AnimBP）：

### 尝试 1（未添加官方成员变量）

`Write` 在解析/校验阶段拒绝，返回 `Bad arguments`（未修改资产）：
- `AnimGraph/BlendStack_3`: `BlendStackInputs.Anim_3_CE8F...`、`StartTime_13_...`、`Loop_10_...`、`BlendTime_15_...`、`BlendProfile_30_...` **not a property or function of this Animation Blueprint**
- `AnimGraph/BlendListByInt_0`: `ActiveChildIndex` 绑定 `LocomotionSetup` **not a property**
- 证据：`Evidence/phase3h_try_official_write.out`

### 尝试 2（在内存中给现有 ABP 补官方成员变量后重试）

通过 BlueprintToolset 给当前 ABP 添加（未保存）：
- `BlendStackInputs` 类型 `/Game/Blueprints/Data/S_BlendStackInputs.S_BlendStackInputs`（结构字段 anim/loop/start_time/blend_time/blend_curve/blend_profile/tags）
- `LocomotionSetup` int 0、`NoValidAnim` bool True、`NotifyTransition_ToLoop` bool False、`NotifyTransition_Re` bool False

重新 `Write` 仍被拒绝（未修改资产），这次暴露更难的结构性阻塞（`Evidence/phase3h_add_vars_try_write.out`）：
1. **枚举值不合法**：`[pin-value-rejected] [State Controller/-> Grounded->Conduit] Could not set value "NewEnumerator4" on pin B: 'NewEnumerator4' is not a valid enumerant of '<EHyperMMMovementMode>'`；以及 `In Air->Transition to In Air` 的 `NewEnumerator5`。官方状态机图使用官方 `MovementMode` 枚举值域（含 4/5），当前父类 `UHyperMotionMatchingAnimInstance` 的 `EHyperMMMovementMode` 值域不同；不能改 C++ 父类，故无法原样恢复这些 pin 值。
2. **缺失函数/事件**：`IsAnimationAlmostComplete` 未在当前 ABP 继承链中存在（Idle Break→Idle Loop、Transition to Idle→Idle Loop、Transition to In Air→In Air Loop、Transition to Locomotion→Locomotion Loop 都引用）；`NotifyTransition_Re-Transition` 也不是现有函数/事件。`Get_DynamicPlayRate` 同样不在当前 ABP 继承链中。
3. 即使临时添加成员变量，`CompileBlueprint` 仍为 [] 是因为旧 4 节点图仍完整；**官方 StateMachine 图本身并未应用**，`Write` 返回失败后资产未变。

## 3. 最终资产处理 / 回滚

- 失败尝试新增的临时变量只在编辑器内存，未保存。
- 为确保 Phase3G 有效成果不受污染：关闭编辑器 → 从 `_backup/Phase3H_20261225_PreWork/ABP_HyperUEFN_Player.Phase3G.uasset` 覆盖恢复 → 重启 `-unattended`（pid 17084）。
- 恢复后 SHA256 与备份完全一致；Phase3G Chooser 副本与 CDO 配置保持（`dense_database_chooser=CHT_PoseSearchDatabases_Dense_HyperUEFN`、fallback=[]）。
- 未修改官方 `SandboxCharacter_CMC_ABP` 原资产、官方原 CHT、Skeleton/Mesh/AnimSequence，未做 IK Retarget 或 Retarget，未启用 Mover，未加第二 Mesh/CMC；无 C++ 修改。

## 4. 要完成 Phase3H 还缺少什么（未执行）

- 将官方 StateMachine 的 MovementMode 条件从官方枚举值映射到当前 `EHyperMMMovementMode`（等价适配）或经授权调整 C++ enum；当前不动 C++，不能原样写入官方图。
- 恢复官方 `IsAnimationAlmostComplete`、`NotifyTransition_Re-Transition`、`NotifyTransition_ToLoop`、`NotifyTransition_Re`、`Get_DynamicPlayRate`、`NoValidAnim` 等函数/事件与更新逻辑；官方 EventGraph 的数据更新（BlendStackInputs/LocomotionSetup/ControlRotation/DesiredFacing 等）不在 AnimGraph DSL 中，需要单独迁移官方 EventGraph/函数或做等价实现。
- 恢复并验证官方 State Controller/BlendStack_3/MotionMatching_0 内部 BlendStack（OrientationWarping/Steering）、ResetRootTransform 等。
- 在上述完成前，**Phase3H 的完整官方 AnimGraph / StateMachine / BlendStack 运行时验收均未完成**；不能报告 PASS。
