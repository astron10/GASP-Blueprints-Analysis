# Phase3H — StateMachine 实现状态

- 日期：2026-12-25
- 状态：**NOT IMPLEMENTED / 阻塞，未通过**。现有 `ABP_HyperUEFN_Player` 仍是 Phase3G 的 4 节点最小图，没有官方 State Controller。

## 1. 官方 StateMachine 的真实存在

官方整资产 DSL 中包含独立 entry `statemachine State Controller`（40,297 字符中的一部分），并含 状态/Conduit/Transition rules 逻辑：

- Idle Loop / Idle Break / Transition to Idle / Transition to Idle Loop
- Transition to Locomotion Loop / Locomotion Loop / Transition to Locomotion
- Transition to In Air Loop / In Air Loop
- Re-Enter（可回到 Transition to Locomotion / Transition to Idle）
- Pivot、TurnInPlace、State Changed、Animation Finished、No Valid Anim 等过渡规则引用
- `ShouldTurnInPlace`、`IsPivoting`、`NoValidAnim`、`IsAnimationAlmostComplete`、`NotifyTransition_ToLoop`、`NotifyTransition_Re-Transition` 等条件

具体规则文本和状态图在 `Evidence/phase3h_official_whole.dsl` 中，未复制到我们的 ABP。

## 2. 这次尝试的结果

- 直接写官方整资产 DSL 到 `ABP_HyperUEFN_Player` 被 **transactional validation 拒绝**，资产 StateMachine 未发生任何改变。
- 第二阶段添加临时官方成员变量后仍因：
  - MovementMode 过渡 pin：`NewEnumerator4`/`NewEnumerator5` 不属于 `<EHyperMMMovementMode>`（当前 C++ 父类枚举值域不同）；
  - `IsAnimationAlmostComplete`、`NotifyTransition_Re-Transition` 等函数/事件在现有继承链不存在；
  - `BlendStack_3` 的 BlendStackInputs 字段与 `LocomotionSetup` 等成员/其 EventGraph 更新未恢复；
  导致官方 StateMachine 无法应用。
- 我们没有创建一个“只有状态名称、没有内部逻辑”的假 StateMachine；也没有重做 Phase3G 已通过的 Chooser/最小图。
- 临时变量未保存；ABP 已恢复到 Phase3G 备份（SHA256 一致）。

## 3. 完成所需

需要先解决官方 StateMachine 对当前父类的枚举/函数/事件依赖（含 `IsAnimationAlmostComplete`、`Get_DynamicPlayRate`、`NotifyTransition_*`、`NoValidAnim` 和 ControlRotation/BlendStackInputs/LocomotionSetup 的 EventGraph 更新），再将官方 `State Controller` 及其 transition rules 整体写入并 Compile。只添加状态名称或改 C++ 父类（本阶段禁改）都不满足要求。当前没有进行过 Phase3H StateMachine PIE，不报告 StateMachine/BlendStack 实际运行。
