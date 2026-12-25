# Phase3H-R — GASP / Hyper Interface Contract

- 日期：2026-12-25
- 本轮状态：**接口清单部分完成；官方函数节点级实现未完整提取；兼容层未实现。** 正式 Phase3G ABP 未改动。
- 证据：`Evidence/Phase3HR_Enum_GraphInspection.log.txt`、`Evidence/SandboxCharacter_CMC_ABP_whole.dsl`、`Evidence/ABP_HyperUEFN_Player_Phase3G_whole.dsl`。

## 1. 已确认的官方资产/结构（实际读取）

官方 `SandboxCharacter_CMC_ABP` 整资产 DSL 40,297 字符、324 行、4 个 entry：
`AnimGraph`、`statemachine State Controller`、`blendstack AnimGraph/BlendStack_3`、`blendstack AnimGraph/MotionMatching_0`。

`BlueprintEditorLibrary.list_graph_names` / `list_functions` / `list_member_variable_names` 实际返回：
- 函数图包含：`Update_PropertiesFromCharacter`、`Update_Trajectory`、`Update_EssentialValues`、`Update_MotionMatching`、`Update_States`、`Update_MotionMatching_PostSelection`、`Get_DynamicPlayRate`、`IsAnimationAlmostComplete`、`SetBlendStackAnimFromChooser`、`Set_NotifyTransition_ReTransition`、`Set_NotifyTransition_ToLoop`、`Get_OffsetRootRotationMode`、`Get_OffsetRootTranslationMode`、`Get_OrientationWarpingWarpingSpace`、各 `OnStateEntry_*`、`OnUpdate_TransitionToLocomotion` 等。
- 成员变量包含：`BlendStackInputs`、`Previous_BlendStackInputs`、`StateMachineState`、`NoValidAnim`、`NotifyTransition_Re-Transition`、`NotifyTransition_ToLoop`、`LocomotionSetup`、`ControlRotation`?（`ControlRotation` 不在官方 member var 列表的可见截断部分；官方更新可能在父类/函数内）、`MovementMode/State/Gait/Stance` 等。
- State Controller 状态入口在 DSL 中可见：Idle Loop、Idle Break、Transition to Idle、Transition to Idle Loop、Transition to Locomotion、Locomotion Loop、Transition to In Air、In Air Loop、Conduit、Re-Enter 及多处 Transition 规则。

> 注意：`BlueprintEditorLibrary.find_graph` 能取到函数 EdGraph，但 `EdGraph.nodes` 在 Python 是 protected、无法读取（实际报错 `EdGraph: Property 'Nodes' ... is protected and cannot be read`）。本轮未能完整逐节点提取各官方函数的内部实现；以下只记录已验证的名称/使用方式/依赖，不能声称节点级实现已还原。

## 2. 缺失接口清单与已知事实

| 接口 | 官方类型/签名 | 官方实际使用/已知事实 | 当前父类是否提供 | 可否用 Blueprint 实现 | 本轮状态/限制 |
|---|---|---|---|---|---|
| `BlendStackInputs` | 成员变量，类型 `/Game/Blueprints/Data/S_BlendStackInputs`；CDO 显示字段 `anim / loop / start_time / blend_time / blend_curve / blend_profile / tags`（AnimGraph 中 PropertyAccess 使用 `Anim_3_CE8F...`、`StartTime_13_FF14...`、`Loop_10_...`、`BlendTime_15_...`、`BlendProfile_30_...` 等匿名化字段名） | 官方 `BlendStack_3` 的 AnimationAsset/AnimationTime/bLoop/BlendTime/BlendProfile 输入；StateMachine transition 中通过 `S_BlendStackInputs` 赋值 | **否**（C++ 父类 header 无） | 是（加 struct 成员变量；并需 EventGraph/函数赋值） | 赋值条件未完整提取；不能凭名称造数据。本轮正式 ABP 未加（临时加后写入失败且已丢弃） |
| `LocomotionSetup` | 变量，int（官方 CDO `locomotion_setup=0`） | `BlendListByInt_0.ActiveChildIndex` 的 PropertyAccess；取值对应 MotionMatching_0 vs TwoWayBlend_2 分支 | **否** | 是（int 变量+更新逻辑） | 各返回值的分支含义/计算未提取，未实现 |
| `Get_DynamicPlayRate` | 官方函数图名存在；**确切签名/返回类型本轮未成功从节点读取** | 被 StateMachine/BlendStack 规则使用 | **否** | 可能（函数图） | 未提取实现，未创建空函数 |
| `IsAnimationAlmostComplete` | 官方函数图名存在；**确切签名/返回类型未成功读取** | Idle Break→Idle Loop、Transition to Idle→Idle Loop、Transition to In Air→In Air Loop、Transition to Locomotion→Locomotion Loop 规则使用 | **否** | 可能（函数图） | 未实现 |
| `NotifyTransition_Re` / `NotifyTransition_ToLoop` | 官方成员名实际为带连字符变量 `NotifyTransition_Re-Transition`、`NotifyTransition_ToLoop`，并有 `Set_NotifyTransition_ReTransition`、`Set_NotifyTransition_ToLoop` 函数图 | StateMachine Re-Enter/过渡规则读取；由官方通知函数设置 | **否**（C++ 无这些名称） | 是（变量+函数/通知绑定） | 触发条件、调用位置未提取完整，未实现 |
| `NoValidAnim` | bool 变量（CDO=True） | 多个 General - No Valid Anim 规则检查 | **否**（C++ header 无） | 是 | 更新逻辑未提取，未实现 |
| `ControlRotation` | 官方 AnimBP 父类/官方成员；当前 C++ 只读 | 官方 TurnInPlace/AimOffset 等使用；当前父类 `PreviousDesiredControllerYaw=ControlRotation.Yaw`、`TargetRotation=ControlRotation`；C++ 无写入 | 父类有只读读取，**官方更新来源未恢复** | 官方更新图/函数须迁移；或许可在 Blueprint 赋值 | Phase3G 证实当前最小图 control_rotation 恒 0；精确官方更新来源未提取 |
| `DesiredFacing` | 官方 `Get_DesiredFacing` 函数图；当前 C++ 有同名函数 | 官方 StateMachine/BlendStack 规则使用 | **是**（现有父类有） | 部分已有；需确认官方数据更新顺序 | 未改 |
| `Gait` / `MovementMode` / `MovementState` / `Stance` | 官方 E_Gait / E_MovementMode / E_MovementState / E_Stance；当前 EHyperMM* enum | Phase3G Chooser 使用；官方 Update_States/Transition Rule 使用 | Gait/State/Stance 同名属性存在；MovementMode 值域不同（见 Mapping） | Blueprint 映射变量/条件可做 | MovementMode 适配未实现；其他保留 Phase3G |

## 3. 官方更新顺序/事件（已知/未证）

- 官方函数名显示 `Update_PropertiesFromCharacter → Update_Trajectory → Update_EssentialValues → Update_MotionMatching → Update_States → Update_MovementDirection → Update_TargetRotation → Update_CVarDrivenVariables → Update_Logic → BlueprintThreadSafeUpdateAnimation`（顺序从函数名/调用存在得知；本轮未能读取节点图逐调用确认）。
- `NotifyTransition_*` 变量由 `Set_NotifyTransition_ReTransition` / `Set_NotifyTransition_ToLoop` 函数图设置（名称真实存在；具体调用绑定尚未提取）。
- 官方 `BlendStackInputs` 每个字段的赋值条件、`LocomotionSetup` 各返回值对应分支：**尚未提取完成**；因此不能声称已掌握官方实现，更不能写空函数/常量伪造。

## 4. 结论

- 已完成：实际读取官方/当前整资产 DSL、枚举真实值、官方图/函数/变量名、官方 `S_BlendStackInputs` 类型与 CDO 字段；精确定位 6 个 self 缺失项 + LocomotionSetup，及 MovementMode 枚举值域冲突。
- 未完成：官方各函数节点实现详情、EventGraph 变量赋值时序、兼容层的实际 Blueprint 实现。
- 这已是 Phase3H-R 的阻断：不创建空函数或恒定返回的假兼容资产；保留 Phase3G 正式 ABP。
