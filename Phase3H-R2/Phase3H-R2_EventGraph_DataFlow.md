# Phase3H-R2 — EventGraph / 数据流导出状态

- 日期：2026-12-25；只读。
- **EventGraph 未完整导出**：`BlueprintDslToolset.Read(scope="EventGraph")` 返回 unresolved-node errors，DSL 为空（0 字符）。官方 custom `AnimNotify_Transition: Animation Finished / No Valid Anim / Idle to Locomotion / Locomotion To Idle / State Changed / Pivot / "Broke" rotation ...` 等节点类型 cannot resolve。`scope="SM Transition Debug Events"` 同样为空。因此不能从 EventGraph 原文证明入口事件、调用顺序或 ControlRotation 的赋值来源。

## 已由 68 个函数 DSL 证实的真实数据流

| 项目 | 已实际读到的逻辑 | 证据文件 |
|---|---|---|
| CharacterProperties 来源 | `Update_PropertiesFromCharacter` 调 `BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation(self.GetOwningActor)` → set self.CharacterProperties | Update_PropertiesFromCharacter.dsl |
| MovementMode / RotationMode / Gait / Stance 更新 | `Update_States` 依次先存 LastFrame，再从 CharacterProperties.MovementMode/RotationMode/Gait/Stance 赋值；`MovementState` 由 `IsMoving` 分支写 NewEnumerator0/NewEnumerator4 | Update_States.dsl |
| CVar 缓存顺序 | `Update_CVarDrivenVariables` 设置 OffsetRootBoneEnabled/MMDatabaseLOD/OffsetRootTranslationRadius/UseThreadSafeUpdateAnimation/DebugExperimentalStateMachine/UseExperimentalStateMachine/LocomotionSetup | Update_CVarDrivenVariables.dsl |
| LocomotionSetup | 来自 CVar `DDCVar.LocomotionSetupCMC` 的 int；`UseExperimentalStateMachine = Conv_IntToBool(LocomotionSetup)` 覆写（同时受 ExperimentalStateMachine CVar/组件 Tag 影响） | Update_CVarDrivenVariables.dsl |
| BlendStackInputs 写入 | `SetBlendStackAnimFromChooser`：先 cache Previous_BlendStackInputs，清 NoValidAnim/NotifyTransition_*，EvaluateChooser2，setmembers Anim/Loop/Start Time/Blend Time/Blend Profile/Tags；无结果 NoValidAnim=true；UseMM 时 MotionMatch(PoseHistory) 覆盖 | SetBlendStackAnimFromChooser.dsl |
| Previous_BlendStackInputs | 仅在 SetBlendStackAnimFromChooser 开头 `self.Previous_BlendStackInputs = self.BlendStackInputs`；其它导出函数无命中 | SetBlendStackAnimFromChooser.dsl |
| NoValidAnim | SetBlendStackAnimFromChooser 入口置 false；Chooser 结果空 → 置 true 并 return；StateMachine transitions 依据它走 General - No Valid Anim | SetBlendStackAnimFromChooser.dsl / 官方 AnimGraph DSL |
| NotifyTransition_Re-Transition / ToLoop | SetBlendStackAnimFromChooser 入口清 false；官方 `Set_NotifyTransition_ReTransition(ReTransition)` / `Set_NotifyTransition_ToLoop(ToLoop)` 直接写变量；具体 AnimNotify 回调绑定无法从 EventGraph 导出 | 上述三份 DSL |
| Dynamic Play Rate | `Get_DynamicPlayRate(BlendStackInput)` 从当前 BlendStack 动画曲线求值 | Get_DynamicPlayRate.dsl |
| DesiredFacing 来源 | `Get_DesiredFacing`：非 SM 时 Trajectory @+0.5s .Facing；SM 时 Conv_RotatorToQuaternion(ComposeRotators(TargetRotation, Yaw -90)) | Get_DesiredFacing.dsl |
| ControlRotation | 在 68 个函数 DSL 中唯一次 `ControlRotation` 文本出现在 `Debug_ExperimentalStateMachine` 的 Debug 画线 `Controller.GetControlRotation`；**没有任何 ControlRotation 赋值在本轮函数导出中**。EventGraph 未能导出 → 官方 ControlRotation 更新来源 **UNRESOLVED**，不能凭概率声称来自某处 | 全文搜索 Evidence/BlueprintDsl_Exports/*.dsl |

## 无法确认的事项（如实列出）

- EventGraph 入口事件列表、Tick/BlueprintThreadSafeUpdateAnimation 实际调用链
- 各 Notify 动画通知节点绑定到 `Set_NotifyTransition_*` 的路径/时机
- ControlRotation 的赋值来源
- Game Thread vs Thread Safe 的完整读写时序（各函数各自 :threadsafe 标志可在 DSL 中读，但调用顺序需 EventGraph）
- 官方 `CharacterProperties` 结构完整字段（本轮未读该 struct 的所有成员）

最小可行补充导出：修复/注册官方 AnimNotify 节点类型后重读 EventGraph；或提供可列 EdGraph 全部节点的接口/内部 C++ 导出器（当前 Python/ ObjectToolset 均读不到 nodes）。
