# Phase3H-R — Blueprint 兼容层实现记录

- 日期：2026-12-25
- 状态：**未实现（接口提取不完整，按用户允许的失败路径保留正式资产）**
- 正式资产：`/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player` **未修改**；SHA256 仍为 `4FBBC8AF2A6C11173E10DA07115A0FC12EC57BFDC40E7C14E80F1FEA319BE383`。
- 候选资产：`/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player_Phase3H_Candidate` **未创建**。没有创建空函数、常量假实现或无效事件来骗编译。

## 1. 为什么没有创建候选

Phase3H-R 要求补的是实际逻辑：BlendStackInputs 字段赋值条件、LocomotionSetup 各分支、Get_DynamicPlayRate、IsAnimationAlmostComplete、NotifyTransition 系列、NoValidAnim、ControlRotation/DesiredFacing 更新、MovementMode 语义适配。本轮实际读取到的：
- 官方整资产 AnimGraph/State Controller 语义（见 Phase3H 报告与 Evidence whole.dsl）；
- 官方函数/变量名、真实 enum 值、S_BlendStackInputs 类型/字段；
- 但 `EdGraph.nodes` 对 Python 是受保护，无法逐节点读取官方函数内部实现；MCP BlueprintToolset 只能读/建通用节点，要把十多个函数与 EventGraph 的网络重建需要完整节点级导出，本轮未完成。

在不知道官方函数内部条件/赋值顺序时，若只添加空函数或固定返回值，会是用户明令禁止的假实现；若把不同 MovementMode 值合并则语义错误。因此停止实现并记录阻断，没有污染正式 ABP。

## 2. 若继续需要完成的 Blueprint 层（尚未做）

1. 在独立候选副本建立 Blueprint 变量：
   - `BlendStackInputs`（`/Game/Blueprints/Data/S_BlendStackInputs`）及其字段（anim/loop/start_time/blend_time/blend_curve/blend_profile/tags，具体 AnimGraph 字段名以官方 DSL `Anim_3_...` 等为准）
   - `LocomotionSetup`（int）
   - `NoValidAnim`（bool）、`NotifyTransition_Re-Transition`/`NotifyTransition_ToLoop`（bool 或官方实际类型）
2. 重建/等价实现函数与事件：`Get_DynamicPlayRate`、`IsAnimationAlmostComplete`、`Set_NotifyTransition_ReTransition`、`Set_NotifyTransition_ToLoop`、`Update_States`/`Update_PropertiesFromCharacter` 等必要更新链；不能只放常量返回。
3. ControlRotation/DesiredFacing 的真实数据更新；官方取值来源需先从 EventGraph/函数图提取。
4. 独立 `GASPMovementMode`（官方 E_MovementMode 语义）适配变量与组合条件；不写非法枚举值、不把不同官方状态合并到同一 Hyper 值。详见 MovementMode_Mapping.md。
5. 在候选上重新写官方 StateMachine/BlendStack/AnimGraph 并编译、保存、重启回读、PIE；本轮未执行。

## 3. 已保留的 Phase3G 有效能力

- 正式 ABP 继续 `HyperMotionMatchingAnimInstance` 父类、UEFN 91骨 target。
- Phase3G 的 4 节点 MotionMatching 图、回调、PoseHistory tag、项目副本 `CHT_PoseSearchDatabases_Dense_HyperUEFN`、`fallback_databases=[]` **未改**。
- 没有改 Skeleton/Mesh/AnimSequence、没有 Retarget、没有 Mover、没有第二 Mesh/CMC、没有 C++ 修改。

## 4. 状态分类

| 类别 | 内容 |
|---|---|
| 已实现 | 无 Blueprint 兼容函数/变量落地（接口分析/MovementMode 表见另两份报告） |
| 已编译 | 无（本轮未建候选，也未编译改动） |
| 已保存并重启回读 | 正式 ABP 仍是 Phase3G；本轮没有新增资产可回读 |
| 已 PIE 验证 | 无（Phase3H-R 未运行；Phase3G 的 PIE 仅属于 Phase3G） |
| 尚未实现 | BlendStackInputs 更新、LocomotionSetup、Get_DynamicPlayRate、IsAnimationAlmostComplete、NotifyTransition 系列、NoValidAnim、ControlRotation/DesiredFacing 更新、MovementMode 适配、候选 ABP |
| 需要 C++ 才能完成 | 目前 **未证明任何项必须改 C++**；MovementMode 缺口可以 Blueprint 适配变量/条件解决（但需要官方函数逻辑导出）；若用户授权才考虑 C++，本阶段禁止 |
