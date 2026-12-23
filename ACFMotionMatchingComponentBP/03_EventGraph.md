# 03 — EventGraph

- 文件: `Graphs/EventGraph.json` | 节点数: 106 | 连接数: 105

## 自定义事件与绑定事件(Entry 节点)

| 节点 | 类型 | 事件名 | 参数(输出 Pin) | 位置 |
|---|---|---|---|---|
| K2Node_Event_2 | AddEvent|EventBeginPlay | EventBeginPlay | (无) | -1264,-368 |
| K2Node_Event_4 | AddEvent|EventTick | EventTick | `DeltaSeconds`:Float (single-precision) | -192,464 |
| K2Node_Event_0 | AddEvent|Custom|HandleLanded | Custom|HandleLanded | `Hit`:Hit Result Structure (by ref) | -1072,1312 |
| K2Node_CustomEvent_0 | AddEvent|Custom|PerformTraversalAction | Custom|PerformTraversalAction | (无) | -1074,1897 |
| K2Node_Event_1 | AddEvent|Custom|OnJumped | Custom|OnJumped | (无) | -1056,832 |
| K2Node_CustomEvent_19 | AddEvent|Custom|CustomOnLandedEvent | Custom|CustomOnLandedEvent | `LandVelocity`:Vector | -464,1312 |
| K2Node_CustomEvent_22 | AddEvent|Custom|CustomOnJumpedEvent | Custom|CustomOnJumpedEvent | `GroundSpeedBeforeJump`:Float (double-precision) | -464,832 |
| K2Node_CustomEvent_1 | AddEvent|Custom|OnCharacterMovementUpdated_Event | Custom|OnCharacterMovementUpdated_Event | `DeltaSeconds`:Float (single-precision), `OldLocation`:Vector, `OldVelocity`:Vector | -1072,512 |
| K2Node_CustomEvent_3 | AddEvent|Custom|Traversal_Server | Custom|Traversal_Server | `TraversalRep`:S Traversal Check Result Structure | -1074,2105 |
| K2Node_CustomEvent_4 | AddEvent|Custom|UpdateInputState_Server | Custom|UpdateInputState_Server | `CharacterInputState`:Character Input State Structure | -1072,272 |
| K2Node_Event_3 | AddEvent|Custom|OnWalkingOffLedge | Custom|OnWalkingOffLedge | `PreviousFloorImpactNormal`:Vector (by ref), `PreviousFloorContactNormal`:Vector (by ref), `PreviousLocation`:Vector (by ref), `TimeDelta`:Float (single-precision) | 1056,880 |
| K2Node_CustomEvent_5 | AddEvent|Custom|SetWantsWalk | Custom|SetWantsWalk | `WantsToWalk`:Boolean | -768,3136 |
| K2Node_CustomEvent_2 | AddEvent|Custom|Sprint | Custom|Sprint | `Sprint`:Boolean | -912,2864 |
| K2Node_CustomEvent_8 | AddEvent|Custom|TriggerTraversal | Custom|TriggerTraversal | (无) | -768,3536 |
| K2Node_CustomEvent_7 | AddEvent|Custom|StartTraversal | Custom|StartTraversal | (无) | -704,4080 |
| K2Node_CustomEvent_10 | AddEvent|Custom|Aim | Custom|Aim | `WantsToAim`:Boolean | -576,4784 |
| K2Node_CustomEvent_6 | AddEvent|Custom|SetInput | Custom|SetInput | `InputVector`:Vector 2D Structure | -496,5072 |

## 事件执行流(依据节点连接还原)

以下执行流由 EventGraph 的 106 个节点的 Pin 连接(`Graphs/EventGraph.json` 的 `links`)与 DSL 交叉验证还原。每个事件都是独立的执行根(K2Node_Event/K2Node_CustomEvent)。

### EventBeginPlay(K2Node_Event_2, pos -1264,-368)
1. `UpdateReferences`(Movement|UpdateReferences)— 缓存 CharacterMovement/MotionWarping/Mesh/Capsule 等引用
2. `BindEventToLandedDelegate(CharOwner, CreateEvent(HandleLanded))` — 把 HandleLanded 绑定到角色 Landed 委托
3. `if GetLocalRole(CharOwner) == ROLE_SimulatedProxy:` → `AssignOnCharacterMovementUpdated(CharOwner, CreateEvent(OnCharacterMovementUpdated_Event))` — 仅模拟代理绑定移动更新事件

### EventTick(K2Node_Event_4, pos -192,464)
1. `SyncACFData`
2. `UpdateMovement_PreCMC`
3. `if IsFalling(CharacterMovement):` → `TryTraversalAction(Inputs=默认值, DebugType=None)`(下落状态下每帧尝试遍历检测)

### UpdateInputState_Server(CharacterInputState)(K2Node_CustomEvent_4, Server RPC 惯例)
→ `SetCharacterInputState(CharacterInputState)`

### OnCharacterMovementUpdated_Event(DeltaSeconds, OldLocation, OldVelocity)(K2Node_CustomEvent_1)
→ `UpdatedMovementSimulated(OldVelocity)`

### OnJumped(K2Node_Event_1, 角色委托)
→ `CustomOnJumpedEvent(VectorLengthXY(GetVelocity(CharacterMovement)))`

### CustomOnJumpedEvent(GroundSpeedBeforeJump)(K2Node_CustomEvent_22)
→ `PlayAudioEvent("Foley.Event.Jump", MapRangeClamped(GroundSpeedBeforeJump, 0..500 → 0.5..1.0))`

### OnWalkingOffLedge(PreviousFloorImpactNormal, PreviousFloorContactNormal, PreviousLocation, TimeDelta)(K2Node_Event_3)
→ `UnCrouch(CharOwner)`

### HandleLanded(Hit)(K2Node_Event_0, 由 BeginPlay 绑定到角色 Landed 委托)
→ `CustomOnLandedEvent(GetVelocity(CharacterMovement))`

### CustomOnLandedEvent(LandVelocity)(K2Node_CustomEvent_19)
1. `SetLandVelocity(LandVelocity)`
2. `PlayAudioEvent("Foley.Event.Land", MapRangeClamped(速度, -500..-900 → 0.5..1.5))`
3. `SetJustLanded(true)`
4. `RetriggerableDelay(0.3)`
5. `SetJustLanded(false)`

### PerformTraversalAction(K2Node_CustomEvent_0)— 播放遍历动作
1. `UpdateWarpTargets` — 设置 FrontLedge/BackLedge/BackFloor 运动变形目标
2. `OnTraversalStart` — CharacterMovement.bIgnoreClientMovementErrorChecksAndCorrection=true, bServerAcceptClientAuthoritativePosition=true
3. `PlayMontage(Mesh, TraversalResult.chosenMontage, BlendIn/BlendOut 取自结果)`:
   - **then**: `SetDoingTraversalAction(true)` → `IgnoreComponentWhenMoving(CapsuleComponent, TraversalResult.hitComponent, true)` → `SetMovementMode(CharacterMovement, MOVE_Flying)`
   - **OnCompleted**: `SetDoingTraversalAction(false)` → `IgnoreComponentWhenMoving(CapsuleComponent, hitComponent, false)` → `SetMovementMode(MOVE_Walking)` → `RetriggerableDelay(IgnoreCorrectionsDelay)` → `OnTraversalEnd`
   - **OnInterrupted**: (无动作)

### Traversal_Server(TraversalRep)(K2Node_CustomEvent_3, Server RPC 惯例)
→ `Traversal_ServerImplementation(TraversalRep)`: `SetTraversalResult(TraversalRep)`(RepNotify 触发 OnRep)→ `PerformTraversalAction`

### Sprint(Sprint)(K2Node_CustomEvent_2)
→ `SetmembersinCharacterInputState(InputState, bSprint=Sprint)` → `UpdateInputState_Server(结构体)`

### SetWantsWalk(WantsToWalk)(K2Node_CustomEvent_5)
→ `SetmembersinCharacterInputState(InputState, bWantsToWalk=WantsToWalk)` → `UpdateInputState_Server(...)`

### Aim(WantsToAim)(K2Node_CustomEvent_10)
→ `SetmembersinCharacterInputState(InputState, bWantsToAim=WantsToAim)` → `UpdateInputState_Server(...)`

### SetInput(InputVector)(K2Node_CustomEvent_6)
→ `SetInputVector(InputVector)`

### TriggerTraversal(K2Node_CustomEvent_8)
→ `if not DoingTraversalAction:` → `TryTraversalAction(GetTraversalCheckInputs, DebugType=ForOneFrame)`

### StartTraversal(K2Node_CustomEvent_7)
1. `if not DoingTraversalAction:` → `TryTraversalAction(GetTraversalCheckInputs, DebugType=ForDuration)`
2. `if TraversalCheckFailed or MontageSelectionFailed:` → `Jump(CharOwner)`(检测失败则跳跃兜底)

### 输入事件 → RPC 链
Sprint/Aim/SetWantsWalk/SetInput 由外部(玩家蓝图)调用;前三个立即走 `UpdateInputState_Server` Server RPC 同步输入状态结构体。


## EventGraph DSL

```lisp
(event EventBeginPlay
  (Movement|UpdateReferences)
  (Character|BindEventtoLandedDelegate (Variables|Components|GetCharOwner) (EventDispatchers|CreateEvent))
  (if (Utilities|Enum|Equal(Enum) (Networking|GetLocalRole (Variables|Components|GetCharOwner)) "ROLE_SimulatedProxy")
    (Character|AssignOnCharacterMovementUpdated (Variables|Components|GetCharOwner) (EventDispatchers|CreateEvent))))

(event Custom|UpdateInputState_Server (CharacterInputState)
  (Variables|Input|SetCharacterInputState CharacterInputState))

(event EventTick (DeltaSeconds)
  (Movement|SyncACFData)
  (Movement|UpdateMovement_PreCMC)
  (if (Movement|IsFalling (Variables|Components|GetCharacterMovement))
    (Traversal|TryTraversalAction 0)))

(event Custom|OnCharacterMovementUpdated_Event (DeltaSeconds OldLocation OldVelocity)
  (Movement|UpdatedMovementSimulated OldVelocity))

(event Custom|OnJumped
  (CallFunction|CustomonJumpedEvent (Math|Vector|VectorLengthXY (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)))))

(event Custom|CustomOnJumpedEvent (GroundSpeedBeforeJump)
  (Default|PlayAudioEvent "(TagName=\"Foley.Event.Jump\")" (Math|Float|MapRangeClamped GroundSpeedBeforeJump 0.0 500.000000 0.500000 1.000000)))

(event Custom|OnWalkingOffLedge (PreviousFloorImpactNormal PreviousFloorContactNormal PreviousLocation TimeDelta)
  (Character|UnCrouch (Variables|Components|GetCharOwner)))

(event Custom|HandleLanded (Hit)
  (Class|ACFMMFullPlayerBP|CustomonLandedEvent (Transformation|GetVelocity (Variables|Components|GetCharacterMovement))))

(event Custom|CustomOnLandedEvent (LandVelocity)
  (Variables|Movement|SetLandVelocity LandVelocity)
  (Default|PlayAudioEvent "(TagName=\"Foley.Event.Land\")" (Math|Float|MapRangeClamped (ToolMenus|Get) -500.000000 -900.000000 0.500000 1.500000))
  (Variables|Movement|SetJustLanded true)
  (Utilities|FlowControl|RetriggerableDelay 0.300000)
  (Variables|Movement|SetJustLanded false))

(event Custom|PerformTraversalAction
  (Traversal|UpdateWarpTargets)
  (Traversal|OnTraversalStart)
  (Animation|Montage|PlayMontage (Variables|Default|GetMesh) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult))
    (:then
      (Variables|Traversal|SetDoingTraversalAction true)
      (Collision|IgnoreComponentWhenMoving (Variables|Default|GetCapsuleComponent) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) true)
      (Pawn|Components|CharacterMovement|SetMovementMode (Variables|Components|GetCharacterMovement) "MOVE_Flying"))
    (:OnCompleted
      (Variables|Traversal|SetDoingTraversalAction false)
      (Collision|IgnoreComponentWhenMoving (Variables|Default|GetCapsuleComponent) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)))
      (Pawn|Components|CharacterMovement|SetMovementMode (Variables|Components|GetCharacterMovement) (select (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "MOVE_Walking" "MOVE_Walking"))
      (Utilities|FlowControl|RetriggerableDelay (Variables|Traversal|GetIgnoreCorrectionsDelay))
      (Traversal|OnTraversalEnd))
    (:OnInterrupted)))

(event Custom|Traversal_Server (TraversalRep)
  (Traversal|Traversal_ServerImplementation TraversalRep))

(event Custom|Sprint (Sprint)
  (bind _structout (Utilities|Struct|SetmembersinCharacterInputState (Variables|Input|GetCharacterInputState) Sprint false))
  (|UpdateInputState_Server _structout))

(event Custom|SetWantsWalk (WantsToWalk)
  (bind _structout (Utilities|Struct|SetmembersinCharacterInputState (Variables|Input|GetCharacterInputState) WantsToWalk))
  (|UpdateInputState_Server _structout))

(event Custom|TriggerTraversal
  (if (not (Variables|Traversal|GetDoingTraversalAction))
    (Traversal|TryTraversalAction (Traversal|GetTraversalCheckInputs) "ForOneFrame")))

(event Custom|StartTraversal
  (if (not (Variables|Traversal|GetDoingTraversalAction))
    (bind (_traversalcheckfailed _montageselectionfailed) (Traversal|TryTraversalAction (Traversal|GetTraversalCheckInputs) "ForDuration"))
    (if (or _traversalcheckfailed _montageselectionfailed)
      (Character|Jump (Variables|Components|GetCharOwner)))))

(event Custom|Aim (WantsToAim)
  (bind _structout (Utilities|Struct|SetmembersinCharacterInputState (Variables|Input|GetCharacterInputState) WantsToAim))
  (|UpdateInputState_Server _structout))

(event Custom|SetInput (InputVector)
  (Variables|Default|SetInputVector InputVector))

```
