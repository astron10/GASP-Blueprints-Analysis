# HyperMM_AnimBP_UEFN_Test — 资产结构报告

> 生成时间：2026-12-24（本地，UTC+8）｜引擎：UE 5.9.0-61469031+++UE5+Release-5.9
> 读取方式：AnimBlueprintDslToolset（资产图 DSL 只读回读）+ Editor Python（CDO/生成类/骨骼）+ 引擎头文件核对 + PIE 运行时验证。
> **本文所有"已确认"条目均来自实际资产读取或运行时实测；推断条目单独标注；无法读取的条目明确标注。未对资产做任何修改或保存。**

---

## 1. 资产身份（已确认）

| 项目 | 值 |
|---|---|
| 资产路径 | `/Game/HyperAnimation/HyperMM_AnimBP_UEFN_Test` |
| 资产类 | AnimBlueprint |
| 生成类 | `HyperMM_AnimBP_UEFN_Test_C`（AnimBlueprintGeneratedClass） |
| **Parent Class** | **`/Script/HyperCharacterController.HyperMotionMatchingAnimInstance`**（C++ 类，HyperRPGFramework / HyperCharacterController 模块；继承链 `UHyperMotionMatchingAnimInstance → UHyperAnimInstance → UAnimInstance`） |
| **Skeleton** | `/Game/FullSample/GASP/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin` |
| bUseMultiThreadedAnimationUpdate | `true`（Thread Safe Update 启用；更新逻辑位于 C++ `NativeThreadSafeUpdateAnimation`） |

---

## 2. AnimGraph 完整结构（已确认，DSL 只读回读）

实际资产图的 DSL 规范化输出（原样引用）：

```lisp
(animgraph `AnimGraph`
  (bind MotionMatching_0 (`MotionMatching` :`BlendTime` 0.5 :`BlendOption` HermiteCubic
      :`bShouldFilterNotifies` true :`MaxBlendInTimeToOverrideAnimation` 0.03
      :`PlayerDepthBlendInTimeMultiplier` 1.1))
  (bind PoseSearchHistoryCollector_0 (`PoseSearchHistoryCollector`
      :`Source` MotionMatching_0
      :`TransformTrajectory` (`PropertyAccess|Trajectory`)
      :`SamplingInterval` 0.0
      :`CollectedBones` [foot_r foot_l thigh_r thigh_l spine_05 pelvis]
      :`CollectedCurves` [Phase]
      :`RootBoneRecoveryTime` 0.3))
  (bind OffsetRootBone_0 (`OffsetRootBone`
      :`Source` PoseSearchHistoryCollector_0
      :`RotationMode` Accumulate :`TranslationHalflife` 0.2 :`RotationHalfLife` 0.0
      :`MaxTranslationError` 30.0 :`MaxRotationError` 45.0))
  (bind Root_0 (`Root` :`Result` OffsetRootBone_0)))

(blendstack `AnimGraph/MotionMatching_0`
  (bind BlendStackInput_0 (`BlendStackInput`))
  (bind BlendStackResult_0 (`BlendStackResult` :`Result` BlendStackInput_0)))
```

### 2.1 节点清单与连接（已确认）

图内共 **4 个节点**（编辑器图对象另含 Root 输出节点，共 4 个 UEdGraphNode，通过 BlueprintToolset.FindNodes 验证）：

| # | 图内节点名 | 节点类（编辑器 / 运行时） | 连接 |
|---|---|---|---|
| 1 | `MotionMatching_0` | `AnimGraphNode_MotionMatching` / `FAnimNode_MotionMatching`（BlendStack 系） | 输出 Pose → `PoseSearchHistoryCollector_0.Source` |
| 2 | `PoseSearchHistoryCollector_0` | `AnimGraphNode_PoseSearchHistoryCollector` / `FAnimNode_PoseSearchHistoryCollector` | Source←MotionMatching；输出 → `OffsetRootBone_0.Source` |
| 3 | `OffsetRootBone_0` | `AnimGraphNode_OffsetRootBone` / `FAnimNode_OffsetRootBone` | Source←Collector；输出 → `Root_0.Result` |
| 4 | `Root_0` | `AnimGraphNode_Root` / Output Pose（Result pose） | Result←OffsetRootBone |

**执行链（与预期完全一致，已确认）：**

```
MotionMatching → PoseSearchHistoryCollector → OffsetRootBone → Root
```

### 2.2 MotionMatching 节点配置（已确认）

| 属性 | 值 | 说明 |
|---|---|---|
| `Database`（节点静态属性） | **None** | 节点本身不持有数据库；数据库在运行时由回调注入（见 §3） |
| `BlendTime` | 0.5 | |
| `BlendOption` | HermiteCubic | |
| `bShouldFilterNotifies` | true | |
| `MaxBlendInTimeToOverrideAnimation` | 0.03 | |
| `PlayerDepthBlendInTimeMultiplier` | 1.1 | |
| BlendStack 子图 | 存在 | `AnimGraph/MotionMatching_0`：`BlendStackInput_0 → BlendStackResult_0`（每个匹配姿态经由 BlendStack 播放） |
| 其余（PoseJumpThresholdTime / PoseReselectHistory / SearchThrottleTime / PlayRate / bShouldSearch 等） | 引擎默认 | DSL 未输出即默认值；`bShouldSearch=true`（节点对象实测） |

### 2.3 PoseSearchHistoryCollector 配置（已确认）

| 属性 | 值 |
|---|---|
| `Source` | MotionMatching_0 |
| `TransformTrajectory` | **`PropertyAccess|Trajectory`**（PropertyAccess 绑定，见 §4） |
| `SamplingInterval` | 0.0（每帧收集，跟随 AnimInstance::Trajectory 的更新频率） |
| `CollectedBones` | `foot_r, foot_l, thigh_r, thigh_l, spine_05, pelvis` |
| `CollectedCurves` | `Phase` |
| `RootBoneRecoveryTime` | 0.3 |

### 2.4 OffsetRootBone 配置（已确认）

| 属性 | 值 |
|---|---|
| `Source` | PoseSearchHistoryCollector_0 |
| `RotationMode` | Accumulate |
| `TranslationHalflife` | 0.2 |
| `RotationHalfLife` | 0.0 |
| `MaxTranslationError` | 30.0 |
| `MaxRotationError` | 45.0 |

C++ 侧对应默认值一致：`OffsetRootTranslationHalfLife=0.2`、`OffsetRootTranslationRadius=300`、`bOffsetRootBoneEnabled=True`。

---

## 3. 节点函数绑定（运行时行为已确认）

UE 5.9 中动画节点函数绑定存放在 `FAnimNode_Base`（`InitialUpdateFunction / BecomeRelevantFunction / UpdateFunction`，FAnimNodeFunctionRef）与 `UAnimGraphNode_MotionMatching`（`OnMotionMatchingStateUpdatedFunction`，FMemberReference，"On Motion Matching State Updated"）。本资产：

| 绑定槽位 | 绑定函数 | 证据等级 |
|---|---|---|
| MotionMatching 节点 Update 路径 | `UHyperMotionMatchingAnimInstance::Update_MotionMatching` | **运行时实测**：PIE 日志出现 `HyperMM: Update_MotionMatching callback called, databases=1`（C++ 内 5 行限次日志） |
| MotionMatching 节点 On Motion Matching State Updated（状态更新后 = 选择后） | `UHyperMotionMatchingAnimInstance::Update_MotionMatching_PostSelection` | **运行时实测**：`HyperMM: PostSelection callback called, valid=true selected=PSD_Dense_Stand_Run_Loops` |
| 资产名表交叉验证 | `Update_MotionMatching`、`Update_MotionMatching_PostSelection`、`OnMotionMatchingStateUpdatedFunction` 均存在于 uasset 名称表 | 静态佐证 |

**说明**：FMemberReference 的 `MemberName/MemberParent` 字段受保护，Editor Python 无法直接读取（已标注为受限项）；绑定关系以 uasset 名称表 + 运行时日志双重证据确认。

**数据库注入链路（已确认运行时生效）：**

```
Update_MotionMatching:
  bUseDenseDB=true → DenseDatabaseChooser  → 资产中为 None
  → 回退 FallbackDatabases = [PSD_Dense_Stand_Run_Loops]
  → UMotionMatchingAnimNodeLibrary::SetDatabasesToSearch(node, [1 个数据库], Get_MMInterruptMode())
  → PIE 日志: databases=1
Update_MotionMatching_PostSelection:
  GetMotionMatchingSearchResult → CurrentSelectedDatabase = PSD_Dense_Stand_Run_Loops（valid=true，全程稳定）
```

---

## 4. PropertyAccess / Trajectory 绑定（已确认）

| 项 | 值 |
|---|---|
| 绑定引用 | `PropertyAccess|Trajectory`（DSL 回读原样） |
| 目标属性 | `UHyperMotionMatchingAnimInstance::Trajectory`（`FTransformTrajectory`，BlueprintReadOnly，Transient）——成员存在于 C++ 头文件 |
| 运行时验证 | PIE 中 PoseSearchHistoryCollector 每帧收到 **46 采样点**（30 历史 + 1 当前 + 15 预测）非空轨迹，无 `PoseHistory has no trajectory` 警告 |
| **`TransformTrajectory 是否绑定到 PropertyAccess|Trajectory`** | **是（已确认）** |

> 绑定的内部序列化路径字符串（PropertyAccess 库内部存储）无法通过现有工具导出（受限项），上表以 DSL 引用 + C++ 成员 + 运行时数据流三重证据确认其有效性。

---

## 5. Class Defaults（生成类 CDO，Editor Python 实测读取）

| 属性 | 值 |
|---|---|
| `bUseDenseDB` | True |
| `DenseDatabaseChooser` | None |
| `SparseDatabaseChooser` | None |
| `FallbackDatabases` | `[/Game/FullSample/GASP/UEFN_Mannequin/Animations/MotionMatchingData/Databases/Dense/PSD_Dense_Stand_Run_Loops]` |
| `MMDatabaseLOD` | 0 |
| `bEnableIK` | True（仅默认值；AnimGraph 中无 IK 节点，见 §7） |
| `bOffsetRootBoneEnabled` | True |
| `bUseExperimentalStateMachine` | False |
| `PoseHistoryName` | `PoseHistory` |
| `TraversalCurveName` | `MovingTraversal` |
| `OffsetRootTranslationHalfLife` | 0.2 |
| `OffsetRootTranslationRadius` | 300.0 |
| `TurnInPlaceMaxAngle` | 45.0 |
| `SpinTransitionAngle` | 130.0 |
| `HeavyLandSpeedThreshold` | 700.0 |
| `MovementDirectionBias` | LeftFootForward |
| `TrajectoryGenerationData_Idle` | `MaxControllerYawRate=100`，`RotateTowardsMovementSpeed=0`，`BendVelocityTowardsAcceleration=0`，无重映射曲线 |
| `TrajectoryGenerationData_Moving` | `MaxControllerYawRate=0`（不限制），`RotateTowardsMovementSpeed=0`，`BendVelocityTowardsAcceleration=0`，无重映射曲线 |

---

## 6. 数据库资产（已确认）

| 资产 | 状态 |
|---|---|
| `PSD_Dense_Stand_Run_Loops`（本 AnimBP 实际使用，FallbackDatabases 唯一条目） | **有效**：PIE 中 `BuildIndex From Cache` 成功，运行时全程被选中（valid=true） |
| `PSD_SM_LocoLoops`（同目录，本 AnimBP **未使用**） | ⚠️ 引擎报错：`LogPoseSearch: Error: ... PSD_SM_LocoLoops BuildIndex Failed because of invalid Schema` |
| `PSD_SM_LocoTransitions`（同目录，本 AnimBP **未使用**） | ⚠️ 引擎报错：`LogPoseSearch: Error: ... PSD_SM_LocoTransitions BuildIndex Failed because of invalid Schema` |

> 两个报错的数据库属于 GASP FullSample 遗留资产，不影响当前 AnimBP 的运行（未被引用）；已在 Runtime_Diagnostic_Report 中记录。

---

## 7. 功能项核查表

| 功能 | 状态 | 依据 |
|---|---|---|
| Motion Matching | **已配置** | MotionMatching_0 节点 + 运行时数据库注入 + 选择成功 |
| PoseSearchHistoryCollector | **已配置** | PoseSearchHistoryCollector_0，6 骨骼 + Phase 曲线，RootBoneRecoveryTime=0.3 |
| OffsetRootBone | **已配置** | OffsetRootBone_0（RotationMode=Accumulate） |
| BlendStack | **已配置**（MotionMatching 节点内置 BlendStack，子图 `AnimGraph/MotionMatching_0`） | DSL 回读 |
| 状态机（State Machine） | **未配置** | AnimGraph 无状态机节点（DSL 全量回读） |
| Linked Anim Layers | **未配置** | 图中无 LinkedAnimLayer 节点 |
| Steering | **未配置** | 图中无 Steering 节点 |
| Orientation Warping | **未配置** | 图中无 OrientationWarping 节点（C++ 头文件 include 了该类型但资产未使用） |
| IK（Foot/Hand Placement） | **未配置**（AnimGraph 层） | 图中无 IK 节点；C++ 默认值 `bEnableIK=True` 未被资产使用 |
| Motion Warping | AnimGraph **未配置**；角色组件层存在 `MotionWarpingComponent` | 图中无 MotionWarping 节点；组件清单实测 |

---

## 8. 无法读取 / 受限项（如实标注）

| 项 | 原因 | 替代证据 |
|---|---|---|
| FMemberReference 序列化字段（MemberName/MemberParent 精确值） | Editor Python 反射保护 | uasset 名称表 + 运行时回调日志双重确认绑定成立 |
| `FAnimNodeFunctionRef`（InitialUpdate/BecomeRelevant/Update 三个折叠属性）的精确值 | FoldProperty 编辑器专用数据，Python 反射不可读 | 同上 |
| PropertyAccess 绑定的内部路径字符串 | PropertyAccess 编译库内部数据 | 运行时数据流验证（collector 每帧收到 46 点轨迹） |
| BlendStack `MaxActiveBlends` | DSL 回读未输出（默认值不打印） | 引擎默认（节点类型 Schema 参数存在） |
| PSD_Dense_Stand_Run_Loops 内部 Schema/索引细节 | 未进行数据库内部结构导出 | 运行时 BuildIndex From Cache 成功 + 全程可选中 |

---

## 9. 读取工具与方法（复现用）

1. `AnimBlueprintToolset.AnimBlueprintDslToolset.Read`（scope=""）— AnimGraph/BlendStack 全量 DSL（只读）。
2. `BlueprintToolsets.BlueprintToolset.GetGraph` + `FindNodes` — 图节点对象路径（4 节点）。
3. Editor Python（`editor_toolset...execute_python`）— `load_asset` → `generated_class()` → `get_default_object` 读 CDO；`TargetSkeleton` 读骨骼；`AnimGraph.AnimGraphNode_MotionMatching_0` 节点对象读 `Node.BlendTime/bShouldSearch/Database`。
4. uasset 名称表检索（PowerShell 二进制字符串扫描，只读）— 交叉验证函数引用。
5. PIE 运行时验证（MMRuntimeTest_Character 地图，HyperCharacter_0）— 回调日志 + CurrentSelectedDatabase + Trajectory 数据流。
6. 引擎头文件核对（`AnimNode_MotionMatching.h`、`AnimNode_BlendStack.h`、`AnimNodeBase.h`、`PoseSearchTrajectoryLibrary.h`）— UE 5.9 API 与绑定机制确认。

**本报告未修改、未保存目标 AnimBP 及任何动画资产。**
