# Phase3H-R2 — 官方函数/变量 ↔ Hyper 父类兼容性矩阵

- 日期：2026-12-25；只读分析。`Hyper` = 当前 `UHyperMotionMatchingAnimInstance`（只读查头文件证据；未改 C++）。
- 官方函数导出证据：`Evidence/BlueprintDsl_Exports/<name>.dsl`。官方变量列表：`Evidence/phase3hr2_official_symbols.json`。

## 1. 关键接口对照（已导出真实签名）

| 官方接口 | 官方真实签名/类型 | 官方实际用途（实读） | Hyper 是否已有 | 可否 Blueprint 等价 | 本轮结论 |
|---|---|---|---|---|---|
| `Get_DynamicPlayRate(BlendStackInput : AnimNodeReference Structure (by ref)) -> Float(double)` threadsafe | 同上 | 用当前 BlendStack anim 的 `Enable_Warping / MoveData_Speed / MinDynamicPlayRate / MaxDynamicPlayRate` 曲线、Speed2D 计算 Lerp/Clamp/SafeDivide 动态播放率；缺曲线回1 | 无 | **可以**（需 AnimNodeReference 参数、BlendStack 库与曲线读取；纯 Blueprint） | 逻辑已导出，未实现 |
| `IsAnimationAlmostComplete() -> Boolean` threadsafe | 同上，无输入 | ConvertToBlendStackNodePure(AnimNodeReference|State Machine Blend Stack)；非循环且 TimeRemaining<=0.75 | 无 | 可以（依赖 StateMachine BlendStack AnimNodeReference 获取方式） | 已导出，未实现 |
| `Set_NotifyTransition_ReTransition(ReTransition:Boolean)` | 同上 | set `NotifyTransition_Re-Transition`=参数 | 无 | 可（变量+函数；需 AnimNotify绑定才能触发） | 已导出，未实现 |
| `Set_NotifyTransition_ToLoop(ToLoop:Boolean)` | 同上 | set `NotifyTransition_ToLoop`=参数 | 无 | 可 | 已导出，未实现 |
| `SetBlendStackAnimFromChooser(StateMachineState : E_ExperimentalStateMachineState=NewEnumerator0, ForceBlend:Boolean=true)` threadsafe | 同上 | set StateMachineState/Previous_BlendStackInputs，清 NoValidAnim/Notify，EvaluateChooser2，填 BlendStackInputs，MotionMatch 覆盖，NoValidAnim 等 | 无 | 可（依赖官方 Chooser/BlendStack/HyperMotionMatching 替代；逻辑复杂） | 已完整导出，未实现 |
| `Update_States()` threadsafe | 无参无返 | LastFrame缓存；MovementMode/RotationMode/Gait/Stance来自 CharacterProperties；MovementState由 IsMoving 二分支 NewEnumerator0/4 | **有同名 C++ 函数**，但从 CMC Velocity 等自行算，不读 CharacterProperties；值域 EHyperMM* 不同 | 官方图不能直接覆盖 C++ 函数名；需独立适配变量/函数或 C++ 授权 | **名称相同但实现不同，不能等同** |
| `Update_PropertiesFromCharacter()` | 无参无返 | 调接口 BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation(GetOwningActor) → self.CharacterProperties | 无 | 需要实现相同接口或等价读取（Hyper 父类无 CharacterProperties 结构） | 未实现 |
| `Update_CVarDrivenVariables()` | 无参无返 | 读 6 个 CVar 写 7 个变量（含 LocomotionSetup/UseExperimentalStateMachine） | 有同名 C++ 函数（其实现不同；读取 Hyper 自身设置） | 不能直接重名覆盖 C++；需独立适配 | 未实现 |
| `Get_DesiredFacing() -> Quat` threadsafe | 无输入 | 非SM：Trajectory +0.5s Facing；SM：ComposeRotators(TargetRotation, Yaw -90) 转 Quat | **有同名 C++ 函数**；实现不一定相同 | 不可同名覆盖 C++；需等价值或核对 | 名称相同、实现依据官方导出保留，不能当已一致 |
| `Get_MMBlendTime` / `Get_MMNotifyRecencyTimeOut` / `Get_MMInterruptMode` | 官方函数图已有导出（见对应 DSL） | 官方 AnimGraph/回调使用 | 现有 Hyper C++ 有同名方法 | 否需覆盖（目前 Phase3G 引用 C++ 版本） | 不重新实现，避免冲突 |
| `ShouldTurnInPlace` / `IsPivoting` / `EnableSteering` / `IsMoving` / `IsStarting` / `JustLanded_Light` 等 | 官方均有导出 | 官方规则/图使用 | Hyper header 有多个同名/近似；不能仅名字认定语义一致 | 需逐项比对（本轮仅导出/签名对照） | 不可直接视作等价 |
| `BlendStackInputs` | struct `/Game/Blueprints/Data/S_BlendStackInputs` | BlendStack_3 输入；SetBlendStackAnimFromChooser setmembers | 无（C++ 无） | 可做 BP 变量（需官方赋值逻辑） | 未实现 |
| `LocomotionSetup` | int；CVar `DDCVar.LocomotionSetupCMC` | BlendListByInt.ActiveChildIndex；还用 Conv_IntToBool 设 UseExperimentalStateMachine | 无（C++ 无） | 可做 BP 变量+CVar读取 | 未实现 |
| `ControlRotation` | 官方变量（未在导出函数中发现赋值；仅 Debug 读 Controller.GetControlRotation） | 官方 TurnInPlace/AimOffset 等使用；来源可能 EventGraph/CharacterProperties；**未证实** | Hyper 父类有属性但只读、无写入 | 需 EventGraph 完整导出后才能可靠实现 | **未解决** |
| `NoValidAnim` / `NotifyTransition_Re-Transition` / `NotifyTransition_ToLoop` | 官方 bool 成员变量 | 见 BlendStack/StateMachine 导出 | 无（C++ 无） | 可做 BP 变量 | 未实现 |

## 2. 官方存在而 Hyper 不存在的已确认接口

`BlendStackInputs`, `Previous_BlendStackInputs`, `StateMachineState`, `NoValidAnim`, `NotifyTransition_Re-Transition`, `NotifyTransition_ToLoop`, `LocomotionSetup`, `Get_DynamicPlayRate`, `IsAnimationAlmostComplete`, `SetBlendStackAnimFromChooser`, `Set_NotifyTransition_*`, `Update_PropertiesFromCharacter`, `CharacterProperties` 结构读取链（官方 `BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation`），以及官方 E_MovementMode 扩展值（SLIDING/TRAVERSING/RAGDOLL/FLYING）。

## 3. 同名不一定等价（特别提示）

- `Update_States`：官方从 `CharacterProperties` 读 MovementMode/RotationMode/Gait/Stance（`Update_States.dsl`），并写官方枚举值 NewEnumerator0/4；Hyper C++ 从 ACF CMC / MotionComp 读取并写 EHyperMM* 枚举，`GetGait` 等值域不同 → **不能仅凭同名视为等价**。
- `Update_CVarDrivenVariables`、`Get_DesiredFacing`、`ShouldTurnInPlace`、`IsPivoting` 等 Hyper C++ 已有同名函数但其实现不是官方导出的节点实现；如需在 Blueprint 覆盖会冲突，必须通过新的适配函数名/变量或经授权改 C++（禁改）。
- Phase3G 有效的根 Chooser 只依赖4个字段（MovementMode/Stance/MovementState/Gait），该路径已通过；替换成官方 StateMachine 的完整数据链不能破坏它。
