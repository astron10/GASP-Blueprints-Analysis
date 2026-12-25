# Phase3H-R2 — BlendStackInputs 分析

- 日期：2026-12-25；来源 `Evidence/BlueprintDsl_Exports/SetBlendStackAnimFromChooser.dsl`（官方实际函数导出的节点/连接）及 Phase3H-R 的 CDO 字段读取。
- **未修改任何资产 / 未创建候选。**

## 结构与字段

`/Game/Blueprints/Data/S_BlendStackInputs`（UserDefinedStruct）；官方 CDO repr：`anim: None, loop: False, start_time: 0.000000, blend_time: 0.000000, blend_curve: Linear, blend_profile: None, tags: (空)`。官方 AnimGraph 中通过 `PropertyAccess|BlendStackInputs.Anim_3_CE8F... / StartTime_13_... / Loop_10_... / BlendTime_15_... / BlendProfile_30_...` 等匿名化字段读取到 BlendStack_3 节点的 AnimationAsset/AnimationTime/bLoop/BlendTime/BlendProfile。

## 官方实际赋值逻辑（函数节点，不是猜测）

`SetBlendStackAnimFromChooser(StateMachineState, ForceBlend=true)`：

1. `self.StateMachineState = StateMachineState`
2. `self.Previous_BlendStackInputs = self.BlendStackInputs`（缓存前次）
3. `self.NoValidAnim=false; self.NotifyTransition_Re-Transition=false; self.NotifyTransition_ToLoop=false`
4. `EvaluateChooser2(null)`；返回 `ValidAnims`（动画对象数组）及 `ChooserOutputs`。
5. 如果 ValidAnims 非空，`setmembers S_BlendStackInputs :StructRef self.BlendStackInputs`：
   - `Anim` = chooser 输出的首个有效动画对象
   - `Loop` = `PoseSearchLibrary.IsAnimationAssetLooping(Anim)`
   - `Start Time` = chooser 输出 `_starttime`（`StartTime_6_43E5D7...`）
   - `Blend Time` = `_blend_time`（`BlendTime_17_03484D...`）
   - `Blend Profile` = `self.GetBlendProfileByName(_blend_profile)`（`BlendProfile_20_AEB690...`）
   - `Tags` = `_tags`（`Tags_10_A4BB08...`）
   - 如果 Chooser 返回空 → `self.NoValidAnim = true` 且 `return`（NoValidAnim 因此只在此函数的成功/失败条件下设置）。
6. 如果 `ChooserOutputs.UseMM` 为 true：对 `self.ValidAnims` 调 `PoseSearchLibrary.MotionMatch(self, ValidAnims, "PoseHistory")`；用返回的 selected anim/time/database/wanted playrate 等覆盖 BlendStackInputs，并 `self.Search Cost = _searchcost`；若 `MMCostLimit` >0 等条件也参与后续分支（完整见 .dsl）。
7. 未发现 `BlendStackInputs.BlendCurve` 的 setmembers 赋值（该字段在 CDO 存在但此函数 setmembers 列表中未见）；是否其它函数写入在全部 68 个 DSL 搜索没有 BlendStackInputs 命中（只有上述 SetBlendStackAnimFromChooser/部分 Get_* 返回引用）。不能推断它被赋值。

## 未确认

- `BlendCurve` 的赋值来源未在导出的函数中找到；
- `Previous_BlendStackInputs` 只在上述函数写入；
- 赋值发生时序/调用者顺序需 EventGraph/State Controller（EventGraph 未完整导出；StateMachine 调 OnStateEntry→此函数可以从 StateMachine DSL/OnStateEntry 函数导出证实）。
