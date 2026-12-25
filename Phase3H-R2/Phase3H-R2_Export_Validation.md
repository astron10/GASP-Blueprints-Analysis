# Phase3H-R2 — Export Validation

- 日期：2026-12-25；只读验证。
- 阶段判定：**PARTIAL** —— 68 个官方函数图已完成节点级 Blueprint DSL 导出并保存；EventGraph 因自定义 AnimNotify 节点类型 unresolved 无法导出，关键数据流（ControlRotation 来源、Notify 绑定路径、完整调用顺序）仍未查清，不满足 PASS 的全部完成标准。

## 1. 完成情况核对

| 完成标准 | 结果 |
|---|---|
| 官方关键函数图均有节点级导出 | **PASS（68 个）**：`BlueprintDslToolset.Read` 返回非空 canonical DSL；含 params/returns/locals/ExecutionSequence/set/setmembers/calls/PropertyAccess/分支；原始 JSON+DSL 全部保存于 `Evidence/BlueprintDsl_Exports/` |
| EventGraph 数据更新逻辑已导出 | **FAIL/PARTIAL**：`scope="EventGraph"` 返回 unresolved-node errors（`AnimNotify_Transition:*` 等），DSL 0 字符；不能确认入口/调用顺序/绑定 |
| BlendStackInputs 每个字段赋值逻辑查清 | **PARTIAL**：SetBlendStackAnimFromChooser.dsl 实读 `Anim/Loop/Start Time/Blend Time/Blend Profile/Tags` 的 setmembers 逻辑，Previous_BlendStackInputs 缓存，NoValidAnim/Notify重置；`BlendCurve` 未在该函数赋值、未在其它导出函数找到，来源未定 |
| LocomotionSetup 分支语义查清 | **PARTIAL**：Update_CVarDrivenVariables 实读其来自 `DDCVar.LocomotionSetupCMC` int，且 `UseExperimentalStateMachine=Conv_IntToBool(LocomotionSetup)`；BlendListByInt ActiveChildIndex=LocomotionSetup 的每个数值→分支语义未逐项验证（需要 EventGraph/CVar值） |
| Notify 设置/触发/重置路径查清 | **PARTIAL**：setters 与 SetBlendStackAnimFromChooser 重置逻辑已读；触发（AnimNotify/EventGraph 绑定）未导出 |
| ControlRotation 与 DesiredFacing 来源查清 | DesiredFacing 完成（Get_DesiredFacing.dsl 真实分支）；**ControlRotation 未解决**（68 个函数 DSL 仅 Debug_ExperimentalStateMachine 中用 Controller.GetControlRotation 画线；无赋值；EventGraph 未导出） |
| 官方依赖与 Hyper 父类对照完整 | **PARTIAL/已列矩阵**：实际 self 依赖 22（16 Hyper 有/6 missing）+ LocomotionSetup；同名接口未等价的提示已列；但并非全部官方函数逐项与 Hyper 等价审计 |
| 导出结果可重新读取官方资产验证 | **PASS（可复现）**：Editor Python symbols JSON 与蓝图名/函数名；导出 JSON/DSL 静态保留；再次 `Read` 同一 scope 应得到相同 canonical DSL（Get_DynamicPlayRate 已多次读到相同函数） |

## 2. 导出数量/证据校验

- `phase3hr2_official_symbols.json`: `functions=69`（含 AnimGraph）, `graph_names=102`, `member_variables=95`.
- `phase3hr2_export_index.json`: 70 records = **68 ok functions** + EventGraph (empty DSL) + SM Transition Debug Events (empty DSL).
- `Evidence/BlueprintDsl_Exports`: **138 files = 68 JSON + 68 DSL**, 152,334 bytes; non-empty DSL min/max sizes etc.
- 无输入/输出数据被修改；无资产写入（本轮未调用 Write/Save/Compile；仅 Read、Python `list_*` 和文件保存到 `_analysis`/Docs）。
- 资产未变证据：Phase3G 正式 ABP hash `4FBBC8AF...` 保持（Phase3H-R2 无写入）。 
- 已知限制：DSL 只读文本，不含可视化图截图；节点清单在 DSL bind 中（非 MCP `GetNodeInfos` 标准 JSON），但 nodes/pins/connections/defaults均真实文本可取；未为了产生“截图”改图。

## 3. 结论

**导出功能成功解决了“官方函数图节点级不可读”的问题（BlueprintDslToolset），68 个函数可审阅；但 EventGraph 仍未导出，故 Phase3H-R2 只能判 PARTIAL，不能判 PASS。** 未开始兼容层实现或 Phase3H-3。
