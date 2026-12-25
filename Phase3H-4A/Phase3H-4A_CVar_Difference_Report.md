# Phase3H-4A — CVar Difference Report

- 当前 Hyper `Update_CVarDrivenVariables()`（cpp 约 586-590）为空，仅注释“ProjectA exposes editable UPROPERTY instead of GASP CVars”。仍在 NativeThreadSafeUpdateAnimation 尾部 legacy 调用（空函数，不读 CVar）。
- 官方 `Update_CVarDrivenVariables`（R2 导出）：读取7项并写缓存：`a.animnode.offsetrootbone.enable→OffsetRootBoneEnabled`、`DDCvar.MMDatabaseLOD→MMDatabaseLOD`、`DDCvar.OffsetRootBone.TranslationRadius→OffsetRootTranslationRadius`、`DDCVar.ThreadSafeAnimationUpdate.Enable→UseThreadSafeUpdateAnimation`、`DDCvar.DrawCharacterDebugShapes→DebugExperimentalStateMachine`、`DDCVar.ExperimentalStateMachine.Enable`（结合 Force SM/MM Setup 标签）→UseExperimentalStateMachine、`DDCVar.LocomotionSetupCMC→LocomotionSetup`，最后 Conv_IntToBool(LocomotionSetup) 覆写 UseExperimentalStateMachine。
- 调用边界：R3 确认官方该函数在 68 导出函数中无调用者、函数头不标 threadsafe；EventGraph 未导出，真实调用者/频率/线程仍 UNRESOLVED。本阶段**未实现猜测的 CVar 路径、未在 ThreadSafe 函数读 CVar、未设常量、未修改配置/调用时机**。
- Hyper 当前差异：无官方 CVar 缓存字段（MMDatabaseLOD 等）；MMDatabaseChooser 由 ABP CDO `dense_database_chooser` 配置；UseExperimentalStateMachine 是现有可编辑属性（默认 false）而非 CVar/组件标签推导；OffsetRootBoneEnabled 等由现有 UPROPERTY 配置。状态：PARTIAL/UNRESOLVED，无代码改动。
