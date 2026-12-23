# 11 — Animation Layers(Linked Anim Layers / 动画接口)

## AnimGraph 中的 LinkedAnimLayer 节点(4 个,属性实测)

| 节点 | 接口 (interface) | Layer 函数 | instanceClass |
|---|---|---|---|
| AnimGraph.AnimGraphNode_LinkedAnimLayer_4 | `/AscentCombatFramework/CharacterController/ACF_Moveset_ALI.ACF_Moveset_ALI_C` | MovesetSwimming | None(运行时经变量映射绑定)|
| AnimGraph.AnimGraphNode_LinkedAnimLayer_5 | `/AscentCombatFramework/CharacterController/ACF_Overlay_ALI.ACF_Overlay_ALI_C` | OverlayUpperBody | None(运行时经变量映射绑定)|
| AnimGraph.AnimGraphNode_LinkedAnimLayer_2 | `/AscentCombatFramework/CharacterController/ACF_Riding_ALI.ACF_Riding_ALI_C` | RidingState | None(运行时经变量映射绑定)|
| AnimGraph.AnimGraphNode_LinkedAnimLayer_6 | `/AscentCombatFramework/CharacterController/ACF_Overlay_ALI.ACF_Overlay_ALI_C` | OverlayAimOffset | None(运行时经变量映射绑定)|

- `instanceClass = None` + 变量 `Moveset Layers` / `Overlay Layers` / `Rider Layers` / `Current Moveset/Overlay/Rider Instance`:ACF 运行时按装备/坐骑动态选择 Layer 实现类。
- 通知传播:`bReceiveNotifiesFromLinkedInstances=false`,`bPropagateNotifiesToLinkedInstances=false`(全部 4 个节点一致)。

## Layer 函数图(接口定义,模板默认透传/空)

| Layer 函数图 | 节点数 | 结构 |
|---|---:|---|
| HandsIK | 2 | Misc.|OutputPose + Animation|LinkedAnimGraphs|InputPose |
| FeetIK | 2 | Misc.|OutputPose + Animation|LinkedAnimGraphs|InputPose |
| MovesetSwimming | 1 | Misc.|OutputPose |
| LeaningAdditive | 2 | Misc.|OutputPose + Animation|LinkedAnimGraphs|InputPose |
| MovesetAdditives | 1 | Misc.|OutputPose |
| MovesetJumpStartLoopState | 1 | Misc.|OutputPose |
| MovesetFallLoopState | 1 | Misc.|OutputPose |
| MovesetFallLandState | 1 | Misc.|OutputPose |
| MovesetJumpApexState | 1 | Misc.|OutputPose |
| MovesetJumpStartState | 1 | Misc.|OutputPose |
| MovesetPivotState | 1 | Misc.|OutputPose |
| MovesetStopState | 1 | Misc.|OutputPose |
| MovesetLoopState | 1 | Misc.|OutputPose |
| MovesetStartState | 1 | Misc.|OutputPose |
| MovesetIdleState | 1 | Misc.|OutputPose |
| RidingState | 1 | Misc.|OutputPose |
| OverlayAimOffset | 2 | Misc.|OutputPose + Animation|LinkedAnimGraphs|InputPose |
| OverlayUpperBody | 2 | Misc.|OutputPose + Animation|LinkedAnimGraphs|InputPose |

- `HandsIK`/`FeetIK`:InputPose(LinkedInputPose,带 IsEnabled 输出)→ OutputPose(默认 Result 未连接=空)。
- `Moveset*`/`RidingState`:仅 OutputPose(默认空)— 实际姿势由绑定的 Layer ABP(如 `ACF_UnarmedMoveset`)提供。

## Layer 接口与实现资产(依赖列表)

| 接口 | 实现资产(本任务仅记录路径,不导出内部) |
|---|---|
| `ACF_Moveset_ALI` | `ACF_UnarmedMoveset`(默认 Moveset)|
| `ACF_Overlay_ALI` | `ACF_UnarmedOverlay`, `ACF_MMSwordOverlay`, `ACF_MMPistolAdditiveOverlay`, `ACF_MMRifleAdditiveOverlay`, `ACF_BowAdditiveOverlay` |
| `ACF_Riding_ALI` | `ACF_CarRiderLayer`, `ACF_HorseRiderLayer` |
| `ACF_IK_ALI` | `ACF_IKLayer_ABP`(IK 层实现)|