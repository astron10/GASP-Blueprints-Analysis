# Phase3H-R3 — BlendStackInputs 全字段数据流

- 实际来源：`phase3hr2_exports/SetBlendStackAnimFromChooser.dsl`（本轮仅引用不重审）；JSON `Evidence/BlendStackInputs_Field_Map.json`；struct `/Game/Blueprints/Data/S_BlendStackInputs`。

| 字段 | 所有写入位置 | 默认值 | 数据来源 | 最终消费位置 | 状态 |
|---|---|---|---|---|---|
| Anim | SetBlendStackAnimFromChooser setmembers；UseMM 时 MotionMatch 覆盖 | None (CDO) | Chooser 输出首个有效动画 / MotionMatch 选择 | BlendStack_3 AnimationAsset（PropertyAccess） | VERIFIED |
| Loop | SetBlendStackAnimFromChooser = IsAnimationAssetLooping(output) | False | chooser output | BlendStack_3 bLoop | VERIFIED |
| Start Time | SetBlendStackAnimFromChooser from ChooserOutputs `_starttime` | 0.0 | chooser output StartTime_6_... | BlendStack_3 AnimationTime | VERIFIED |
| Blend Time | SetBlendStackAnimFromChooser `_blend_time` | 0.0 | chooser output BlendTime_17_... | BlendStack_3 BlendTime | VERIFIED |
| Blend Profile | SetBlendStackAnimFromChooser GetBlendProfileByName(_blend_profile) | None | chooser output BlendProfile_20_... | BlendStack_3 BlendProfile | VERIFIED |
| Tags | SetBlendStackAnimFromChooser `_tags` | 空 | chooser output Tags_10_... | Transition Rule Tags | VERIFIED |
| BlendCurve | **未在 68 导出函数任何 setmembers 找到写入**；仅在 CDO 读得 Linear | **Linear**（Phase3H R 读 CDO） | **UNRESOLVED**（可能默认；但未验证） | 推测 BlendStack 混合曲线消费；**未证实** | **UNRESOLVED** |

- 其它写入：全 68 导出函数中搜索 `BlendStackInputs` 只命中 SetBlendStackAnimFromChooser、Get_FootPlacement*、Get_MovementDirectionThresholds、Debug_ExperimentalStateMachine（后几个为读取）。未见其他 `Set Members in S_BlendStackInputs` 函数；EventGraph 未导出，不能排除 EventGraph 写入。
- `Previous_BlendStackInputs` 只在 SetBlendStackAnimFromChooser 开头 `= self.BlendStackInputs`（唯一命中）VERIFIED；其它函数无写入。
- BlendStack 实际读变量：官方 AnimGraph 中 BlendStack_3 的 PropertyAccess 指向 `BlendStackInputs.<字段>`（Phase3H whole.dsl VERIFIED）。
- ForceBlend 路径：SetBlendStackAnimFromChooser 有 `ForceBlend : Boolean = true` 参数，函数体 default 已导出；对Chooser评估/采样初始化的完整 ForceBlend 条件读取该 .dsl，不凭名称捏造。
- 结论：BlendCurve 来源 UNRESOLVED，Phase3H-R3 不能宣布全字段已追踪。
