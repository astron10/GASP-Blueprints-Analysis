# Phase3H-R2 — StateMachine Callbacks / Notify 导出

- 日期：2026-12-25；全部是 `BlueprintDslToolset.Read` 的官方函数导出（见 `Evidence/BlueprintDsl_Exports/`）。
- State Controller 本体是 AnimGraph DSL 的 entry `statemachine State Controller`（Phase3H 已导出 `Evidence/SandboxCharacter_CMC_ABP_whole.dsl`，本轮未重复导出 AnimGraph）。

## 已确认的回调函数与作用

- `OnStateEntry_IdleLoop`
- `OnStateEntry_TransitionToIdle`
- `OnStateEntry_LocomotionLoop`
- `OnStateEntry_TransitionToLocomotion`
- `OnUpdate_TransitionToLocomotion`
- `OnStateEntry_InAirLoop`
- `OnStateEntry_TransitionToInAir`
- `OnStateEntry_IdleBreak`
- `OnStateEntry_SlideLoop`
- `OnStateEntry_TransitionToSlide`

`Select-String` 实际显示上述所有 `OnStateEntry_*` 函数都包含 `SetBlendStackAnimFromChooser` 调用（10 个 OnStateEntry 命中文件；`OnStateEntry_SlideLoop/TransitionToSlide` 也有），即进入每个状态时通过官方函数选择初始动画并设置 BlendStackInputs。各 OnStateEntry 的具体 StateMachineState 枚举参数和 ForceBlend 值保存在各自 `.dsl`；本轮摘要未逐项抄录，原文件为准。`OnUpdate_TransitionToLocomotion` 单独导出，非 SetBlendStackAnimFromChooser 命中（其实际节点见 DSL）。

## Notify

- `Set_NotifyTransition_ReTransition(ReTransition:Boolean)` → `set self.NotifyTransition_Re-Transition = ReTransition`（官方成员名带连字符）。
- `Set_NotifyTransition_ToLoop(ToLoop:Boolean)` → `set self.NotifyTransition_ToLoop = ToLoop`。
- `SetBlendStackAnimFromChooser` 每次入口把这两个变量设为 false（同时 NoValidAnim=false）。
- StateController 过渡规则实际引用 `NotifyTransition_Re-Transition` / `NotifyTransition_ToLoop`（Phase3H 官方 whole.dsl 可见）。
- **实际 AnimNotify/EventGraph 绑定路径未导出**：EventGraph 读取被 `AnimNotify_Transition:*` 自定义节点 unresolved 阻断（DSL 0 字符）；因此不能从导出确认是在哪个 AnimNotify 事件调用 Set_NotifyTransition_* 或用于哪些动画。
- 所有导出的 OnStateEntry 函数签名、locals、节点清单见各自 DSL。

## 未完成/限制

- 只能确认函数存在、签名、部分调用关系与 SetBlendStackAnimFromChooser 调用；不能确认完整 StateMachine 的执行/调用顺序 (需 EventGraph 完整导出)。
- 没有修改任何 StateMachine/回调资产；只读导出。
