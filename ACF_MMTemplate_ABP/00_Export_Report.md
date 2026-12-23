# 00 — Export Report: ACF_MMTemplate_ABP(Animation Blueprint)

## 完成状态: 已导出(只读;未修改/未保存/未迁移任何资产)

| 项 | 值 |
|---|---|
| 目标资产 | `/Game/FullSample/GASP/Blueprints/ACF_MMTemplate_ABP` |
| 资产类型 | Animation Blueprint(`ACF_MMTemplate_ABP_C`)|
| 父类 | `/Script/CharacterController.ACFAnimInstance`(ACF 原生)|
| Skeleton | `SK_UEFN_Mannequin` |
| 引擎 | UE 5.8.2-56702186+++UE5+Release-5.8(日志确认)|
| MCP | unreal connector @ 127.0.0.1:8000/mcp(手动客户端 + ProgrammaticToolset 批量,沿用上次任务配置)|
| 导出时间 | 2026-12-23T14:32:58.402Z |

## 完整性统计(第十二阶段)

| # | 统计项 | 数值 | 校验方式 |
|---|---|---|---|
| 1 | Graph 总数 | 114 | `list_graphs`(含 AnimGraph 嵌套子图全部枚举)|
| 2 | Event Graph | 1(+1 Composite 子图)| 节点名扫描 |
| 3 | Function Graph | 77(list_functions 79 项 = 77 函数图 + AnimGraph + 无图的 GetDirectionFromAngle)| `list_functions` + list_graphs 交叉核对 |
| 4 | AnimGraph | 1 根 + 32 动画嵌套图(2 BlendStack + 1 SM + 9 状态 + 1 Conduit + 19 转换规则)| refPath 结构 |
| 5 | State Machine | 1("State Controller",实验状态机)| AnimGraph 节点 |
| 6 | State | 9(+1 Conduit)| SM 子图枚举 |
| 7 | Transition | 19 | SM 子图枚举(规则图全部读取)|
| 8 | Node 总数 | 1142 | 114 图逐图 `find_nodes` 求和 |
| 9 | Pin 总数 | 3027 | `get_node_infos` 每 Pin 求和 |
| 10 | Execution Link | 293 | connected_pins 去重 |
| 11 | Data Link | 727 | connected_pins 去重 |
| 12 | Pose Link | 62 | type=Pose 的连接(AnimGraph 特有,已单独分类)|
| 13 | Animation Layer | 4 个 LinkedAnimLayer 节点 + 4 接口 + 8 实现 ABP + 18 个 Layer 函数图 | 节点属性 + 依赖 |
| 14 | Variable | 70 | `list_variables` + category/replication/CDO 实测 |
| 15 | 外部依赖 | 52(37 内容资产 + 15 原生)| `get_dependencies` |
| 16 | 未能读取的节点 | 0 | find_nodes/get_node_infos 零错误 |
| 17 | 未能读取的 Graph | 0 | 114/114(2 个图 DSL 构建失败但节点数据完整)|
| 18 | 未能读取的节点属性 | 0(MotionMatching 等全部动画节点配置已读取;SM 边拓扑除外,见下)| |

- DSL 覆盖: 59/114(2 个失败:raph.K2Node_Composite_0.SM Transition Debug Events; OnUpdate_TransitionToLocomotionLoop)
- 空图(0 节点): AnimGraph.AnimGraphNode_StateMachine_1.State Controller.json(State Controller 状态机容器图本身 0 节点属 MCP 遍历限制,状态/转换经子图完整覆盖)
- 导出后机检: 全部 JSON 可解析、无悬挂链接、节点数一致

## AnimGraph 特殊结构读取情况(重点)

| 结构 | 结果 |
|---|---|
| AnimGraph 全部 43 节点(Pose/混合/IK/Warping/缓存/槽)| ✔ 完整(节点+Pin+连接+位置)|
| Pose Link(62 条)| ✔ 单独分类为 kind=pose |
| MotionMatching 节点配置 | ✔ 完整(database/blendProfile/playRate/notifyRecencyTimeOut/updateFunction 等全部字段)|
| BlendStack 节点内部图(2 个,24+30 节点)| ✔ 完整(Steering/OrientationWarping/ResetRoot 管线)|
| 状态机节点配置(maxTransitionsPerFrame=3 等)| ✔ |
| 状态机 State/Transition 属性(prio/xfade/blendMode/notify)| ✔ list_properties+get_properties |
| 状态机边拓扑(哪个 State→哪个 State)| ◑ 19 个转换中仅 **5 个**可由 `transitionStart.notifyName` 解析方向(T0 Idle→Locomotion、T1 Locomotion→Idle、T14 Grounded→In Air、T16 In Air→Locomotion、T17 In Air→Idle);**其余 14 个方向 UNKNOWN**(MCP 的 find_nodes/get_node_infos/get_pin_value/get_connected_subgraph 均不支持 UAnimStateNode/UAnimStateTransitionNode,错误: object has no attribute list_all_pins / get_node_title)|
| 转换规则图 | ✔ 19 个全部读取(节点+Pin+连接)|
| AnimGraph DSL | ◑ read_graph_dsl 对动画节点返回空(节点数据不受影响)|

## MCP 能力检查

| 能力 | 结果 |
|---|---|
| 资产查询/类/标签 | ✔ exists/get_asset_class/get_asset_tags(FiB 解码补充显示名/类型/GUID)|
| 父类/变量/函数/事件/分发器 | ✔ get_parent/list_variables/list_functions/list_events/list_event_dispatchers |
| 普通图读取 | ✔ find_nodes + get_node_infos + read_graph_dsl |
| 动画节点属性 | ✔ ObjectTools.list_properties/get_properties(对 AnimGraphNode 有效,对 K2Node 无效)|
| CDO/类默认值 | ✔ get_default_object + list/get_properties(164 属性)|
| 依赖/引用 | ✔ get_dependencies/get_referencers |
| 状态机节点 Pin 遍历 | ✘ 不支持(见上)|

## 补足方案(状态机边拓扑等)

```python
# UE Editor Python(编辑器内执行)可补齐 14 个 UNKNOWN 转换方向与边拓扑:
import unreal
bp = unreal.load_object(None, "/Game/FullSample/GASP/Blueprints/ACF_MMTemplate_ABP.ACF_MMTemplate_ABP")
anim_graph = bp.animation_graph
for node in anim_graph.nodes:
    if isinstance(node, unreal.AnimGraphNode_StateMachine):
        sm = node.get_editor_property("editor_bound_graph")
        for n in sm.nodes:
            if isinstance(n, unreal.AnimStateTransitionNode):
                print(n.get_name(), n.get_editor_property("actual_source_state").get_name(),
                      "->", n.get_editor_property("actual_target_state").get_name(),
                      "prio", n.get_editor_property("priority_order"))
```

C++ Editor Utility: `UAnimStateTransitionNode::ActualSourceState/ActualTargetState`(编辑器期有效)+ `PriorityOrder`。

## 与 Motion Matching 组件的交互结论(基于实际数据)

- AnimBP 变量 `Motion Comp` 直接引用 `ACFMotionMatchingComponentBP_C`;`SetReferences` 初始化。
- Component → AnimBP:接口 `BPI_InteractionTransform.SetInteractionTransform(FrontLedge Transform)`;`TraversalResult` 经角色侧传递;`JustTraversed()` 用 `DefaultSlot` 活性 + `MovingTraversal` 动画曲线判定遍历结束。
- AnimBP → Component:ACFAnimInstance 原生层(ECF/ACF 框架)读取运动数据;MM 数据库选择经 `CHT_PoseSearchDatabases*` Chooser 与 `Motion Comp`/LOD 变量协同。