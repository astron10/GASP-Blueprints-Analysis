# Phase3H-R2 — 官方函数逻辑导出（关键函数实读摘要）

- 日期：2026-12-25；来源全部是 `Evidence/BlueprintDsl_Exports/<Name>.dsl` 的原始导出，未修改资产。
- 完整节点/连接/默认值以 `.dsl` 原始文本为准；本文件摘录关键控制流与公式，不用名称替代。

## Get_DynamicPlayRate（threadsafe true）

签名：`Get_DynamicPlayRate(BlendStackInput : AnimNodeReference Structure (by ref)) -> Float (double-precision)`；局部：AnimSequence、AnimTime、SpeedCurve、AlphaCurve、MaxDynamicPlayRate、MinDynamicPlayRate。

1. Cast BlendStackInput 当前 AnimAsset 为 AnimSequence；读当前 AnimTime（`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset/AnimAssetTime`）。
2. 用 `AnimationWarpingLibrary.GetCurveValueFromAnimation(AnimSequence, curveName, AnimTime)` 分别读：
   - `Enable_Warping`（是否启用 alpha）→ 找不到 → return 1.0
   - `MoveData_Speed`（动画速度曲线）→ 找不到 → return 1.0
   - `MinDynamicPlayRate`（缺省 .75）
   - `MaxDynamicPlayRate`（缺省 1.25）
3. 最终 return：`Lerp(1.0, FClamp(SafeDivide(self.Speed2D, FClamp(SpeedCurve, 1.0, 999.0)), MinDynamicPlayRate, MaxDynamicPlayRate), AlphaCurve)`。
4. Cast 失败 → return 1.0；动画不循环也按实际曲线值。

## IsAnimationAlmostComplete（threadsafe true）

`ConvertToBlendStackNodePure(AnimNodeReference|State Machine Blend Stack)`，返回：
`(not IsCurrentAssetLooping(blendstacknode)) and (GetCurrentAssetTimeRemaining(blendstacknode) <= 0.75)`。
官方注释说明固定 0.75s 是给 long-tail transitions；不循环且余时≤0.75 才 true。无输入返回 bool。

## Set_NotifyTransition_ReTransition / Set_NotifyTransition_ToLoop

- `Set_NotifyTransition_ReTransition(ReTransition : Boolean)` → `set self.NotifyTransition_Re-Transition = ReTransition`
- `Set_NotifyTransition_ToLoop(ToLoop : Boolean)` → `set self.NotifyTransition_ToLoop = ToLoop`
- 实际名字中的连字符不是排版错误，是官方成员名 `NotifyTransition_Re-Transition`。

## SetBlendStackAnimFromChooser（threadsafe true）

签名：`SetBlendStackAnimFromChooser(StateMachineState : /Game/Blueprints/Data/E_ExperimentalStateMachineState = NewEnumerator0, ForceBlend : Boolean = true)`；Local：ChooserOutputs (`S_ChooserOutputs`)、ChooserResult (AnimationAsset)。

导出中真实执行（DSL ExecutionSequence）：
1. `set self.StateMachineState = StateMachineState`
2. `set self.Previous_BlendStackInputs = self.BlendStackInputs`（缓存先前选择）
3. `set self.NoValidAnim = false; set self.NotifyTransition_Re-Transition = false; set self.NotifyTransition_ToLoop = false`（重置过渡bool，防止重复触发）
4. `EvaluateChooser2(null)`（chooser 输出 `S_ChooserOutputs` 与结果数组 → `self.ValidAnims = result`；只取第一个有效输出）
5. 数组非空时 `setmembers S_BlendStackInputs`：`Anim`=选中的输出、`Loop`=`PoseSearchLibrary.IsAnimationAssetLooping(output)`、`Start Time`=chooser输出、`Blend Time`=chooser输出、`Blend Profile`=`self.GetBlendProfileByName(...)`、`Tags`=chooser输出；空时 `set self.NoValidAnim = true` 并 return。
6. `if S_ChooserOutputs.UseMM == true`：对 `self.ValidAnims` 调 `PoseSearchLibrary.MotionMatch(self, self.ValidAnims, "PoseHistory")`，使用 SearchResult 的 selected anim/time/database 等覆盖 BlendStackInputs 并记录 `self.Search Cost`；`MMCostLimit`（chooser output 字段）等条件也在后续分支中（完整 DSL 文件可查）。
7. `NoValidAnim` 与 `NotifyTransition` 的初始 false 都只在成功 Chooser 输出或入口处按该真实顺序设置；不是仅名称/常量。

## Update_States（threadsafe true）

真实顺序（DSL ExecutionSequence）：
1. `MovementMode_LastFrame = MovementMode`；`MovementMode = CharacterProperties.MovementMode_2_5EAAF2...`（来自接口 `CharacterProperties`，不是直接写死常量）
2. `RotationMode_LastFrame=RotationMode`；`RotationMode=CharacterProperties.RotationMode_5_09FB...`
3. `MovementState_LastFrame=MovementState`；若 `self.IsMoving` → `MovementState="NewEnumerator0"`，否则 `"NewEnumerator4"`（官方 enum 名称值的真实字面量；与我们 Hyper 枚举值不同）
4. `Gait_LastFrame=Gait`；`Gait=CharacterProperties.Gait_12_F5E...`
5. `Stance_LastFrame=Stance`；`Stance=CharacterProperties.Stance_9_1D59...`

说明：官方 MovementMode/Gait/Stance 都由 `CharacterProperties` 结构提供；该结构由 `Update_PropertiesFromCharacter` 得到。

## Update_PropertiesFromCharacter

`Update_PropertiesFromCharacter()` 调消息 `BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation(self.GetOwningActor)`，把返回结构 `set self.CharacterProperties`。这是官方 CharacterProperties 的数据来源，可能包含 ControlRotation/MovementMode/Gait/Stance/RotationMode 等；具体结构字段需导出 `S_CharacterProperties`（本轮未读其全部字段）。

## Update_CVarDrivenVariables

真实顺序：
- `OffsetRootBoneEnabled = GetConsoleVariableBoolValue("a.animnode.offsetrootbone.enable")`
- `MMDatabaseLOD = GetConsoleVariableIntValue("DDCvar.MMDatabaseLOD")`
- `OffsetRootTranslationRadius = GetConsoleVariableFloatValue("DDCvar.OffsetRootBone.TranslationRadius")`
- `UseThreadSafeUpdateAnimation = GetConsoleVariableBoolValue("DDCVar.ThreadSafeAnimationUpdate.Enable")`
- `DebugExperimentalStateMachine = GetConsoleVariableBoolValue("DDCvar.DrawCharacterDebugShapes")`
- `UseExperimentalStateMachine = (CVar DDCVar.ExperimentalStateMachine.Enable OR component tag "Force SM Setup") AND NOT component tag "Force MM Setup"`
- `LocomotionSetup = GetConsoleVariableIntValue("DDCVar.LocomotionSetupCMC")`；`UseExperimentalStateMachine = Conv_IntToBool(LocomotionSetup)`（后用 CVar 返回值覆写该 bool；具体顺序以 DSL 为准）。

## Get_DesiredFacing（threadsafe true → Quat）

- 若 `UseExperimentalStateMachine == false`：`return GetTransformTrajectorySampleAtTime(self.Trajectory, 0.5).Facing`（未来 0.5s 轨迹朝向）
- 若 true：`return Conv_RotatorToQuaternion(ComposeRotators(self.TargetRotation, (Yaw=-90.0)))`

## 其它函数

其余导出（Update_Trajectory/Update_EssentialValues/Update_MotionMatching/Update_MotionMatching_PostSelection/Get_MMBlendTime/Get_MMInterruptMode/ShouldTurnInPlace/IsPivoting/EnableSteering/IsMoving/IsStarting/JustLanded_*/OnStateEntry_*/OnUpdate_TransitionToLocomotion 等）全部有原始 DSL（`Evidence/BlueprintDsl_Exports/`），Inventory 见 `Phase3H-R2_Function_Graph_Inventory.md`；未逐行在本摘要复述，不能把此摘要当作完整逐节点文档。
