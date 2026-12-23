# 00 — Export Report: ACFMotionMatchingComponentBP

## 完成状态: 已导出(读取/分析/导出,未修改原始资产)

| 项 | 值 |
|---|---|
| 目标资产 | `/Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP` |
| 资产类型 | Blueprint ActorComponent(生成类 `ACFMotionMatchingComponentBP_C`) |
| 父类 | `ActorComponent` |
| 引擎 | UE 5.8.2-56702186+++UE5+Release-5.8(日志确认) |
| MCP 连接 | unreal connector @ http://127.0.0.1:8000/mcp(Streamable HTTP,手动 MCP 客户端驱动) |
| 导出时间 | 2026-12-23T13:03:26.510Z |

## 完整性统计

| # | 统计项 | 数值 | 校验方式 |
|---|---|---|---|
| 1 | Graph 总数 | 28 | `list_graphs` = 28(EventGraph + 27 Function 图) |
| 2 | Function 总数 | 27 | `list_functions` |
| 3 | Macro 总数(蓝图内定义) | 0 | `list_graphs` 无 MacroGraph;唯一宏实例 = IsValid(引擎宏) |
| 4 | Custom/绑定 Event 总数 | 17 (已实现) + 2 (未实现: ReceiveEndPlay, ReceiveAsyncPhysicsTick) | `list_events` + EventGraph Entry 节点逐一核对 |
| 5 | Variable 总数 | 31 | `list_variables` |
| 6 | Node 总数 | 822 | 28 个图逐图 `find_nodes` 求和 |
| 7 | Pin 总数 | 2528 | `get_node_infos` 每 Pin 求和 |
| 8 | Execution Link 总数 | 260 | connected_pins 中 type=Exec 去重后 |
| 9 | Data Link 总数 | 682 | connected_pins 中 type≠Exec 去重后 |
| 10 | 无法读取的 Graph | 0 | 28/28 全部读取成功 |
| 11 | 未能解析的 Node | 0 | 每个节点均有 type/position/pins |
| 12 | 未能读取的 Pin/Link | 0(Pin 的类别/子类别/容器细节由 type_id 字符串承载) | 每条边两端均有方向+索引+节点 |

## 交付文件

| 文件 | 内容 |
|---|---|
| 01_Component_Settings.md | 类信息 + CDO 全部属性值 + 资产 Tags |
| 02_Variables.md | 31 变量:名称/类别/复制/类型/默认值/提示 |
| 03_EventGraph.md | 17 个事件签名 + 执行流 + 完整 DSL |
| 04_Functions_Index.md | 27 函数签名/局部变量/调用关系/DSL |
| 05_Macros.md | 宏(无自定义;1 个 IsValid 实例) |
| 06_Interfaces_Dispatchers.md | 接口调用与限制说明 |
| 07_Dependencies.md | 内容/原生依赖 + 被引用者 |
| 08_Traversal_Full_Logic.md | Traversal 全逻辑深读 + 调用链 |
| 09_Graph_Connections.md | 全部 942 条 Pin 连接(逐图边表) |
| 10_Blueprint_Graph_Data.json | 主索引(结构+统计) |
| Graphs/*.json | 28 个图的完整 Node/Pin/Link JSON |

## MCP 能力检查(任务第一阶段)

| 能力 | 结果 | 使用的工具 |
|---|---|---|
| 查询 Asset | ✔ | AssetTools.exists / find_assets / get_asset_class / get_asset_tags |
| 读取 Blueprint Class | ✔ | BlueprintTools.get_parent |
| 读取 Blueprint Graph | ✔ | list_graphs + read_graph_dsl(DSL)+ get_node_infos(原始节点) |
| 读取 Function Graph | ✔ | 27 个函数图全部读取 |
| 读取 Macro Graph | ✔(结论: 无自定义宏) | list_graphs + 节点名扫描 |
| 读取 Graph Nodes | ✔ | find_nodes + get_node_infos(264 节点的最大图亦成功) |
| 读取 Node Pins | ✔ | get_node_infos(名称/方向/类型/默认值/索引) |
| 读取 Node Links | ✔ | 每 Pin connected_pins + 09 报告边表 |
| 读取 Blueprint Variables | ✔ | list_variables + category/replication getters + FiBData 解码 |
| 读取 Blueprint Interfaces | ◑ 部分 | 被调用接口可确认(BPI_InteractionTransform);本类已实现接口列表 MCP 无工具(见限制) |
| 读取 Class Default Properties | ✔ | get_default_object + ObjectTools.list_properties |
| 读取 Blueprint References | ✔ | AssetTools.get_dependencies / get_referencers |

## MCP 无法读取的内容与补足方案(任务第九节要求)

| 缺失项 | 现状 | 建议补足 |
|---|---|---|
| 节点 NodeGuid / 注释气泡 | `get_properties` 对 EdGraphNode 对象失败;以稳定节点名(K2Node_*_N)+坐标作标识 | Python: `unreal.load_object(None, path).function_graphs[i].nodes[j].node_guid` |
| 变量 Instance Editable / Expose on Spawn / 复制条件 | MCP 仅提供 category 与 replication 模式 | Python: 遍历 `bp.new_variables` 读 `property_flags` 与元数据 |
| 函数 Pure/Impure、Access Specifier、网络标志 | 未暴露 | Python: 读 `UEdGraphNode_FunctionEntry.FunctionReference` 与 `BlueprintFunctionNode` 属性 |
| 事件 Reliable/Unreliable | 未暴露;`Traversal_Server`/`UpdateInputState_Server` 按 UE 命名惯例为 Server RPC(文档中已标注推断) | Python: 读 CustomEvent 节点 `bIsEditable/Replicates/Reliable` |
| 本类已实现接口列表 | get_properties 对 BlueprintGeneratedClass 失败 | Python: `bp.implemented_interfaces` |
| Pin SubCategory/ContainerType 独立字段 | MCP 以 type_id 字符串承载(如 "Array of Transforms"、"S Traversal Check Result Structure") | Python: 遍历 `UEdGraphPin.PinType` |

## 导出后完整性验证(第七阶段执行记录)

- `Graphs/*.json` 28 个文件全部可解析;每图 `nodes.length == node_count`,无空白图文件,无缺失 DSL。
- 942 条链接逐一校验:每条边的两端节点都存在于同图节点集内(0 条跨图/悬挂链接;蓝图无 Collapsed/Composite 子图)。
- 节点-引脚一致性:822 节点 / 2528 Pin 与逐图 `find_nodes`/`get_node_infos` 数量一致。
- 主索引 `10_Blueprint_Graph_Data.json` 与各 Markdown 统计数字一致(28/31/27/19/0/822/2528/260/682)。
- 特别检查:无空白 Graph 文件;无"只有节点名没有 Pin 连接"的情况(每节点含 input_pins/output_pins/connections);无遗漏 Function Graph(27/27)与 Macro Graph(0 个存在);Traversal 内部调用的 6 个函数 + 2 个事件 + 外部调用链均已收录;依赖清单 30 项全部记录(含 Chooser/PoseSearch/BPI/MotionWarping/Foley)。

## 方法与数据可信度

- DSH 内置 MCP 客户端会话失效(Mcp-Session-Id 丢失),改用自研持久 MCP 客户端(`.agent-tmp/mcp-driver.mjs`)直连同一服务器,协议版本 2025-03-26,服务器协议 2025-11-25。
- 全部图数据经 `ProgrammaticToolset.execute_tool_script` 在编辑器内批量执行(减少往返),返回后逐图落盘。
- 逻辑交叉验证:每图同时采集 `read_graph_dsl`(高层语义)与 `get_node_infos`(原始 Pin/Link),两者一致;报告正文以两者互证。
- 未修改任何资产:仅调用了读类工具;未调用 write_graph_dsl/compile/save/任何修改类工具。
- 附件(未计入交付,保留于项目 `.agent-tmp/`):采集脚本、中间 JSON、FiB 解码文本、版本探测记录。