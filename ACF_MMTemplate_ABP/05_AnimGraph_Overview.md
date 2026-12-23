# 05 — AnimGraph 总览(根动画图)

- 文件: `Graphs/AnimGraph.json` | 43 节点 | 完整属性: `06_AnimGraph_Nodes.json`(含 `node_properties`)
- AnimGraph 的 `read_graph_dsl` 返回空(动画节点不生成 DSL)— 节点/Pin/连接以原始数据完整保存。

## 节点清单(按类型)

| 节点 | 类型 | 位置 |
|---|---|---|
| AnimGraphNode_Root_0 | Misc.|OutputPose | 5111,1104 |
| AnimGraphNode_PoseSearchHistoryCollector_0 | PoseSearch|PoseHistory | 4452,1200 |
| AnimGraphNode_OffsetRootBone_0 | Misc.|OffsetRootBone | 2627,1200 |
| AnimGraphNode_LocalToComponentSpace_1 | Animation|ConvertSpaces|LocalToComponent | 3072,1200 |
| AnimGraphNode_ComponentToLocalSpace_1 | Animation|ConvertSpaces|ComponentToLocal | 4120,1200 |
| AnimGraphNode_LegIK_0 | Animation|SkeletalControls|LegIK | 3801,1200 |
| AnimGraphNode_ApplyMeshSpaceAdditive_2 | Animation|Blends|ApplyMeshSpaceAdditive | -2755,155 |
| AnimGraphNode_MotionMatching_0 | PoseSearch|MotionMatching | -3723,155 |
| AnimGraphNode_ApplyMeshSpaceAdditive_0 | Animation|Blends|ApplyMeshSpaceAdditive | -1405,155 |
| AnimGraphNode_BlendListByBool_0 | Animation|Blends|BlendPosesbybool | -2003,240 |
| AnimGraphNode_IdentityPose_1 | Animation|Poses|AdditiveIdentityPose | -2282,587 |
| AnimGraphNode_BlendSpacePlayer_1 | Animation|BlendSpaces|BlendspacePlayer'BS_Neutral_AO_Stand' | -2385,224 |
| AnimGraphNode_DeadBlending_0 | Animation|Misc.|DeadBlending | -1659,240 |
| AnimGraphNode_BlendSpacePlayer_0 | Animation|BlendSpaces|BlendspacePlayer'BS1D_Additive_Lean_Run' | -3158,224 |
| AnimGraphNode_FootPlacement_0 | Animation|SkeletalControls|FootPlacement | 3343,1200 |
| AnimGraphNode_TwoWayBlend_1 | Animation|Blends|TwoWayBlend | -3472,608 |
| AnimGraphNode_TwoWayBlend_0 | Animation|Blends|TwoWayBlend | -3936,1872 |
| AnimGraphNode_StateMachine_1 | Animation|StateMachines|StateController | -4320,1856 |
| AnimGraphNode_BlendStack_0 | Animation|BlendStack|BlendStack | -4320,2000 |
| AnimGraphNode_BlendListByBool_1 | Animation|Blends|BlendPosesbybool | 4787,1168 |
| AnimGraphNode_LinkedAnimLayer_4 | Animation|LinkedAnimGraphs|ACF_Moveset_ALI-MovesetSwimming | 4525,1474 |
| AnimGraphNode_LinkedAnimLayer_5 | Animation|LinkedAnimGraphs|ACF_Overlay_ALI-OverlayUpperBody | -771,-32 |
| AnimGraphNode_SaveCachedPose_2 | Animation|CachedPoses|Savecachedpose'Locomotion' | -512,-16 |
| AnimGraphNode_UseCachedPose_1 | Animation|CachedPoses|Usecachedpose'Locomotion' | -2160,1088 |
| AnimGraphNode_UseCachedPose_3 | Animation|CachedPoses|Usecachedpose'Locomotion' | -2160,928 |
| AnimGraphNode_SaveCachedPose_1 | Animation|CachedPoses|Savecachedpose'UpperbodyLowerbodySplit' | 448,928 |
| AnimGraphNode_Slot_0 | Animation|Montage|Slot'UpperBody' | -1856,1072 |
| AnimGraphNode_LayeredBoneBlend_0 | Animation|Blends|Layeredblendperbone | -1408,928 |
| AnimGraphNode_Inertialization_0 | Animation|Misc.|Inertialization | -1632,1072 |
| AnimGraphNode_Slot_3 | Animation|Montage|Slot'DefaultSlot' | -1088,912 |
| AnimGraphNode_UseCachedPose_0 | Animation|CachedPoses|Usecachedpose'UpperbodyLowerbodySplit' | 2212,1200 |
| AnimGraphNode_Inertialization_1 | Animation|Misc.|Inertialization | -864,928 |
| AnimGraphNode_LinkedAnimLayer_2 | Animation|LinkedAnimGraphs|ACF_Riding_ALI-RidingState | -1605,-32 |
| AnimGraphNode_Slot_1 | Animation|Montage|Slot'LowerBody' | -1357,-32 |
| AnimGraphNode_BlendListByBool_4 | Animation|Blends|BlendPosesbybool | -1095,-16 |
| AnimGraphNode_LinkedAnimLayer_6 | Animation|LinkedAnimGraphs|ACF_Overlay_ALI-OverlayAimOffset | -672,912 |
| K2Node_CallFunction_2 | Math|Vector2D|BreakVector2D | -672,1056 |
| K2Node_CallFunction_0 | AimOffset|Get_AOValue | -672,1152 |
| AnimGraphNode_Slot_2 | Animation|Montage|Slot'UpperBody_Add' | -1824,912 |
| AnimGraphNode_LocalToComponentSpace_2 | Animation|ConvertSpaces|LocalToComponent | -368,928 |
| AnimGraphNode_ComponentToLocalSpace_2 | Animation|ConvertSpaces|ComponentToLocal | 160,928 |
| AnimGraphNode_TwoBoneIK_2 | Animation|SkeletalControls|TwoBoneIK-Bone:hand_l | -144,912 |
| K2Node_VariableGet_24 | |GetMaxRotationError | 2464,1584 |

## 姿势主流程(依据 Pose Link 连接,见 `Graphs/AnimGraph.json` links)

```
LinkedAnimLayer_4 (MovesetSwimming) ┐
StateMachine(“State Controller”)    ┤
BlendStack_0(内部图30节点)          ┼→ TwoWayBlend_0 → LocalToComponent_1 → LegIK_0 → FootPlacement_0
TwoWayBlend_1                       ┘        → ComponentToLocal_1
                    → BlendListByBool_1(UseExperimentalStateMachine 分支)
                    → PoseSearchHistoryCollector_0(PoseHistory 采集)
                    → UseCachedPose_0(UpperbodyLowerbodySplit) → OffsetRootBone_0
                    → … → AnimGraphNode_Root_0(最终输出)

上半身支链(坐标 y≈912-1200 右侧):
UseCachedPose_1/3 (Locomotion) → Slot(UpperBody / DefaultSlot / UpperBody_Add / LowerBody)
  + Inertialization_0/1 + LayeredBoneBlend_0 + LinkedAnimLayer_5/6 (OverlayUpperBody/OverlayAimOffset)
  + ApplyMeshSpaceAdditive_0/2 + BlendListByBool_0/4 + DeadBlending_0
  + BlendSpacePlayer(BS1D_Additive_Lean_Run / BS_Neutral_AO_Stand) + TwoWayBlend_1 + IdentityPose_1
  + K2Node_Get_AOValue(AimOffset 值)+ LocalToComponent_2 → TwoBoneIK_2(hand_l 手部IK)→ ComponentToLocal_2
```

> 精确的每一条 Pose 边(62 条全蓝图 Pose Link)在 `14_Graph_Connections.md`(kind=pose 行)与 `Graphs/*.json` 的 `links` 数组中,本节为导航摘要。

## AnimGraph 中引用的动画资产(节点类型内嵌)

- `BS_Neutral_AO_stand`(BlendSpace,AO 站立)— AnimGraphNode_BlendSpacePlayer_1
- `BS1D_Additive_Lean_Run`(BlendSpace1D,加性倾斜)— AnimGraphNode_BlendSpacePlayer_0
- Blend Profile 引用:`SK_UEFN_Mannequin:FastFeet+Root_Weight`(MotionMatching 节点 blendProfile,见 09)
