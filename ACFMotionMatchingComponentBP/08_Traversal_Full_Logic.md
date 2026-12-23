# 08 — Traversal 全逻辑深读(ACFMotionMatchingComponentBP)

依据:全部 28 个图的 `read_graph_dsl`(高层语义)+ `get_node_infos`(原始节点/Pin/连接)交叉验证。逐 Pin 连接见 `09_Graph_Connections.md` 与 `Graphs/*.json`;下文引用的节点名均可在对应 JSON 中找到。

## 0. 总览:遍历(Traversal)系统

该组件是 Lyra 风格的运动匹配遍历系统:

- **触发入口**:`TriggerTraversal`(按住类型,ForOneFrame)/`StartTraversal`(按下类型,ForDuration)/`EventTick` 下落态自动尝试(DebugType=None,Inputs=默认)。
- **检测核心**:`TryTraversalAction`(264 节点,前/后缘检测 + 房间检查 + Chooser 选蒙太奇)。
- **兜底检测**:`GenericTryTravesal`(64 节点,通用可翻越物检测,`TryVaultEverything` 时使用)。
- **执行**:`PerformTraversalAction`(EventGraph 自定义事件,播放蒙太奇 + 运动变形 + 移动模式切换)。
- **网络**:`Traversal_Server`(Server RPC 惯例)→ `Traversal_ServerImplementation`;客户端结果经 RepNotify 变量 `TraversalResult` 同步(`OnRep_TraversalResult` → `PerformTraversalAction`)。
- **动画蓝图协同**:把检测变换经接口 `BPI_InteractionTransform::SetInteractionTransform` 传给 AnimBP;MovementMode/Gait 经 `ACFMMTemplateABP` 类函数读取。

```
TriggerTraversal/StartTraversal/EventTick(下落)
        │
        ▼
TryTraversalAction ──失败──▶ return (TraversalCheckFailed, MontageSelectionFailed)
        │ 成功                    StartTraversal 失败时 → Jump 兜底
        ▼
[客户端] SetTraversalResult(RepNotify) ─▶ OnRep_TraversalResult ─┐
[客户端→服务器] Traversal_Server(TraversalRep) ─▶ Traversal_ServerImplementation ─┤
                                                                  ▼
                                                    PerformTraversalAction
        ┌──────────────────────────────────────────────────────────┘
        ▼
UpdateWarpTargets → OnTraversalStart → PlayMontage(chosenMontage)
   then: DoingTraversal=true → 忽略碰撞组件 → MOVE_Flying
   OnCompleted: DoingTraversal=false → 恢复碰撞 → MOVE_Walking → Delay(IgnoreCorrectionsDelay) → OnTraversalEnd
   OnInterrupted: (空)
```

## 1. TryTraversalAction(检测主流程,264 节点)

签名:`TryTraversalAction(Inputs: S_TraversalCheckInputs, DebugType: EDrawDebugTrace) → TraversalCheckFailed: Bool, MontageSelectionFailed: Bool`
局部变量:`TraversalCheckResult, ActorLocation, CapsuleRadius, CapsuleHalfHeight, HasRoomCheck_FrontLedgeLocation, HasRoomCheck_BackLedgeLocation, TopSweepResult, DrawDebugLevel, DrawDebugDuration, ValidMontages`

### 阶段 A — 准备(节点 K2Node_VariableGet/Set 系列)
1. 取 `Mesh` → `GetAnimInstance` → `MotionMatch(AnimInstance, ValidMontages, PoseHistory)`(PoseSearch)→ **PoseSearchBlueprintResult**(含 SelectedAnim/chosenMontage 候选)。
2. 复制胶囊体几何:`ActorLocation=CharOwner 位置`,`CapsuleRadius/ HalfHeight=GetScaledCapsuleRadius/HalfHeight(CapsuleComponent)`。
3. `DrawDebugLevel=Draw Debug`,`DrawDebugDuration=Debug Duration`。

### 阶段 B — 前缘检测(K2Node_CallFunction_42 CapsuleTraceByChannel)
- 起点 = `ActorLocation + Inputs.TraceForwardDistance * Inputs.Direction`(方向/距离来自 `GetTraversalCheckInputs`,见 §2)。
- 通道 `TraceTypeQuery1`(Visibility),DrawDebug 按 `DrawDebugLevel>=2` 时用 DebugType。
- **命中** → `CastToLevelBlock_Traversable(hitComponent)`:
  - then:`SetMembersInS_TraversalCheckResult(TraversalCheckResult, hit)`(写入 hitComponent/FrontLedge 系列)→ `GetLedgeTransforms(LevelBlock, hit, ActorLocation, TraversalCheckResult)`(外部资产 LevelBlock_Traversable 提供缘几何)→ `SetSkipBack(false)` → 调试球(`DrawDebugLevel>=1`)。
  - CastFailed(非 Traversable 几何):`if TryVaultEverything:` → `GenericTryTravesal(TraversalCheckResult)`(§3):
    - 成功 → 把通用结果并入 TraversalCheckResult → `SetSkipBack(true)`
    - 失败 → `return (true, false)`(TraversalCheckFailed)
  - **未命中** → `return (true, false)`。

### 阶段 C — 前缘站姿空间检查(HasRoomCheck)
1. `HasRoomCheck_FrontLedgeLocation = FrontLedgeLocation + FrontLedgeNormal*(CapsuleRadius+2) + (0,0,CapsuleHalfHeight+2)`。
2. `if not SkipBack:` 胶囊体从 `ActorLocation` 扫到该点(`DrawDebugLevel>=3` 时绘制):
   - 被阻挡或初始重叠(`NORBoolean(blocking, initialOverlap)` 为假)→ `SetMembersInS_TraversalCheckResult(hasFrontLedge=false)` → `return (true, false)`(空间不足,不遍历)。

### 障碍高度与深度
3. `ObstacleHeight = Int_CalculateObstacleHegiht(ActorLocation, CapsuleHalfHeight, FrontLedgeLocation)`(§4)写回结果结构体。
4. `HasRoomCheck_BackLedgeLocation` 同 §C.1 公式(基于 BackLedgeLocation/Normal)。
5. **顶部扫掠** `TopSweepResult`:胶囊从 `HasRoomCheck_FrontLedgeLocation` 扫到 `HasRoomCheck_BackLedgeLocation`:
   - **未命中**(头顶无遮挡,`not returnvalue_2`)→ `ObstacleDepth = VectorLengthXY(FrontLedgeLocation - BackLedgeLocation)`;再从 BackLedge 向下扫 50cm 找**BackFloor**:
     - 命中 → `hasBackFloor=true, BackFloorLocation=ImpactPoint, BackFloorHeight=|ImpactPoint - BackLedgeLocation|`
     - 未命中 → `hasBackFloor=false`
   - 命中(头顶遮挡)→ ObstacleDepth=VectorLengthXY(TopSweep hit - FrontLedgeLocation) 且 `hasBackFloor=false` → `return (true, false)`。

### 阶段 D — 动作类型 + Chooser 选蒙太奇
6. `ActionType = SelectActionType(TraversalCheckResult)`(§5)写回结构体。
7. `EvaluateChooser(CHT_TraversalAnims, MakeS_TraversalChooserInputs(结果结构体 8 个字段, MovementMode, Gait, 速度XY))`(Chooser 表资产 `CHT_TraversalAnims`):
   - execute:`SetValidMontages(ChooserOutputs)`,调试打印(Has Front Ledge/Back Ledge/Back Floor/Obstacle Height/Depth/Back Ledge Height + ActionType 枚举名)。

### 阶段 E — 提交(动作类型有效时)
8. `if ActionType != None(NewEnumerator0)`:
   - `CastToBPI_InteractionTransform(AnimInstance)` → `SetInteractionTransform(MakeTransform(FrontLedgeLocation, MakeRotFromZ(FrontLedgeNormal)))` — 把交互变换交给运动匹配 AnimBP。
   - `CastToAnimMontage(PoseSearchResult.SelectedAnim)`:
     - then:`SetMembersInS_TraversalCheckResult(chosenMontage=Montage, ...)`,**SetTraversalResult(RepNotify 触发 OnRep)**,`PerformTraversalAction`(本地),`Traversal_Server(TraversalResult)`(RPC 复制),`return (false, false)`。
     - CastFailed:打印 "Failed To Find Montage!" → `return (false, true)`(MontageSelectionFailed)。
9. `else return (true, false)`。

## 2. GetTraversalCheckInputs(输入向量/距离,17 节点)

`switch on EMovementMode(GetMovementMode(CharacterMovement))`:

| MovementMode | Direction | TraceForwardDistance | 其余 |
|---|---|---|---|
| MOVE_None | CharOwner.ActorForwardVector | `MapRangeClamped(UnrotateVector(Velocity, ActorRotation), 0..500 → 75..350)` | 全零 |
| MOVE_Walking / MOVE_NavWalking | (空分支,落到 Falling) | | |
| MOVE_Falling | CharOwner.ActorForwardVector | 0 | 全零 |
| MOVE_Swimming / MOVE_Flying / MOVE_Custom | (默认分支) | | |

返回 `S_TraversalCheckInputs`(Direction, TraceForwardDistance, FrontLedgeNormal/BackLedgeNormal=零向量, …)。

## 3. GenericTryTravesal(通用可翻越检测,64 节点)

签名:`GenericTryTravesal(StructRef) → OutTraversal, Success`
依赖 `ACF_VaultFunctionLibrary_BP` 的静态函数与本地组件 `ACF_VaultComponent_BP`:

1. `_impactpoint = FindVaultableFrontEdge(CharOwner, ACF_VaultComponent_BP, Vaultable, ShowDebug)`(首次调用取命中点)。
2. `SetACF_VaultComponent_BP(GetComponentByClass(CharOwner, ACFVaultComponentBP_C))`;同步 ActorLocation/ForwardVector/ShowDebug 到 Vault 组件。
3. 前向短胶囊扫掠(半径 30/高 60,距离 = TraceForwardDistance)找阻挡物 → 命中则 `SetVaultable(hitActor)`。
4. `(_bValid, _topEdgeHit) = FindVaultableFrontEdge(...)`:
   - 有效 → `SetFrontEdge(topEdgeHit)`, `SetVaultDir(ProjectVectorOnToPlane(LookAt(ActorLocation→impactpoint).Forward, +Z))`,并把 FrontEdge 命中写入 `OutTraversal`(含 `-40cm` 的 FrontLedgeLocation 变体、反向 Normal)。
   - 无效 → `return (0, false)`。
5. `(_bFoundBackEdge, _backEdgeTraceHit) = FindVaultableBackEdge(CharOwner, FrontEdge, VaultDir, 500, ShowDebug)` → 写 `OutTraversal`(hasBackLedge 与 BackLedgeLocation/Normal)→ `return (OutTraversal, true)`。

> 对应外部依赖:`ACF_VaultFunctionLibrary_BP`(FindVaultableFrontEdge/FindVaultableBackEdge)、`ACFVaultComponentBP`(Vaultable/FrontEdge/VaultDir/ShowDebug/OutTraversal 等成员变量宿主)。

## 4. Int_CalculateObstacleHegiht(5 节点)

```
ObstacleHeight = | (OwnerLocation - (0,0,CapsuleHalfHeight)) - FrontEdgeLocation |
```
即脚底(角色位置减半胶囊高)到前缘的竖直高差(内部函数,非纯)。

## 5. SelectActionType(动作类型判定,28 节点)

签名:`SelectActionType(Traversal: S_TraversalCheckResult) → E_TraversalActionType`

| 条件(按顺序) | 结果 |
|---|---|
| hasFrontLedge && hasBackLedge | `NewEnumerator1` = **Hurdle** |
| hasFrontLedge && hasBackFloor | `NewEnumerator2` = **Vault** |
| hasFrontLedge && ObstacleHeight ∈ [TraversalHeightTreshaold, 275] | `NewEnumerator3` = **Mantle** |
| 其余 | `NewEnumerator0` = **None** |

(枚举名-枚举值映射来自 CDO 中 `E_TraversalActionType` 的显示顺序 ["None","Hurdle","Vault","Mantle"];`TraversalHeightTreshaold` 为本蓝图可调变量。)

## 6. Int_SelectActionTypeAndMontages(11 节点)

与 TryTraversalAction 阶段 D 相同的 `EvaluateChooser(CHT_TraversalAnims, ...)` 调用,返回 `(ChooserOutputs, PoseSearchResult)` — 供外部按需复算(当前主要供潜在 AnimBP/其他系统调用)。

## 7. UpdateWarpTargets(运动变形目标,67 节点)

1. **FrontLedge**:`AddOrUpdateWarpTargetFromLocationAndRotation(MotionWarping, "FrontLedge", FrontLedgeLocation + (0,0,0.5), MakeRotFromX(-FrontLedgeNormal))`。
2. **BackLedge**(仅 Hurdle/Vault):`GetMotionWarpingWindowsForWarpTargetFromAnimation(chosenMontage, "BackLedge")`:
   - 窗口存在 → `AnimatedDistanceFromFrontLedgeToBackLedge = GetCurveValueFromAnimation(Montage, "Distance_From_Ledge", window.StartTime)` → `AddOrUpdateWarpTarget("BackLedge", BackLedgeLocation)`
   - 否则 `RemoveWarpTarget("BackLedge")`。
3. **BackFloor**(仅 Vault):同样取 `"BackFloor"` 窗口:
   - 窗口存在 → `AnimatedDistanceFromFrontLedgeToBackFloor = 曲线值` → BackFloor 位置 = `BackLedgeLocation + BackLedgeNormal * |AnimatedDistFrontToBackLedge - AnimatedDistFrontToBackFloor|`,Z 取 BackLedgeLocation.Z → AddOrUpdate
   - 否则移除。

> Motion Warping 资源:组件引用 `/Script/MotionWarping` 的 `MotionWarpingComponent`(变量 `MotionWarping`,BeginPlay 缓存);曲线名 `Distance_From_Ledge` 定义在遍历蒙太奇资产(`CHT_TraversalAnims` 所选动画)。

## 8. 网络与状态同步

- `Traversal_Server(TraversalRep)` → `Traversal_ServerImplementation(TraversalRep)`:`SetTraversalResult(TraversalRep)`(RepNotify)→ `PerformTraversalAction`。客户端检测成功后:本地 SetTraversalResult + PerformTraversalAction + `Traversal_Server` 请求服务器同步。
- `OnRep_TraversalResult`(模拟端)→ `PerformTraversalAction`。
- `OnTraversalStart` / `OnTraversalEnd`:切换 `CharacterMovement.bIgnoreClientMovementErrorChecksAndCorrection` 与 `bServerAcceptClientAuthoritativePosition`(遍历期间允许客户端权威位置,防止纠偏回拉)。
- 注:事件/函数的 Reliable 位 MCP 未暴露,`*_Server` + `_Implementation` 的成对结构是 UE Server RPC 的标准产物,此处按惯例标注(见 00 报告限制章节)。

## 9. 音频协同(遍历落地/跳跃)

- `PlayAudioEvent(Value: GameplayTagName, VolumeMultiplier, PitchMultiplier)`:`GetComponentByClass(Owner, ACFEffectsManagerComponentBP_C)` → `TriggerFootstep` → `PlaySoundAtLocation(GetSoundFromFoleyEvent(FoleyAudioBank, Value), Mesh.WorldLocation, ...)`。
- 事件标签:`Foley.Event.Jump`(CustomOnJumpedEvent)、`Foley.Event.Land`(CustomOnLandedEvent),音量按落地/跳跃速度 MapRangeClamped。

## 10. 外部依赖(Traversal 相关汇总)

| 依赖 | 角色 |
|---|---|
| `S_TraversalCheckInputs / S_TraversalCheckResult / S_TraversalChooserInputs / S_TraversalChooserOutputs`(UserDefinedStruct) | 检测输入/结果/Chooser IO 结构体 |
| `E_TraversalActionType / E_Gait / E_AnalogStickBehavior`(UserDefinedEnum) | 动作类型/步态/摇杆行为 |
| `CHT_TraversalAnims`(Chooser 表) | 由结果 + MovementMode + Gait + 速度选择 Montage(PoseSearch 生态) |
| `/Script/PoseSearch` + `/Script/Chooser` | MotionMatch 节点与 EvaluateChooser 节点的原生层 |
| `BPI_InteractionTransform`(蓝图接口) | `SetInteractionTransform(FrontLedge Transform)` 传给 AnimBP |
| `LevelBlock_Traversable`(蓝图) | 可遍历方块,提供 GetLedgeTransforms |
| `ACF_VaultFunctionLibrary_BP` + `ACFVaultComponentBP` | 通用翻越检测(前缘/后缘查找) |
| `ACFEffectsManagerComponentBP` + `DABP_FoleyAudioBank` | 遍历相关音效触发 |
| `/Script/MotionWarping` + `/Script/AnimationWarpingRuntime` | MotionWarping 组件与 Montage 曲线读取 |
| `/Engine/EditorBlueprintResources/StandardMacros` | IsValid 宏实例(GetDesiredGait) |
