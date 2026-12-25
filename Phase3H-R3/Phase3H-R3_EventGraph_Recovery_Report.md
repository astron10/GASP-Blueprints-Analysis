# Phase3H-R3 — EventGraph 数据流与事件绑定恢复报告

- 日期：2026-12-26；**最终状态：PARTIAL**（受保护资产零改动；EventGraph 仍因 12 个自定义 AnimNotify_Transition 节点 unresolved 不能导出，只读分析已完成可读部分）。
- 官方 ABP 实际路径为 `/Game/Blueprints/SandboxCharacter_CMC_ABP`；任务中 `/Game/Characters/UEFN_Mannequin/Animations/SandboxCharacter_CMC_ABP` 不存在（AssetRegistry 实查）。正式 ABP `/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player` 仍 Phase3G 未改。

## 1. EventGraph ��复程度

- `BlueprintDslToolset.Read(scope="EventGraph")` 仍返回 `Unresolved node types`，DSL 为空；12 个 unresolved：`AnimNotify_Transition: Animation Finished, No Valid Anim, Idle to Locomotion, Locomotion To Idle, State Changed, Pivot, "Broke" rotation, Idle Break, Turn In Place, Grounded to In Air, In Air to Locomotion, In Air to Idle`。未获得 GUID/class/pin/connection，因为该方式不返回节点对象；没有伪造节点。
- `EdGraph.nodes` Python protected；MCP `GetGraph` 返回 EdGraph ref，但 `ObjectToolset.GetProperties(["nodes"])` 返回 could not be read、`ListProperties` 为 []；`GetNodeInfos/GetConnectedSubgraph/GetNodeTypePins/GetPinValue` 存在但需要节点 refPath 种子，而无法枚举全部节点。`AnimBlueprintDslToolset` 不覆盖普通 EventGraph。
- Evidence：`Evidence/EventGraph_Nodes.json`（status=UNRESOLVED_EXPORT_BLOCKED, nodes=[]）、`EventGraph_Connections.json`、`EventGraph_Unresolved_Nodes.json`（12 条）、`EventGraph_CallGraph.json`（已验证函数调用图，EventGraph 部分 UNRESOLVED）。
- 没有从 AnimNotify_Transition 名称推断它直接调用 Setter；实际绑定仍 UNVERIFIED（Phase3H-R2 已导 Setter 仅写变量）。

## 2. 七项核心任务状态

| 任务 | 状态 | 结论 |
|---|---|---|
| A EventGraph 导出 | **PARTIAL** | 方法限制与 12 unresolved 已准确界定；节点/连接无完整导出，未伪报完整 |
| B CharacterProperties 更新链/字段 | **PARTIAL** | `Get_PropertiesForAnimation` 官方函数已导出，15字段来源 VERIFIED；`Update_PropertiesFromCharacter` 在 68 导出函数中无调用者 → 调用链（EventGraph/何时）UNRESOLVED |
| C CVar 更新链 | **PARTIAL** | `Update_CVarDrivenVariables` 函数体/7 CVar→变量 VERIFIED；无导出函数调用它，调用者/线程/更新频率 UNRESOLVED（函数头不标 threadsafe；Update_Logic 不含它） |
| D Rotation/OrientationIntent | **PARTIAL** | OrientationIntent=K2_GetActorRotation() VERIFIED；AimingRotation=IsLocallyControlled?GetControlRotation:GetBaseAimRotation VERIFIED；官方 AnimBP ControlRotation 的写入位置 UNRESOLVED |
| E AnimNotify/StateMachine 绑定 | **PARTIAL** | 已导出 StateEntry 回调调用 SetBlendStackAnimFromChooser、Notify setters 逻辑；AnimNotify→Setter 绑定因 EventGraph unresolved 未证实 |
| F BlendStackInputs 全字段 | **PARTIAL** | Anim/Loop/StartTime/BlendTime/BlendProfile/Tags 赋值逻辑 VERIFIED；Previous_BlendStackInputs 只有 SetBlendStackAnimFromChooser 写入 VERIFIED；BlendCurve 写入来源 UNRESOLVED（仅 CDO 默认 Linear） |
| G Trajectory ACF 兼容 | **PARTIAL** | 官方函数实际输入/参数与 Hyper C++现有适配已对照；PoseSearch 库内部直接读取 CMC 哪些属性、ACF CMC 语义差异 NOT_VERIFIED，未伪称已验证 |

## 3. 新发现的关键调用链（实读导出 DSL）

- `BlueprintThreadSafeUpdateAnimation(DeltaTime)`：若 `HasOwningActor && UseThreadSafeUpdateAnimation` → `Update_Logic`。
- `Update_Logic`（threadsafe true）→ `Update_Trajectory` → `Update_EssentialValues` → `Update_States` → 若 UseExperimentalStateMachine 则 `Update_MovementDirection` 否则 `Update_TargetRotation`。
- `Update_Logic` 不调用 `Update_CVarDrivenVariables`/`Update_PropertiesFromCharacter`；68 导出函数中这两者除定义外无调用者 → 调用者为未导出的 EventGraph（UNRESOLVED，不是已验证结论）。
- `Update_CVarDrivenVariables` CVar 映射：OffsetRootBoneEnabled、MMDatabaseLOD、OffsetRootTranslationRadius、UseThreadSafeUpdateAnimation、DebugExperimentalStateMachine、UseExperimentalStateMachine、LocomotionSetup（DDCVar.LocomotionSetupCMC，后 Conv_IntToBool 覆盖 UseExperimentalStateMachine）。函数头无 threadsafe；其调用线程/时机 UNRESOLVED；CVar 注释说明 GameThread 缓存供 threadsafe 后续使用。
- 官方 `SandboxCharacter_CMC.Get_PropertiesForAnimation` 返回结构 `S_CharacterPropertiesForAnimation`：字段源见 CharacterProperties 报告。

## 4. 未解决阻塞

1. 12 个 `AnimNotify_Transition:*` 自定义事件节点无法被 BlueprintDslToolset 解析 → EventGraph 为空。
2. 无现有只读 API 能列出 EdGraph 全节点；`GetNodeInfos` 需节点种子。最小可行方案：修复/注册自定义 AnimNotify K2 节点类型后重读 EventGraph，或提供可列节点的内部只读导出。
3. `Update_PropertiesFromCharacter`/`Update_CVarDrivenVariables` 实际调用者/时机/线程、ControlRotation 写入位置、AnimNotify→Setter 触发路径、BlendCurve 写入源未解决。

## 5. 对 Phase3H-4 的影响

已获得真实节点级依据的功能逻辑（DynamicPlayRate、IsAnimationAlmostComplete、Notify setters、SetBlendStackAnimFromChooser、Update_States、Get_DesiredFacing、Get_PropertiesForAnimation 字段源、OrientationIntent 来源）。但 EventGraph 驱动/回调时序、ControlRotation 更新源与 Notify 绑定阻塞仍在，**不具备进入 Phase3H-4 完整兼容层实现的条件**；需先解决 EventGraph 导出或接受明确的分阶段阻塞方案。

## 6. 交付

见本目录 Markdown 文件及 `Evidence/` 下 JSON/原始 DSL；主验证证据 `Phase3H-R3_Export_Validation` 见 `Phase3H-R3_Asset_Integrity_Report.md` 与 Evidence 哈希基线。所有受保护文件 SHA256 开始=结束（见完整性报告）。
