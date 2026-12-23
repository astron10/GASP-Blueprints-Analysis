# 07 — State Machine: "State Controller"(实验状态机)

节点: `AnimGraphNode_StateMachine_1`,类型 `Animation|StateMachines|StateController`,位于 AnimGraph(-4320,1856),Pose 输出 → `AnimGraphNode_TwoWayBlend_0`。

## 状态机配置(node 属性)

```json
{
 "stateMachineIndexInClass": 0,
 "maxTransitionsPerFrame": 3,
 "maxTransitionsRequests": 32,
 "bSkipFirstUpdateTransition": true,
 "bReinitializeOnBecomingRelevant": true,
 "bCreateNotifyMetaData": true,
 "bAllowConduitEntryStates": true,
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
  "functionName": "None"
 }
}
```

## 状态(9个)

| 状态(子图名) | 节点 | 内部图文件 |
|---|---|---|
| Idle Loop | AnimStateNode_0 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_0.Idle Loop.json`(1 节点) |
| Transition to Idle Loop | AnimStateNode_1 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_1.Transition to Idle Loop.json`(1 节点) |
| Transition to Locomotion Loop | AnimStateNode_3 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_3.Transition to Locomotion Loop.json`(1 节点) |
| Locomotion Loop | AnimStateNode_4 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_4.Locomotion Loop.json`(1 节点) |
| Transition to In Air Loop | AnimStateNode_6 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_6.Transition to In Air Loop.json`(1 节点) |
| In Air Loop | AnimStateNode_7 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_7.In Air Loop.json`(1 节点) |
|  | AnimStateNode_9 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_9.               .json`(1 节点) |
|  | AnimStateNode_10 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_10.         .json`(1 节点) |
| Idle Break | AnimStateNode_5 | `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateNode_5.Idle Break.json`(1 节点) |

状态内部图普遍只有 1 个 OutputPose 节点(默认空实现)— 实际动画由 LinkedAnimLayer(Moveset 层)在运行时绑定提供,或由 Conduit/转换直接进入 BlendStack(见 05/09/11)。

## Conduit

- `AnimStateConduitNode_0` → `Graphs/AnimGraph.AnimGraphNode_StateMachine_1.State Controller.AnimStateConduitNode_0.Conduit.json`(1 节点)

## 转换(19个)

方向依据:`transitionStart.notifyName`(内容作者设置的序列化数据,非推测)。仅 5 个转换的 notifyName 可解析出方向(T0/T1/T14/T16/T17);其余 14 个(9 个有非方向性 notifyName + 5 个 notifyName=None)方向标为 **UNKNOWN**(MCP 无法遍历状态机节点 Pin,见 00 限制)。

| 转换节点 | 方向 (notifyName) | 优先级 | 混合时长 | BlendMode | 规则图节点数 | 规则图 DSL |
|---|---|---:|---:|---|---:|---|
| AnimStateTransitionNode_0 | Transition: Idle to Locomotion | 1 | 0.20 | HermiteCubic | 2 | ✔ |
| AnimStateTransitionNode_1 | Transition: Locomotion To Idle | 1 | 0.20 | HermiteCubic | 3 | ✔ |
| AnimStateTransitionNode_2 | Transition: Animation Finished | 2 | 0.00 | HermiteCubic | 5 | ✔ |
| AnimStateTransitionNode_3 | Transition: No Valid Anim | 2 | 0.00 | HermiteCubic | 5 | ✔ |
| AnimStateTransitionNode_4 | Transition: State Changed | 1 | 0.20 | HermiteCubic | 7 | ✔ |
| AnimStateTransitionNode_6 | Transition: Idle Break | 1 | 0.20 | HermiteCubic | 3 | ✔ |
| AnimStateTransitionNode_10 | None | 1 | 0.20 | HermiteCubic | 2 | ✔ |
| AnimStateTransitionNode_12 | Pivot! | 1 | 0.20 | HermiteCubic | 12 | ✔ |
| AnimStateTransitionNode_14 | Transition: Grounded to In Air | 1 | 0.20 | HermiteCubic | 3 | ✔ |
| AnimStateTransitionNode_15 | None | 1 | 0.20 | HermiteCubic | 3 | ✔ |
| AnimStateTransitionNode_16 | Transition: In Air to Locomotion | 1 | 0.20 | HermiteCubic | 2 | ✔ |
| AnimStateTransitionNode_17 | Transition: In Air to Idle | 1 | 0.20 | HermiteCubic | 3 | ✔ |
| AnimStateTransitionNode_18 | None | 1 | 0.20 | HermiteCubic | 1 | ✔ |
| AnimStateTransitionNode_19 | Transition: State Changed | 1 | 0.20 | HermiteCubic | 14 | ✔ |
| AnimStateTransitionNode_20 | Transition: Pivot | 1 | 0.20 | HermiteCubic | 11 | ✔ |
| AnimStateTransitionNode_21 | Transition: "Broke" rotation | 2 | 0.20 | HermiteCubic | 16 | ✔ |
| AnimStateTransitionNode_23 | None | 1 | 0.20 | HermiteCubic | 2 | ✔ |
| AnimStateTransitionNode_25 | None | 1 | 0.20 | HermiteCubic | 1 | ✔ |
| AnimStateTransitionNode_26 | Transition: Turn In Place | 1 | 0.20 | HermiteCubic | 9 | ✔ |

## 转换规则图(全部规则的条件表达式见 `08_StateMachine_Graphs.json` 的 rule_graph 节点/连接)

### AnimStateTransitionNode_0

### AnimStateTransitionNode_1

### AnimStateTransitionNode_2

### AnimStateTransitionNode_3

### AnimStateTransitionNode_4

### AnimStateTransitionNode_6

### AnimStateTransitionNode_10

### AnimStateTransitionNode_12

### AnimStateTransitionNode_14

### AnimStateTransitionNode_15

### AnimStateTransitionNode_16

### AnimStateTransitionNode_17

### AnimStateTransitionNode_18

### AnimStateTransitionNode_19

### AnimStateTransitionNode_20

### AnimStateTransitionNode_21

### AnimStateTransitionNode_23

### AnimStateTransitionNode_25

### AnimStateTransitionNode_26
