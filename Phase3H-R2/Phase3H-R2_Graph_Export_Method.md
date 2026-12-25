# Phase3H-R2 — Graph Export Method（实际反射/工具检查）

- 日期：2026-12-25；只读导出，未修改任何资产。
- 目标资产：`/Game/Blueprints/SandboxCharacter_CMC_ABP.SandboxCharacter_CMC_ABP`

## 1. 检查过的能力（实际结果）

| 能力 | 结果 |
|---|---|
| Python `EdGraph.nodes` | **不可用**：`EdGraph: Property 'Nodes' for attribute 'nodes' on 'EdGraph' is protected and cannot be read`（Phase3H-R 已实际报错；本轮未重复使用） |
| `BlueprintEditorLibrary.find_graph(bp, name)` | **可用**：返回 EdGraph 对象（例 `/Game/Blueprints/SandboxCharacter_CMC_ABP.SandboxCharacter_CMC_ABP:Get_DynamicPlayRate`），但直接读 nodes 仍 protected |
| MCP `BlueprintToolsets.BlueprintToolset.GetGraph` | **可用**：返回 EdGraph refPath。但此 EdGraph 交给 `EditorToolset.ObjectToolset.GetProperties(properties=["nodes"])` 返回 **could not be read**（`properties could not be read: nodes`）；`ListProperties` 返回 `returnValue: []`。即 ObjectToolset 也不能读受保护的 EdGraph Nodes |
| MCP `BlueprintToolsets.BlueprintToolset.GetNodeInfos` / `GetNodeTypePins` / `GetConnectedSubgraph` / `GetPinValue` | **存在**，每个节点可返回 reference、node refPath、position、inputPins/outputPins（含 typeId、default value、connectedPins）。但需要一个节点 refPath 起点；GetGraph 不返回节点枚举；ObjectToolset 不能读 nodes → 无法仅靠这些 API 列出整图节点（需要种子节点） |
| `AnimBlueprintToolset.AnimBlueprintDslToolset.Read` | 只覆盖 AnimGraph/StateMachine/BlendStack，不含普通 EventGraph/函数图；Phase3H 已导出官方 AnimGraph 40,297 字符。 |
| **`BlueprintToolsets.BlueprintDslToolset.Read(assetPath, scope=函数名)`** | **可用且是最终导出方法**：返回 canonical Blueprint graph DSL，实际包含 `(fn ... :threadsafe true (params ...) (returns ...) (locals ...)`、ExecutionSequence、set/setmembers、函数调用、PropertyAccess、分支/返回、注释、Pin 默认值和连接。68 个公告函数全部导出成功。 |
| `BlueprintDslToolset.Read(scope="EventGraph")` / `scope=""` | **部分不可用**：返回 `Unresolved node types: cannot resolve "AnimNotify_Transition: ..." to a creatable node type` 等；EventGraph dsl 为空（0 字符）。自定义 AnimNotify 节点类型不被 Blueprint DSL 解析 |
| `BlueprintDslToolset.Read(scope="SM Transition Debug Events")` | 同样是自定义节点导致 DSL 为空 |
| 结论 | Python `UBlueprint::ExportGraphToText` / `FEdGraphUtilities::ExportNodesToText` 未在 Python `unreal` 命名空间暴露可直接调用的函数（没有相关 Python callable 被发现）；未安装新插件。已有 **BlueprintDslToolset** 足够导出函数图，但 EventGraph 被 absent/unresolved 的 AnimNotify 节点类型阻断 |

## 2. 最终导出流程（可复现）

1. Editor Python 调 `BlueprintEditorLibrary.list_functions(bp)` 得 69 个 function 名（含 AnimGraph），`list_graph_names(bp)` 102 个，`list_member_variable_names(bp)` 95 个，保存 `Evidence/phase3hr2_official_symbols.json`。
2. Host Python（`_analysis/phase3hr2_export_functions.py`）对 `function_names` 中除 AnimGraph 外的名字逐个调用 `BlueprintDslToolset.Read(assetPath=…, scope=name)`，原始返回保存 JSON，同时解码 `returnValue.dsl` 保存 `.dsl`。
3. 索引 `_analysis/phase3hr2_export_index.json`：70 条（68 ok + EventGraph/SM Transition Debug Events special/empty）。
4. Evidence：`Evidence/BlueprintDsl_Exports/` 138 文件（68×JSON+DSL）；`phase3hr2_official_symbols.json`、`phase3hr2_export_index.json`、`phase3hr2_export_functions.out`。

## 3. 仍无法导出的部分与最小可行方案

- 失败：`EventGraph`（官方自定义 `AnimNotify_Transition: Animation Finished / No Valid Anim / Idle to Locomotion / Locomotion To Idle / State Changed / Pivot / "Broke" rotation ...` 等 unresolved 节点，加自定义 AnimNotify 子类）。其结果 DSL 为空，不能用于确认 EventGraph 入口事件/绑定/调用顺序/ControlRotation 赋值。
- 最小可行方案（未执行）：需要能识别这些自定义 AnimNotify 节点的 Graph DSL 支持/插件（注册对应 K2 node 类型或官方 GASP 编辑模块加载）；或由支持读取 `EdGraph.nodes` 的内部/编辑器 C++ 导出器生成节点导出；或让 BlueprintToolsets 提供“列出图中所有节点”的接口（目前 doc 未提供）。
- 另：`AnimNotify_Transition` 的通知实现本身与 EventGraph 导出无关；它的蓝图图不在函数导出内。不能凭名称推断 ControlRotation 来源。
