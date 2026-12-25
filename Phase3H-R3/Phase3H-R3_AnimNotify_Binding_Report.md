# Phase3H-R3 — AnimNotify / StateMachine 绑定报告

- JSON：`Evidence/AnimNotify_Inventory.json`、`AnimNotify_Binding_Map.json`；原始 EventGraph unresolved 列表 `Evidence/EventGraph_Unresolved_Nodes.json`。

## 实际证据

- BlueprintDslToolset.Read(EventGraph) 报 12 个 unresolved 自定义节点类型：`AnimNotify_Transition: Animation Finished / No Valid Anim / Idle to Locomotion / Locomotion To Idle / State Changed / Pivot / "Broke" rotation / Idle Break / Turn In Place / Grounded to In Air / In Air to Locomotion / In Air to Idle`。无 GUID/class/pin/connection 可读；未得到完整 EventGraph DSL。
- 对 /Game 全部 5572 个 AssetRegistry 资产搜索，名字包含 animnotify 且含 transition/sandbox 的资产=0；不能由此确认 Notify 实际类（可能为 C++/未加载/非独立资产）→ UNRESOLVED。
- 从 Phase3H-R2 已导出官方函数节点：
  - `Set_NotifyTransition_ReTransition(ReTransition:Boolean)` → 仅 set `NotifyTransition_Re-Transition`。
  - `Set_NotifyTransition_ToLoop(ToLoop:Boolean)` → 仅 set `NotifyTransition_ToLoop`。
  - `SetBlendStackAnimFromChooser` 每次入口重置这两个 bool 与 NoValidAnim=false；空 chooser 输出置 NoValidAnim=true。
- State Entry（10 个 `OnStateEntry_*`）导出文本中包含 `SetBlendStackAnimFromChooser` 调用（可在 `_analysis/phase3hr2_exports`/Phase3H-R2 Evidence 核对）；这是函数体调用关系 VERIFIED，不等于 EventGraph/AnimNotify 触发已证实。
- `AnimNotify_Transition` 是否直接/间接调用 Setter：**UNVERIFIED**。不据名称推断。

## 输出表（受限）

| Notify 名称 | Notify 类 | 所在动画 | 触发事件 | 调用函数 | 写入变量 | 状态 |
|---|---|---|---|---|---|---|
| AnimNotify_Transition: Animation Finished 等 12 种 | UNRESOLVED | 未查（本阶段未枚举动画通知实例） | UNRESOLVED | UNRESOLVED | 仅知道 Setters 写 `NotifyTransition_Re-Transition`/`NotifyTransition_ToLoop`，但连接未证实 | UNRESOLVED |

## StateMachine 回调关系（导出函数级）

`OnStateEntry_* → SetBlendStackAnimFromChooser → Set StateMachineState / Previous_BlendStackInputs / 清 NoValidAnim+Notify / EvaluateChooser2 / setmembers BlendStackInputs / 若UseMM→MotionMatch`

Rules/StateMachine 读取 `ShouldTurnInPlace`、`IsPivoting`、`NoValidAnim`、`NotifyTransition_Re-Transition`、`NotifyTransition_ToLoop`、`IsAnimationAlmostComplete`（Phase3H whole DSL 可见）。其中 `IsAnimationAlmostComplete` 实际逻辑已由 Phase3H-R2 Get_DynamicPlayRate 等导出证实；触发/调用次序（StateMachine Transition event）受 EventGraph 导出阻塞，未完全恢复。
