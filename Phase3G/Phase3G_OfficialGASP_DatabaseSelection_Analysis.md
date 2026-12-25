# Phase3G — 官方 GASP Motion Matching 数据库选择机制分析

- 日期：2026-12-25
- 分析对象：ProjectA 中已独立 PIE 成功的 `/Game/Blueprints/SandboxCharacter_CMC_ABP`
- 证据：`Evidence/phase3g_official_cmc_animgraph.dsl`（官方 AnimGraph 读取）、`Evidence/phase3g_cht_dense_dump.txt`、`Evidence/phase3g_cht_dense_bindings.txt`、`Evidence/phase3g_cht_context_detail.txt`
- 约束：仅读取/分析官方已迁移资产，未修改官方 GASP 源、未重审旧 ACF 模板、未改 Skeleton/Mesh、没有 Retarget、没有 C++ 修改。

## 1. 官方 AnimGraph 的实际执行结构（读回的 DSL）

官方 `SandboxCharacter_CMC_ABP` 的 AnimGraph 远不止单个 MotionMatching：

- `MotionMatching_0`：BlendTime=Get_MMBlendTime、NotifyRecencyTimeOut=Get_MMNotifyRecencyTimeOut、BlendProfile=`SK_UEFN_Mannequin:FastFeet+Root_Weight`、PlayRate 0.85–1.15、BlendOption=HermiteCubic 等。
- `StateMachine_2`（State Controller，bAllowConduitEntryStates=true）→ `Inertialization_1`
- `BlendStack_3`（BlendStackInputs，资产由 PropertyAccess 提供）
- `TwoWayBlend_2`（A=Inertialization_1，B=BlendStack_3，Alpha=1.0）
- `BlendListByInt_0`（BlendPose_0=MotionMatching_0，BlendPose_1=TwoWayBlend_2，ActiveChildIndex=PropertyAccess|LocomotionSetup）
- `PoseSearchHistoryCollector_0`：Source=`ComponentToLocalSpace_2`，TransformTrajectory=`PropertyAccess|Trajectory`，CollectedBones=foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis，CollectedCurves=Phase，RootBoneRecoveryTime=0.3
- `Root_0` 来自 `PoseSearchHistoryCollector_0`。MotionMatching 节点内部还有其自己的 Blend Stack Graph（官方注释：内部处理 Orientation Warping 与 Steering）。

官方图注释明确：**Motion Matching 的 PSD 数组在 `Update_MotionMatching` 中通过评估一个 Chooser 资产得到**，Chooser 每帧过滤搜索池，只保留与当前状态相关的数据库；`Update_MotionMatching_PostSelection` 缓存被选数据库供标签逻辑使用。官方还有 StateMachine/BlendStack/Inertialization 组合。当前 `ABP_HyperUEFN_Player` 仅有最小 `MotionMatching→History→OffsetRootBone→Root`，尚无官方完整 StateMachine/BlendStack/Warping；本 Phase3G 只修 Chooser 数据库门控，不重做 Phase3C–3F。

## 2. Dense ChooserTable 的真实内容（不是按名字推断）

`/Game/Characters/UEFN_Mannequin/Animations/MotionMatchingData/CHT_PoseSearchDatabases_Dense`（官方原资产，未改）：

- `get_num_columns=4`, `get_num_rows=7`, `has_fallback=False`
- 4 列均为 `/Script/Chooser.EnumColumn`，input type 均为 `EnumContextProperty`；`get_column_input_binding` 的实际属性链：
  1. `MovementMode`
  2. `Stance`
  3. `MovementState`
  4. `Gait`
- 7 行 `get_row_result_type` 全部为 `/Script/Chooser.NestedChooser`；`get_nested_choosers()` 实际返回 7 个嵌套 ChooserTable：
  1. `Stand Sprint`
  2. `InAir`
  3. `Stand Idles`
  4. `Stand Runs`
  5. `Stand Walks`
  6. `Crouch Moving`
  7. `Crouch Idle`
- 官方根表 `context_data` 为 1 个 `FContextObjectTypeClass`，其 `Class` = `/Game/Blueprints/SandboxCharacter_CMC_ABP.SandboxCharacter_CMC_ABP_C`，Direction=ReadWrite。
- 7 个嵌套表的 `context_data` 均为空（len=0），因此继承根表 Context；官方这张表期望的 Context Object 是 **SandboxCharacter_CMC_ABP_C 这个专门 AnimBP 类**，不是任意 AnimInstance，也不是 Context 结构体。直接把官方原表交给我们的 `ABP_HyperUEFN_Player_C` 会触发 `LogChooser: ... expects an object of type SandboxCharacter_CMC_ABP_C, but ... ABP_HyperUEFN_Player_C` 并返回空结果。

## 3. 官方机制 → 数据/输出 → 当前实现映射

| 官方 GASP 机制 | 所属资产 | 输入数据 | 输出结果 | ProjectA 现有/本阶段对应实现 |
|---|---|---|---|---|
| Motion Matching 数据库选择在 `Update_MotionMatching` 中评估 Chooser | SandboxCharacter_CMC_ABP（官方图注释 + 回调） | `this`（官方 AnimBP 实例）及 `MovementMode/Stance/MovementState/Gait` 等绑定属性 | `TArray<UPoseSearchDatabase*>` 交给 MotionMatching 节点 `SetDatabasesToSearch` | 现有 `UHyperMotionMatchingAnimInstance::Update_MotionMatching` 已有完全同路径：`DenseDatabaseChooser` → `UChooserFunctionLibrary::EvaluateChooserMulti(this, Chooser, UPoseSearchDatabase::StaticClass())`；本阶段只通过改上下文使用它 |
| Dense Chooser 根行门控 | `CHT_PoseSearchDatabases_Dense` | MovementMode、Stance、MovementState、Gait（4 个 Enum Context Property 列） | 选中某一 `NestedChooser`（7 种：Stand Sprint/InAir/Stand Idles/Stand Runs/Stand Walks/Crouch Moving/Crouch Idle） | 使用 Phase3G 复制并 retarget 的 `CHT_PoseSearchDatabases_Dense_HyperUEFN`；列、行、嵌套全部保持原样 |
| 站立/移动/空中/蹲伏子选择 | 7 个嵌套 ChooserTable | 继承根 Context；根表 4 列已限定大类 | 返回对应类别的 UEFN PSD（如 Stand Idles → `PSD_Dense_Stand_Idles` / 落地 DB；Stand Walks → Walk Starts/Loops/Stops/Pivots；Stand Runs → Run Starts/Loops/Stops/Pivots；Stand Sprint → Sprint Starts/Loops/Stops/Pivots；InAir → Jump/Land 等） | 本阶段 PIE 实际验证：Idle→`PSD_Dense_Stand_Idles`；Walk→Walk_Starts→Walk_Loops；Run→Run_Loops（含 Transition_Walk_to_Run）；Sprint→Sprint_Starts→Sprint_Loops；Stop→Run_Stops；Jump→Jumps→Idle_Lands_Light→Idle |
| 普通 Walk 不会搜到 Land 的原因 | Dense Chooser 的全 4 列 + 嵌套路由 | Stance=Stand, MovementState=Moving, Gait=WALK, MovementMode=OnGround → Stand Walks 嵌套表 | 只输出 Walk 相关 PSD 集合；Land 数据库只在 `InAir`/落地路由中返回 | 之前 `bUseStateDrivenFallbackDatabases=False` + 18 个 PSD 无条件 Fallback 使 Land/Turn DB 混入搜索池 → 错误选中；本阶段把 `fallback_databases=[]`，让官方 Dense Chooser 路由生效，PIE 不再在 Walk/Run/Sprint 持续选 Land/Turn |
| 官方完整 StateMachine + BlendStack + Inertialization + `BlendListByInt ActiveChildIndex=LocomotionSetup` | SandboxCharacter_CMC_ABP AnimGraph | 官方 `LocomotionSetup`等 | 选择 MotionMatching / BlendStack 分支与更复杂过渡 | **未包含在本次最小 ABP 图中**；不属本阶段 Chooser 修复，仍是 Phase3C 的后续缺口 |
| 官方 MotionMatching 节点内部 Blend Stack Graph 的 Orientation Warping / Steering | 官方 MotionMatching 节点内部图 | 官方上下文 | 内部姿势调整 | 当前简化节点没有；不属于本阶段修复 |
| 官方 PostSelection 缓存 selected database 的 tags | 官方 Update_MotionMatching_PostSelection + EventGraph | SearchResult.SelectedDatabase / SelectedAnim | CurrentDatabaseTags | 现有 C++ 已写 CurrentSelectedDatabase/Animation/Time/PlayRate，并 GetDatabaseTags 写 CurrentDatabaseTags；本阶段保持 |

## 4. 本次适配前的错误根因（实测）

1. Phase3C 把 `bUseStateDrivenFallbackDatabases=False`、Chooser 为空、`fallback_databases=18` 官方 PSD，C++ 走“FallbackDatabases 全部加入搜索池”。官方 Chooser 的 State/Gait 门控被绕过，18 个 DB 里包含 Land/Turn/Spin 等不相关库，于是 Idle→TurnInPlace、Walk/Run→Land_Walk、Sprint→Land_Run。
2. 直接把官方 Dense CHT 指给 `DenseDatabaseChooser` 会产生 `LogChooser: ... expects an object of type SandboxCharacter_CMC_ABP_C, but an object of type ABP_HyperUEFN_Player_C was passed in.`，返回空数据库。
3. 复制官方 Dense CHT 后，仅改根 `FContextObjectTypeClass.Class` 为我们的 `ABP_HyperUEFN_Player_C`、七个嵌套保持继承，即可通过 Context 类型检查。修复后最终 PIE 日志 `LogChooser: Error` 计数 **0**。

## 5. 官方数据字段与当前 ABP 继承链可用性

- 根 Chooser 的 4 个绑定属性 `MovementMode`、`Stance`、`MovementState`、`Gait` **都是 `UHyperMotionMatchingAnimInstance` 已有 UPROPERTY**，在 ACF PIE 中均有实际更新值（如 `ON_GROUND`/`IN_AIR`、`STAND`、`IDLE`/`MOVING`、`WALK`/`RUN`/`SPRINT`），Chooser 回读成功且无类型错误；这是实际返回 PSD 的实证。
- `ControlRotation` 是 C++ 只读使用的属性（`ShouldTurnInPlace`、AimOffset、TargetRotation 使用），**当前最小 ABP 图没有设置它，PIE 中始终为 0**；TurnInPlace 的主动测试因此未触发。它不是 Chooser 根 4 列的直接输入，但属于官方 TurnInPlace/瞄准接口的缺口，需后续在 Blueprint/ABP 中补 ControlRotation 数据输入（本阶段不修改 C++）。
- 官方完整 AnimGraph 还依赖 StateMachine/BlendStack/`LocomotionSetup` 等，不在当前简化图中；本阶段没有把它们标为已通过。
