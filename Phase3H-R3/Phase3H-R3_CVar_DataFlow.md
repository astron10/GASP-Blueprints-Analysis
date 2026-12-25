# Phase3H-R3 — CVar 数据流

- 来源：官方 `Update_CVarDrivenVariables` 完整节点级 DSL（Phase3H-R2 Evidence `BlueprintDsl_Exports/Update_CVarDrivenVariables.dsl`）；JSON `Evidence/CVar_DataFlow.json`。
- 调用者：68 个官方导出函数中没有任何其他函数调用 `Update_CVarDrivenVariables`（Select-String 全目录搜索）；EventGraph 未能导出 → **调用者在 EventGraph/调用时机 UNRESOLVED**。
- 线程：函数导出头 `(fn \`Update_CVarDrivenVariables\`` **没有 :threadsafe true**（相比之下 Update_States/Update_Trajectory/Update_Logic 有 :threadsafe true）；`Update_Logic` 也不含该调用。是否在事件图 tick 的 GameThread 调用 **UNRESOLVED**，不能因为 CVar 读取非线程安全就断定。

| CVar | 类型 | 读取函数 → 缓存变量 |
|---|---|---|
| a.animnode.offsetrootbone.enable | bool | Update_CVarDrivenVariables → OffsetRootBoneEnabled |
| DDCvar.MMDatabaseLOD | int | → MMDatabaseLOD |
| DDCvar.OffsetRootBone.TranslationRadius | float | → OffsetRootTranslationRadius |
| DDCVar.ThreadSafeAnimationUpdate.Enable | bool | → UseThreadSafeUpdateAnimation |
| DDCvar.DrawCharacterDebugShapes | bool | → DebugExperimentalStateMachine |
| DDCVar.ExperimentalStateMachine.Enable | bool | → UseExperimentalStateMachine（与组件 tag Force SM Setup / Force MM Setup 组合） |
| DDCVar.LocomotionSetupCMC | int | → LocomotionSetup；随后 UseExperimentalStateMachine=Conv_IntToBool(LocomotionSetup) 覆写 |

- `CVar → 读取位置 → 缓存变量 → 使用位置 → 更新时机`：前3段 VERIFIED；`使用位置` 可在官方图/规则引用（LocomotionSetup→BlendListByInt; flags→state machine/blendstack; 见 Phase3H whole DSL）；`更新时机` UNRESOLVED（调用者未导出）。
- 是否每帧/仅初始化：UNRESOLVED。其他 CVar 在函数中完整列出如上；未发现其它 CVar 于该函数。
