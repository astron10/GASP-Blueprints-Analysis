# 09 — Motion Matching 深读

## MotionMatching 节点(AnimGraphNode_MotionMatching_0,类型 PoseSearch|MotionMatching)

### 完整节点配置(get_properties 实测)

```json
{
 "blendParameters": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "blendParametersDeltaThreshold": 0,
 "groupName": "None",
 "groupRole": "ExclusiveAlwaysLeader",
 "bOverridePositionWhenJoiningSyncGroupAsLeader": true,
 "blendspaceUpdateMode": "InitialOnly",
 "method": "DoNotSync",
 "bIgnoreForRelevancyTest": false,
 "database": "None",
 "blendTime": 0.5,
 "blendProfile": {
  "refPath": "/Game/FullSample/GASP/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.SK_UEFN_Mannequin:FastFeet+Root_Weight"
 },
 "blendOption": "HermiteCubic",
 "poseJumpThresholdTime": {
  "min": 0,
  "max": 0
 },
 "poseReselectHistory": 0.30000001192092896,
 "searchThrottleTime": 0,
 "playRate": {
  "min": 0.8500000238418579,
  "max": 1.149999976158142
 },
 "playRateMultiplier": 1,
 "bUseInertialBlend": false,
 "bResetOnBecomingRelevant": true,
 "bShouldSearch": true,
 "bShouldUseCachedChannelData": false,
 "eventToSearch": {
  "eventTag": {
   "tagName": "None"
  },
  "timeToEvent": 0,
  "bEnablePoseFilters": false,
  "bUsePlayRateRangeOverride": true,
  "playRateRangeOverride": {
   "min": 1,
   "max": 1
  }
 },
 "availabilities": [],
 "bValidateResultAgainstAvailabilities": true,
 "bKeepInteractionAlive": false,
 "bEnableWarp": false,
 "bWarpUsingRootBone": true,
 "warpingTranslationRatio": 1,
 "warpingRotationRatio": 1,
 "onMotionMatchingStateUpdated": {
  "className": "None",
  "functionName": "OnStateExit"
 },
 "perSampleGraphPoseLinks": [],
 "bShouldFilterNotifies": true,
 "stitchDatabase": "None",
 "stitchBlendTime": 0.10000000149011612,
 "stitchBlendMaxCost": 100,
 "maxActiveBlends": 4,
 "bStoreBlendedPose": true,
 "notifyRecencyTimeOut": 0.20000000298023224,
 "maxBlendInTimeToOverrideAnimation": 0.029999999329447746,
 "playerDepthBlendInTimeMultiplier": 1.100000023841858,
 "initialUpdateFunction": {
  "className": "None",
  "functionName": "None"
 },
 "becomeRelevantFunction": {
  "className": "None",
  "functionName": "None"
 },
 "updateFunction": {
  "className": "None",
  "functionName": "Update_MotionMatching"
 }
}
```

### 关键配置解读(字段级)

| 字段 | 值 | 含义 |
|---|---|---|
| database | None | 节点级未固定 → 运行时经 `Current Selected Database`(CHT_PoseSearchDatabases Chooser,按 LOD/Dense-Sparse 选择) |
| blendProfile | `SK_UEFN_Mannequin:FastFeet+Root_Weight` | 骨架混合配置文件 |
| blendTime / blendOption | 0.5 / HermiteCubic | 进入混合 |
| poseReselectHistory | 0.30000001192092896 | 姿势重选历史窗口 |
| playRate | {"min":0.8500000238418579,"max":1.149999976158142} | 播放速率范围(动态播放率)|
| notifyRecencyTimeOut | 0.20000000298023224 | 通知新近度超时(Get_MMNotifyRecencyTimeOut 覆盖) |
| maxBlendInTimeToOverrideAnimation | 0.029999999329447746 | 覆盖动画的最大混合进入时间 |
| maxActiveBlends / bStoreBlendedPose | 4 / true | BlendStack 活动 blend 上限 |
| bUseInertialBlend / bResetOnBecomingRelevant | false / true | 惯性混合/相关重置 |
| bEnableWarp / bWarpUsingRootBone / warping ratios | false / true / 1,1 | 节点级扭曲开关(实际扭曲由 BlendStack 内 Steering/OrientationWarping 节点完成)|
| updateFunction | {"className":"None","functionName":"Update_MotionMatching"} | 每帧更新回调 → `Update_MotionMatching` 函数 |
| onMotionMatchingStateUpdatedFunction | Update_MotionMatching_PostSelection | 状态更新后回调 |
| eventToSearch | {"eventTag":{"tagName":"None"},"timeToEvent":0,"bEnablePoseFilters":false,"bUsePlayRateRangeOverride":true,"playRateRangeOverride":{"min":1,"max":1}} | 事件驱动搜索(未启用) |

### 节点 Pin

- IN `NotifyRecencyTimeOut`:Float (single-precision) = 0.200000 (未连接)
- IN `BlendTime`:Float (single-precision) = 0.500000 (未连接)
- OUT `Pose`:Pose Link Structure → AnimGraphNode_ApplyMeshSpaceAdditive_2

## MotionMatching 内部 BlendStack 图(AnimationBlendStackGraph_0,24 节点)

文件: `Graphs/AnimGraph.AnimGraphNode_MotionMatching_0.AnimationBlendStackGraph_0.json`

```
BlendStackInput → LocalToComponent → [Steering_1 ← GetCurrentBlendStackAnimAsset/Time + Get_DesiredFacing + ContainsItem(LastNonZeroVelocity…)]
                                → [Steering_0 ← GetCurrentBlendStackAnimAsset/Time + Get_DesiredFacing]
                → OrientationWarping_1 ← (当前动画资产/时间 + 曲线值)
                → ResetRoot_0 → ComponentToLocal → BlendStackResult(OutputPose)
```

即:**每个 BlendStack 内动画先组件空间 Steering(转向修正)→ OrientationWarping(朝向扭曲)→ ResetRootTransform → 回局部空间**。

## 独立 BlendStack 节点(AnimGraphNode_BlendStack_0,30 节点)

文件: `Graphs/AnimGraph.AnimGraphNode_BlendStack_0.AnimationBlendStackGraph_0.json` — 同样的 Steering×2 + OrientationWarping + ResetRoot 管线,另有 `CastToAnimSequence` + `GetCurveValueFromAnimation` + NodeReference:StateMachineBlendStackInput(状态机侧输入引用)。

## 数据库选择与相关函数

- `CHT_PoseSearchDatabases` / `CHT_PoseSearchDatabases_Sparse` + `CHT_AnimationsForStateMachine`(Chooser 表,依赖列表)。
- `Update_MotionMatching` / `Update_MotionMatching_PostSelection`(MM 节点回调,见 04 报告 DSL)。
- `SetBlendStackAnimFromChooser`(56 节点)— 从 Chooser 输出设置 BlendStack 动画。
- `Get_MMBlendTime` / `Get_MMInterruptMode` / `Get_MMNotifyRecencyTimeOut` / `Get_DynamicPlayRate` / `Update_MotionMatching_PostSelection`:MM 参数提供者。
- `Search Cost` / `MM Database LOD` / `Use Dense DB` 变量控制数据库 LOD 与过滤。