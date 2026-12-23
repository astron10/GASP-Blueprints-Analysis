# 12 — IK / Warping / RootMotion(按实际节点确认)

## 骨骼控制与扭曲节点(AnimGraph 及 BlendStack 内,全部实测)

| 功能 | 节点 | 位置/所在图 | 输入来源 |
|---|---|---|---|
| Leg IK | `AnimGraphNode_LegIK_0`(LegIK)| AnimGraph(3801,1200)| LocalToComponent_1 → 主姿势链 |
| Foot Placement | `AnimGraphNode_FootPlacement_0` | AnimGraph(3343,1200)| Plant/Interpolation Settings 变量(`FootPlacementPlantSettings` 等,Update_CVarDrivenVariables/Get_FootPlacement* 提供)|
| Hand IK | `AnimGraphNode_TwoBoneIK_2`(Bone: hand_l)| AnimGraph(-144,912)| LocalToComponent_2 分支;`Hand L IK Alpha`/`Enable IK` 变量 |
| Steering(转向扭曲)| `AnimGraphNode_Steering_0/1` ×2 组 | 两个 BlendStack 图内 | `Get_DesiredFacing`(EnableSteering 函数)+ 当前 BlendStack 动画/时间 |
| Orientation Warping | `AnimGraphNode_OrientationWarping_1` ×2 | 两个 BlendStack 图内 | 当前动画曲线 + `LastNonZeroVelocity` |
| Reset Root Transform | `AnimGraphNode_ResetRoot_0` ×2 | 两个 BlendStack 图内 | — |
| Offset Root Bone | `AnimGraphNode_OffsetRootBone_0` | AnimGraph(2627,1200)| `Offset Root Bone Enabled` / `Offset Root Translation Radius` / Get_OffsetRoot* 函数族 |
| Inertialization | `AnimGraphNode_Inertialization_0/1` | AnimGraph | 上半身支链混合 |
| Dead Blending | `AnimGraphNode_DeadBlending_0` | AnimGraph(-1659,240)| MM/BlendStack 输出 |
| Layered Blend Per Bone | `AnimGraphNode_LayeredBoneBlend_0` | AnimGraph(-1408,928)| UseCachedPose(Locomotion)+ Slot 分支 |
| Aim Offset | `AnimGraphNode_BlendSpacePlayer_1`(BS_Neutral_AO_Stand)+ K2Node_Get_AOValue | AnimGraph | `Get_AOValue`/`Get_AO_Yaw`/`FromRotatorToAimOffset`/`Max Rotation Error` |
| Control Rig | **无**(114 图中无 ControlRig 节点)| — | — |

## Root Motion

- CDO/AnimInstance 层的 RootMotion 设置见 `01_Asset_Settings.md` CDO JSON(`Root Motion from Montages` 等);组件侧遍历使用 Root Motion 蒙太奇。
- `ResetRootTransform`(BlendStack 内)在扭曲后重置根变换 — 与 MM 移动解耦的标准做法。

## 与 Motion Matching / Traversal 的关系

- BlendStack 内 **Steering + OrientationWarping** 直接服务 MM 步态转向(输入=当前 MM 选中的动画资产 + DesiredFacing)。
- `FootPlacement` 服务 MM 落脚锁定(TraversaL 落地后 `JustLanded_*`/`PlayLand` 处理)。
- 遍历期间组件切换 `MOVE_Flying`,AnimBP 经 `MovementMode` 变量感知;结束后 `JustTraversed()` 曲线判定恢复。