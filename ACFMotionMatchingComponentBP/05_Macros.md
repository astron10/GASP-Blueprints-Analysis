# 05 — Macros

## 本 Blueprint 内定义的宏

**无**。`list_graphs` 返回的 28 个图中没有任何 MacroGraph(宏图);蓝图未定义自己的宏。

## 使用的引擎宏实例

| 图 | 节点 | 宏 | 引脚 |
|---|---|---|---|
| GetDesiredGait | K2Node_MacroInstance_0 | `Utilities\|IsValid`(来自 /Engine/EditorBlueprintResources/StandardMacros) | exec → InputObject;输出 Is Valid / Is Not Valid |

- 该实例解释了资产依赖中的 `/Engine/EditorBlueprintResources/StandardMacros`。
- 全部 28 个图按节点名扫描 `K2Node_MacroInstance|Collapse|Composite`,除上述 1 个外无其他实例;不存在 Collapsed/Composite 子图。