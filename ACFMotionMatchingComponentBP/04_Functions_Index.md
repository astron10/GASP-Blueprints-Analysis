# 04 — Functions Index (全部 27 个函数)

父类: `/Script/Engine.ActorComponent`。签名取自 FunctionEntry(参数=Entry 输出 Pin)与 FunctionResult(返回值=Result 输入 Pin)节点,局部变量来自 `list_variables(graph)`。

## OnRep_TraversalResult

- Graph: `Graphs/OnRep_TraversalResult.json` | 节点数: 2 | 连接数: 1
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - |PerformTraversalAction

### DSL

```lisp
(fn OnRep_TraversalResult ()
  (CallFunction|PerformTraversalAction))

```

## PlayAudioEvent

- Graph: `Graphs/PlayAudioEvent.json` | 节点数: 10 | 连接数: 13
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `Value` : Gameplay Tag Structure
  - `VolumeMultiplier` : Float (single-precision) (default=1.000000)
  - `PitchMultiplier` : Float (single-precision) (default=1.000000)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: Effects
- 本图调用的其他函数/事件: 
  - Actor|GetComponentByClass, Audio|PlaySoundAtLocation, Components|GetOwner, Effects|TriggerFootstep, Transformation|GetWorldLocation, |GetSoundFromFoleyEvent

### DSL

```lisp
(fn PlayAudioEvent (Value VolumeMultiplier PitchMultiplier)
  (bind _output_get (Variables|Default|SetEffects (Actor|GetComponentByClass (Components|GetOwner) "/AscentCombatFramework/Blueprints/Game/ACFEffectsManagerComponentBP.ACFEffectsManagerComponentBP_C")))
  (Effects|TriggerFootstep _output_get)
  (Audio|PlaySoundAtLocation (Class|DABPFoleyAudioBank|GetSoundfromFoleyEvent (Variables|Audio|GetFoleyAudioBank) Value) (Transformation|GetWorldLocation (Variables|Default|GetMesh)) "0, 0, 0" VolumeMultiplier PitchMultiplier))

```

## GetTraversalCheckInputs

- Graph: `Graphs/GetTraversalCheckInputs.json` | 节点数: 17 | 连接数: 22
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue_TraceForwardDirection_5_84E06003419F502C44036B9424B39047` : Vector
  - `ReturnValue_TraceForwardDistance_2_07F489F3465D510BFC123689985564DC` : Float (double-precision)
  - `ReturnValue_TraceOriginOffset_7_2757E2FF43A7611D7F46EE9AAA15F8C0` : Vector
  - `ReturnValue_TraceEndOffset_15_35E488F2478DA8D4D7E69FB93494661B` : Vector
  - `ReturnValue_TraceRadius_10_FF044CA546FFD12BAA4D4E93460A273A` : Float (double-precision)
  - `ReturnValue_TraceHalfHeight_12_019A16DE47BB8535C3C0CF8AA6E355EB` : Float (double-precision)
- 局部变量: Direction
- 本图调用的其他函数/事件: 
  - Math|Float|MapRangeClamped, Math|Vector|UnrotateVector, Transformation|GetActorForwardVector, Transformation|GetActorRotation

### DSL

```lisp
(fn GetTraversalCheckInputs ()
  (bind _charowner (Variables|Components|GetCharOwner))
  (switch Utilities|FlowControl|Switch|SwitchonEMovementMode (Class|ACFMMTemplateABP|GetMovementMode (Variables|Components|GetCharacterMovement))
    (:MOVE_None
      (return (Transformation|GetActorForwardVector (Variables|Components|GetCharOwner)) (Math|Float|MapRangeClamped (Math|Vector|UnrotateVector (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)) (Transformation|GetActorRotation _charowner)) 0.0 500.000000 75.000000 350.000000) "0.000000,0.000000,0.000000" "0.000000,0.000000,0.000000" 0.000000 0.000000))
    (:MOVE_Walking)
    (:MOVE_NavWalking)
    (:MOVE_Falling
      (return (Transformation|GetActorForwardVector _charowner) 0.000000 "0.000000,0.000000,0.000000" "0.000000,0.000000,0.000000" 0.000000 0.000000))
    (:MOVE_Swimming)
    (:MOVE_Flying)
    (:MOVE_Custom)))

```

## OnTraversalStart

- Graph: `Graphs/OnTraversalStart.json` | 节点数: 4 | 连接数: 4
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - (无)

### DSL

```lisp
(fn OnTraversalStart ()
  (bind _charactermovement (Variables|Components|GetCharacterMovement))
  (|SetbIgnoreClientMovementErrorChecksAndCorrection true _charactermovement)
  (|SetbServerAcceptClientAuthoritativePosition true _charactermovement))

```

## OnTraversalEnd

- Graph: `Graphs/OnTraversalEnd.json` | 节点数: 4 | 连接数: 4
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - (无)

### DSL

```lisp
(fn OnTraversalEnd ()
  (bind _charactermovement (Variables|Components|GetCharacterMovement))
  (|SetbIgnoreClientMovementErrorChecksAndCorrection false _charactermovement)
  (|SetbServerAcceptClientAuthoritativePosition false _charactermovement))

```

## Traversal_ServerImplementation

- Graph: `Graphs/Traversal_ServerImplementation.json` | 节点数: 3 | 连接数: 3
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `TraversalRep` : S Traversal Check Result Structure
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - |PerformTraversalAction

### DSL

```lisp
(fn Traversal_ServerImplementation (TraversalRep)
  (|SetwithNotifyTraversalResult TraversalRep)
  (CallFunction|PerformTraversalAction))

```

## UpdateWarpTargets

- Graph: `Graphs/UpdateWarpTargets.json` | 节点数: 67 | 连接数: 75
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: AnimatedDistanceFromFrontLedgeToBackLedge, AnimatedDistanceFromFrontLedgeToBackFloor
- 本图调用的其他函数/事件: 
  - Animation|GetCurveValueFromAnimation, Math|Float|Absolute(Float), Math|Rotator|MakeRotFromX, Math|Vector|BreakVector, Math|Vector|MakeVector, Math|Vector|NegateVector, MotionWarping|AddOrUpdateWarpTargetFromLocationAndRotation, MotionWarping|GetMotionWarpingWindowsForWarpTargetFromAnimation, MotionWarping|RemoveWarpTarget

### DSL

```lisp
(fn UpdateWarpTargets ()
  (MotionWarping|AddOrUpdateWarpTargetFromLocationAndRotation (Variables|Default|GetMotionWarping) "FrontLedge" (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "0.000000,0.000000,0.500000") (Math|Rotator|MakeRotFromX (Math|Vector|NegateVector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)))))
  (if (or (Utilities|Enum|Equal(Enum) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "NewEnumerator2") (Utilities|Enum|Equal(Enum) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "NewEnumerator1"))
    (bind _outwindows (MotionWarping|GetMotionWarpingWindowsForWarpTargetFromAnimation (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "BackLedge"))
    (if (Utilities|Array|IsNotEmpty _outwindows)
      (Variables|Default|SetAnimatedDistancefromFrontLedgetoBackLedge (Animation|GetCurveValueFromAnimation (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "Distance_From_Ledge" (Utilities|Struct|BreakMotionWarpingWindowData (Utilities|Array|Get(aref) _outwindows))))
      (MotionWarping|AddOrUpdateWarpTargetFromLocationAndRotation (Variables|Default|GetMotionWarping) "BackLedge" (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)))
      (else
        (MotionWarping|RemoveWarpTarget (Variables|Default|GetMotionWarping) "BackLedge")))
    (else
      (MotionWarping|RemoveWarpTarget (Variables|Default|GetMotionWarping) "BackLedge")))
  (if (Utilities|Enum|Equal(Enum) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "NewEnumerator2")
    (bind _outwindows (MotionWarping|GetMotionWarpingWindowsForWarpTargetFromAnimation (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "BackFloor"))
    (if (Utilities|Array|IsNotEmpty _outwindows)
      (Variables|Default|SetAnimatedDistancefromFrontLedgetoBackFloor (Animation|GetCurveValueFromAnimation (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) "Distance_From_Ledge" (Utilities|Struct|BreakMotionWarpingWindowData (Utilities|Array|Get(aref) _outwindows))))
      (MotionWarping|AddOrUpdateWarpTargetFromLocationAndRotation (Variables|Default|GetMotionWarping) "BackFloor" (Math|Vector|MakeVector (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Math|Float|Absolute(Float) (- (Variables|Default|GetAnimatedDistancefromFrontLedgetoBackLedge) (Variables|Default|GetAnimatedDistancefromFrontLedgetoBackFloor))))) (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)) (Math|Float|Absolute(Float) (- (Variables|Default|GetAnimatedDistancefromFrontLedgetoBackLedge) (Variables|Default|GetAnimatedDistancefromFrontLedgetoBackFloor))))) (.z (Utilities|Struct|BreakSTraversalCheckResult (Variables|Traversal|GetTraversalResult)))))
      (else
        (MotionWarping|RemoveWarpTarget (Variables|Default|GetMotionWarping) "BackFloor")))
    (else
      (MotionWarping|RemoveWarpTarget (Variables|Default|GetMotionWarping) "BackFloor"))))

```

## TryTraversalAction

- Graph: `Graphs/TryTraversalAction.json` | 节点数: 264 | 连接数: 326
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `Inputs` : S Traversal Check Inputs Structure
  - `DebugType` : EDrawDebugTrace Enum (default=None)
- 返回值 (Result `K2Node_FunctionResult_2`):
  - `TraversalCheckFailed` : Boolean
  - `MontageSelectionFailed` : Boolean
- 局部变量: TraversalCheckResult, ActorLocation, CapsuleRadius, CapsuleHalfHeight, HasRoomCheck_FrontLedgeLocation, HasRoomCheck_BackLedgeLocation, TopSweepResult, DrawDebugLevel, DrawDebugDuration, ValidMontages
- 本图调用的其他函数/事件: 
  - Animation|PoseSearch|MotionMatch, Collision|BreakHitResult, Collision|CapsuleTraceByChannel, Components|Capsule|GetScaledCapsuleHalfHeight, Components|Capsule|GetScaledCapsuleRadius, Components|SkeletalMesh|GetAnimInstance, Default|GetLedgeTransforms, Development|PrintString, GenericTryTravesal, Int_CalculateObstacleHegiht, Math|Boolean|NORBoolean, Math|Boolean|NOTBoolean, Math|Float|Absolute(Float), Math|Float|InRange(Float), Math|Rotator|MakeRotFromZ, Math|Transform|MakeTransform, Math|Vector|VectorLengthXY, Rendering|Debug|DrawDebugSphere, Transformation|GetActorLocation, Utilities|String|ToString(Boolean), Utilities|String|ToString(Float), |PerformTraversalAction, |SelectActionType, |SetInteractionTransform, |Traversal_Server

### DSL

```lisp
(fn TryTraversalAction (Inputs DebugType)
  (bind _mesh (Variables|Default|GetMesh))
  (bind _returnvalue (Components|SkeletalMesh|GetAnimInstance _mesh))
  (bind _validmontages (Variables|Default|GetValidMontages))
  (bind _result (Animation|PoseSearch|MotionMatch _returnvalue _validmontages "PoseHistory"))
  (bind _traversalcheckresult (Variables|Default|GetTraversalCheckResult))
  (bind _traversalcheckresult_1 (Variables|Default|GetTraversalCheckResult))
  (bind _capsulecomponent (Variables|Default|GetCapsuleComponent))
  (bind _traversalcheckresult_2 (Variables|Default|GetTraversalCheckResult))
  (Variables|Default|SetActorLocation (Transformation|GetActorLocation (Variables|Components|GetCharOwner)))
  (Variables|Default|SetCapsuleRadius (Components|Capsule|GetScaledCapsuleRadius _capsulecomponent))
  (Variables|Default|SetCapsuleHalfHeight (Components|Capsule|GetScaledCapsuleHalfHeight _capsulecomponent))
  (Variables|Default|SetDrawDebugLevel (Variables|Debug|GetDrawDebug))
  (Variables|Default|SetDrawDebugDuration (Variables|Debug|GetDebugDuration))
  (bind _outhit (Collision|CapsuleTraceByChannel (Math|Vector|vector+vector (Variables|Default|GetActorLocation) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs))) (Math|Vector|vector+vector (Math|Vector|vector+vector (Variables|Default|GetActorLocation) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs))) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs)) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs))) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs))) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs)) (Utilities|Struct|BreakSTraversalCheckInputs (Variables|GetInputs)) "TraceTypeQuery1" false 0 (select (>= (Variables|Default|GetDrawDebugLevel) 2) (Variables|GetDebugType) "None") true "(R=0.000000,G=0.000000,B=0.000000,A=1.000000)" "(R=0.000000,G=0.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration)))
  (if (Collision|BreakHitResult _outhit)
    (bind _aslevel_block_traversable (Utilities|Casting|CastToLevelBlock_Traversable (Collision|BreakHitResult _outhit))
      (:then
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) (Collision|BreakHitResult _outhit))
        (Default|GetLedgeTransforms _aslevel_block_traversable (Collision|BreakHitResult _outhit) (Variables|Default|GetActorLocation) (Variables|Default|GetTraversalCheckResult))
        (Variables|Default|SetSkipBack false)
        (if (>= (Variables|Default|GetDrawDebugLevel) 1)
          (if (Utilities|Struct|BreakSTraversalCheckResult _traversalcheckresult)
            (Rendering|Debug|DrawDebugSphere (Utilities|Struct|BreakSTraversalCheckResult _traversalcheckresult) 10.000000 12 "(R=0.000000,G=1.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration) 1.000000)
            (if (Utilities|Struct|BreakSTraversalCheckResult _traversalcheckresult_1)
              (Rendering|Debug|DrawDebugSphere (Utilities|Struct|BreakSTraversalCheckResult _traversalcheckresult_1) 10.000000 12 "(R=0.000000,G=0.639368,B=1.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration) 1.000000)))))
      (:CastFailed
        (if (Variables|Traversal|GetTryVaultEverything)
          (bind (_finaltraversal _success) (Traversal|GenericTryTravesal (Variables|Default|GetTraversalCheckResult)))
          (if _success
            (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal) (Utilities|Struct|BreakSTraversalCheckResult _finaltraversal))
            (Variables|Default|SetSkipBack true)
            (else
              (return true false)))
          (else
            (return true false)))))
    (else
      (return true false)))
  (if (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))
    (|SetHasRoomCheck_FrontLedgeLocation (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (+ (Variables|Default|GetCapsuleRadius) 2.000000)) 0.0 0.0 (+ (Variables|Default|GetCapsuleHalfHeight) 2.000000)))
    (if (not (Variables|Default|GetSkipBack))
      (bind (_outhit_bblockinghit _outhit_binitialoverlap) (Collision|CapsuleTraceByChannel (Variables|Default|GetActorLocation) (|GetHasRoomCheck_FrontLedgeLocation) (Variables|Default|GetCapsuleRadius) (Variables|Default|GetCapsuleHalfHeight) "TraceTypeQuery1" false 0 (select (>= (Variables|Default|GetDrawDebugLevel) 3) (Variables|GetDebugType) "None") true "(R=1.000000,G=0.000000,B=0.000000,A=1.000000)" "(R=0.000000,G=1.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration)))
      (if (not (Math|Boolean|NORBoolean _outhit_bblockinghit _outhit_binitialoverlap))
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) false)
        (return true false)))
    (bind _returnvalue_1 (Traversal|Int_CalculateObstacleHegiht (Variables|Default|GetActorLocation) (Variables|Default|GetCapsuleHalfHeight) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))))
    (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) _returnvalue_1)
    (|SetHasRoomCheck_BackLedgeLocation (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (+ (Variables|Default|GetCapsuleRadius) 2.000000)) 0.0 0.0 (+ (Variables|Default|GetCapsuleHalfHeight) 2.000000)))
    (bind (_outhit_1 _returnvalue_2) (Collision|CapsuleTraceByChannel (|GetHasRoomCheck_FrontLedgeLocation) (|GetHasRoomCheck_BackLedgeLocation) (Variables|Default|GetCapsuleRadius) (Variables|Default|GetCapsuleHalfHeight) "TraceTypeQuery1" false 0 (select (>= (Variables|Default|GetDrawDebugLevel) 3) (Variables|GetDebugType) "None") true "(R=1.000000,G=0.000000,B=0.000000,A=1.000000)" "(R=0.000000,G=1.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration)))
    (Variables|Default|SetTopSweepResult _outhit_1)
    (if (not _returnvalue_2)
      (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) (Math|Vector|VectorLengthXY (Math|Vector|vector-vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)))))
      (bind (_outhit_bblockinghit _outhit_impactpoint) (Collision|CapsuleTraceByChannel (|GetHasRoomCheck_BackLedgeLocation) (Math|Vector|vector-vector (Math|Vector|vector+vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Math|Vector|vector*vector (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (+ (Variables|Default|GetCapsuleRadius) 2.000000))) 0.0 0.0 50.000000) (Variables|Default|GetCapsuleRadius) (Variables|Default|GetCapsuleHalfHeight) "TraceTypeQuery1" false 0 (select (>= (Variables|Default|GetDrawDebugLevel) 3) (Variables|GetDebugType) "None") true "(R=1.000000,G=0.000000,B=0.000000,A=1.000000)" "(R=0.000000,G=1.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration)))
      (if _outhit_bblockinghit
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) true _outhit_impactpoint (Math|Float|Absolute(Float) (Math|Vector|vector-vector _outhit_impactpoint (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)))))
        (else
          (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) false)))
      (else
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) (Math|Vector|VectorLengthXY (Math|Vector|vector-vector (Collision|BreakHitResult (Variables|Default|GetTopSweepResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)))))
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) false)))
    (else
      (return true false)))
  (bind _actiontype (CallFunction|SelectActionType _traversalcheckresult_2))
  (Utilities|Struct|SetmembersinSTraversalCheckResult _traversalcheckresult_2 _actiontype)
  (bind (_s_traversalchooseroutputs _result_1) (Animation|EvaluateChooser:CHT_TraversalAnims (Utilities|Struct|MakeSTraversalChooserInputs (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Class|ACFMMTemplateABP|GetMovementMode (Variables|Components|GetCharacterMovement)) (Variables|Movement|GetGait) (Math|Vector|VectorLengthXY (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)))))
    (:execute
      (Variables|Default|SetValidMontages _result_1)
      (if (>= (Variables|Default|GetDrawDebugLevel) 1)
        (Development|PrintString (Utilities|String|Append "Has Front Ledge: " (Utilities|String|ToString(Boolean) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) "
" "Has Back Ledge: " (Utilities|String|ToString(Boolean) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) "
" "Has Back Floor:" (Utilities|String|ToString(Boolean) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) "
" "Obstacle Height: " (Utilities|String|ToString(Float) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) "
" "Obstacle Depth: " (Utilities|String|ToString(Float) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) "
" "Back Ledge Height: " (Utilities|String|ToString(Float) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)))) true false "(R=0.000000,G=0.660000,B=1.000000,A=1.000000)" 2.000000 "Traversal 1")
        (Development|PrintString (Utilities|String|EnumtoString (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult))) true false "(R=1.000000,G=0.000000,B=0.824021,A=1.000000)" 2.000000 "Traversal 2"))))
  (if (Utilities|Enum|NotEqual(Enum) (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) "NewEnumerator0")
    (bind _asbpi_interaction_transform (Utilities|Casting|CastToBPI_InteractionTransform (Components|SkeletalMesh|GetAnimInstance (Variables|Default|GetMesh))))
    (Class|ACFMMTemplateABP|SetInteractionTransform _asbpi_interaction_transform (Math|Transform|MakeTransform (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)) (Math|Rotator|MakeRotFromZ (Utilities|Struct|BreakSTraversalCheckResult (Variables|Default|GetTraversalCheckResult)))))
    (bind _asanim_montage (Utilities|Casting|CastToAnimMontage (Utilities|Struct|BreakPoseSearchBlueprintResult _result))
      (:then
        (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetTraversalCheckResult) _asanim_montage (Utilities|Struct|BreakPoseSearchBlueprintResult _result) (Utilities|Struct|BreakPoseSearchBlueprintResult _result))
        (|SetwithNotifyTraversalResult (Variables|Default|GetTraversalCheckResult))
        (CallFunction|PerformTraversalAction)
        (|Traversal_Server (Variables|Traversal|GetTraversalResult))
        (return false false))
      (:CastFailed
        (Development|PrintString "Failed To Find Montage!" true false "(R=1.000000,G=0.000000,B=0.000000,A=1.000000)")
        (return false true)))
    (else
      (return true false))))

```

## CanSprint

- Graph: `Graphs/CanSprint.json` | 节点数: 20 | 连接数: 20
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_0`):
  - `ReturnValue` : Boolean
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Math|Conversions|RotationFromXVector, Math|Float|Absolute(Float), Math|Rotator|Delta(Rotator), Pawn|Components|CharacterMovement|GetCurrentAcceleration, Pawn|Input|GetPendingMovementInputVector, Pawn|IsLocallyControlled, Transformation|GetActorRotation

### DSL

```lisp
(fn CanSprint ()
  (return (Utilities|Struct|BreakCharacterInputState (Variables|Input|GetCharacterInputState))))

```

## HasMovementInputVector

- Graph: `Graphs/HasMovementInputVector.json` | 节点数: 5 | 连接数: 4
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_0`):
  - `ReturnValue` : Boolean
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Pawn|Input|GetPendingMovementInputVector

### DSL

```lisp
(fn HasMovementInputVector ()
  (return (Math|Vector|NotEqual(Vector) (Pawn|Input|GetPendingMovementInputVector (Variables|Components|GetCharOwner)) 0 0)))

```

## UpdatedMovementSimulated

- Graph: `Graphs/UpdatedMovementSimulated.json` | 节点数: 18 | 连接数: 17
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `OldVelocity` : Vector
- 返回值 (Result 缺失):
  - (无)
- 局部变量: IsMovingOnGround
- 本图调用的其他函数/事件: 
  - AI|Components|NavMovement|IsMovingOnGround, Math|Vector|VectorLengthXY, |CustomOnJumpedEvent, |CustomOnLandedEvent

### DSL

```lisp
(fn UpdatedMovementSimulated (OldVelocity)
  (Variables|Default|SetIsMovingonGround (AI|Components|NavMovement|IsMovingOnGround (Variables|Components|GetCharacterMovement)))
  (if (Math|Boolean|NotEqual(Boolean) (Variables|Default|GetIsMovingonGround) (|GetWasMovingOnGroundLastFrame_Simulated))
    (if (Variables|Default|GetIsMovingonGround)
      (Class|ACFMMFullPlayerBP|CustomonLandedEvent (Variables|GetOldVelocity))
      (else
        (CallFunction|CustomonJumpedEvent (Math|Vector|VectorLengthXY (Variables|GetOldVelocity))))))
  (|SetWasMovingOnGroundLastFrame_Simulated (Variables|Default|GetIsMovingonGround)))

```

## UpdateReferences

- Graph: `Graphs/UpdateReferences.json` | 节点数: 19 | 连接数: 21
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Actor|GetComponentByClass, Components|GetOwner

### DSL

```lisp
(fn UpdateReferences ()
  (bind _asacfcharacter (Utilities|Casting|CastToACFCharacter (Components|GetOwner)))
  (Variables|Components|SetCharOwner _asacfcharacter)
  (Variables|Components|SetCharacterMovement (|GetLocomotionComp _asacfcharacter))
  (Variables|Default|SetMotionWarping (Actor|GetComponentByClass _asacfcharacter "/Script/MotionWarping.MotionWarpingComponent"))
  (Variables|Default|SetMesh (Variables|Default|GetMesh _asacfcharacter))
  (Variables|Default|SetCapsuleComponent (Variables|Default|GetCapsuleComponent _asacfcharacter)))

```

## CalculateMaxCrouchSpeed

- Graph: `Graphs/CalculateMaxCrouchSpeed.json` | 节点数: 21 | 连接数: 24
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - Animation|Utilities|CalculateDirection, Math|Curves|GetFloatValue, Math|Float|Absolute(Float), Math|Float|MapRangeClamped, Math|Float|SelectFloat, Transformation|GetActorRotation

### DSL

```lisp
(fn CalculateMaxCrouchSpeed ()
  (Variables|Default|SetStrafeSpeedMap (select (|GetbOrientRotationToMovement (Variables|Components|GetCharacterMovement)) 0.0 (Math|Curves|GetFloatValue (Variables|Movement|GetStrafeSpeedMapCurve) (Math|Float|Absolute(Float) (Animation|Utilities|CalculateDirection (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)) (Transformation|GetActorRotation (Variables|Components|GetCharOwner)))))))
  (return (Math|Float|SelectFloat (Math|Float|MapRangeClamped (Variables|Default|GetStrafeSpeedMap) 0.0 1.000000 (ToolMenus|Get) (ToolMenus|Get)) (Math|Float|MapRangeClamped (Variables|Default|GetStrafeSpeedMap) 1.000000 2.000000 (ToolMenus|Get) (ToolMenus|Get)) (< (Variables|Default|GetStrafeSpeedMap) 1.000000))))

```

## CalculateMaxSpeed

- Graph: `Graphs/CalculateMaxSpeed.json` | 节点数: 25 | 连接数: 28
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - Animation|Utilities|CalculateDirection, Math|Curves|GetFloatValue, Math|Float|Absolute(Float), Math|Float|MapRangeClamped, Math|Float|SelectFloat, Transformation|GetActorRotation

### DSL

```lisp
(fn CalculateMaxSpeed ()
  (Variables|Default|SetStrafeSpeedMap (select (|GetbUseControllerDesiredRotation (Variables|Components|GetCharacterMovement)) (Math|Curves|GetFloatValue (Variables|Movement|GetStrafeSpeedMapCurve) (Math|Float|Absolute(Float) (Animation|Utilities|CalculateDirection (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)) (Transformation|GetActorRotation (Variables|Components|GetCharOwner))))) 0.0))
  (return (Math|Float|SelectFloat (Math|Float|MapRangeClamped (Variables|Default|GetStrafeSpeedMap) 0.0 1.000000 (select (Variables|Movement|GetGait) (Variables|Movement|GetRunSpeeds) (Variables|Movement|GetWalkSpeeds)) (select (Variables|Movement|GetGait) (Variables|Movement|GetRunSpeeds) (Variables|Movement|GetWalkSpeeds))) (Math|Float|MapRangeClamped (Variables|Default|GetStrafeSpeedMap) 1.000000 2.000000 (select (Variables|Movement|GetGait) (Variables|Movement|GetRunSpeeds) (Variables|Movement|GetWalkSpeeds)) (select (Variables|Movement|GetGait) (Variables|Movement|GetRunSpeeds) (Variables|Movement|GetWalkSpeeds))) (< (Variables|Default|GetStrafeSpeedMap) 1.000000))))

```

## CalculateGroundFriction

- Graph: `Graphs/CalculateGroundFriction.json` | 节点数: 8 | 连接数: 7
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - Math|Float|MapRangeClamped, Math|Vector|VectorLengthXY

### DSL

```lisp
(fn CalculateGroundFriction ()
  (return (select (Variables|Movement|GetGait) 5.000000 5.000000)))

```

## CalculateBrakingFriction

- Graph: `Graphs/CalculateBrakingFriction.json` | 节点数: 6 | 连接数: 5
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - Math|Float|SelectFloat, Pawn|Components|CharacterMovement|GetCurrentAcceleration

### DSL

```lisp
(fn CalculateBrakingFriction ()
  (return (Math|Float|SelectFloat 3.000000 0.0 (Math|Vector|Equal(Vector) (Pawn|Components|CharacterMovement|GetCurrentAcceleration (Variables|Components|GetCharacterMovement)) 0 0))))

```

## CalculateBrakingDeceleration

- Graph: `Graphs/CalculateBrakingDeceleration.json` | 节点数: 4 | 连接数: 3
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - HasMovementInputVector

### DSL

```lisp
(fn CalculateBrakingDeceleration ()
  (return (select (Movement|HasMovementInputVector) 500.000000 2000.000000)))

```

## CalculateMaxAcceleration

- Graph: `Graphs/CalculateMaxAcceleration.json` | 节点数: 8 | 连接数: 7
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: StrafeSpeedMap
- 本图调用的其他函数/事件: 
  - Math|Float|MapRangeClamped, Math|Vector|VectorLengthXY

### DSL

```lisp
(fn CalculateMaxAcceleration ()
  (return (select (Variables|Movement|GetGait) 800.000000 800.000000)))

```

## GetDesiredGait

- Graph: `Graphs/GetDesiredGait.json` | 节点数: 44 | 连接数: 46
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result `K2Node_FunctionResult_5`):
  - `ReturnValue` : E_Gait Enum
- 局部变量: FullMovementInput
- 本图调用的其他函数/事件: 
  - ACF|GetTargetLocomotionState, CanSprint, Math|Vector2D|Vector2DLength, Networking|IsStandalone, Pawn|Components|PawnMovement|GetLastInputVector

### DSL

```lisp
(fn GetDesiredGait ()
  (if (Networking|IsStandalone)
    (Utilities|IsValid (Variables|Components|GetCharOwner)
      (:"Is Valid"
        (Variables|Default|SetFullMovementInput (select (Variables|Input|GetMovementStickMode) (or (>= (Math|Vector2D|Vector2DLength (Pawn|Components|PawnMovement|GetLastInputVector (Variables|Components|GetCharacterMovement (Variables|Components|GetCharOwner))) (Pawn|Components|PawnMovement|GetLastInputVector (Variables|Components|GetCharacterMovement (Variables|Components|GetCharOwner)))) (Variables|Input|GetAnalogWalk/RunThreshold)) (>= (Math|Vector2D|Vector2DLength (Pawn|Components|PawnMovement|GetLastInputVector (Variables|Components|GetCharacterMovement (Variables|Components|GetCharOwner))) (Pawn|Components|PawnMovement|GetLastInputVector (Variables|Components|GetCharacterMovement (Variables|Components|GetCharOwner)))) (Variables|Input|GetAnalogWalk/RunThreshold))) true))
        (if (Movement|CanSprint)
          (if (Variables|Default|GetFullMovementInput)
            (return "NewEnumerator2")
            (else
              (return "NewEnumerator1")))
          (elif (Utilities|Struct|BreakCharacterInputState (Variables|Input|GetCharacterInputState))
            (return "NewEnumerator0")
            (else
              (if (Variables|Default|GetFullMovementInput)
                (return "NewEnumerator1")
                (else
                  (return "NewEnumerator0"))))))))
    (else
      (switch Utilities|FlowControl|Switch|SwitchonELocomotionState (ACF|GetTargetLocomotionState (Variables|Components|GetCharacterMovement))
        (:EIdle
          (return "NewEnumerator0"))
        (:EWalk)
        (:EJog
          (return "NewEnumerator1"))
        (:ESprint
          (return "NewEnumerator2"))))))

```

## UpdateRotation_PreCMC

- Graph: `Graphs/UpdateRotation_PreCMC.json` | 节点数: 23 | 连接数: 23
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - AI|Components|NavMovement|IsFalling

### DSL

```lisp
(fn UpdateRotation_PreCMC ()
  (if (AI|Components|NavMovement|IsFalling (Variables|Components|GetCharacterMovement))
    (Class|CharacterMovementComponent|SetRotationRate "0.000000,200.000000,0.000000" (Variables|Components|GetCharacterMovement))
    (else
      (Class|CharacterMovementComponent|SetRotationRate "0.000000,-1.000000,0.000000" (Variables|Components|GetCharacterMovement)))))

```

## UpdateMovement_PreCMC

- Graph: `Graphs/UpdateMovement_PreCMC.json` | 节点数: 21 | 连接数: 20
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - CalculateBrakingDeceleration, CalculateGroundFriction, CalculateMaxAcceleration, CalculateMaxCrouchSpeed, CalculateMaxSpeed, GetDesiredGait

### DSL

```lisp
(fn UpdateMovement_PreCMC ()
  (Variables|Movement|SetGait (Movement|GetDesiredGait))
  (Class|CharacterMovementComponent|SetMaxAcceleration (Movement|CalculateMaxAcceleration) (Variables|Components|GetCharacterMovement))
  (Class|CharacterMovementComponent|SetBrakingDecelerationWalking (Movement|CalculateBrakingDeceleration) (Variables|Components|GetCharacterMovement))
  (Class|CharacterMovementComponent|SetGroundFriction (Movement|CalculateGroundFriction) (Variables|Components|GetCharacterMovement))
  (Class|CharacterMovementComponent|SetMaxWalkSpeed (Movement|CalculateMaxSpeed) (Variables|Components|GetCharacterMovement))
  (Class|CharacterMovementComponent|SetMaxWalkSpeedCrouched (Movement|CalculateMaxCrouchSpeed) (Variables|Components|GetCharacterMovement)))

```

## GetMovementInputScaleValue

- Graph: `Graphs/GetMovementInputScaleValue.json` | 节点数: 7 | 连接数: 10
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `Input` : Vector 2D Structure
- 返回值 (Result `K2Node_FunctionResult_0`):
  - `ReturnValue` : Vector 2D Structure
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Math|Vector2D|Normalize2D

### DSL

```lisp
(fn GetMovementInputScaleValue (Input)
  (return (select (Variables|Input|GetMovementStickMode) (Math|Vector2D|Normalize2D Input) (Math|Vector2D|Normalize2D Input))))

```

## SyncACFData

- Graph: `Graphs/SyncACFData.json` | 节点数: 8 | 连接数: 8
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - (无)
- 返回值 (Result 缺失):
  - (无)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - ACF|GetIsAiming, ACF|GetTargetLocomotionState, ACF|IsCharacterStrafing, ACF|IsSprinting

### DSL

```lisp
(fn SyncACFData ()
  (|Set (ACF|IsSprinting (Variables|Components|GetCharacterMovement)) (Utilities|Enum|Equal(Enum) (ACF|GetTargetLocomotionState (Variables|Components|GetCharacterMovement)) "EWalk") true true))

```

## Int_CalculateObstacleHegiht

- Graph: `Graphs/Int_CalculateObstacleHegiht.json` | 节点数: 5 | 连接数: 7
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `OwnerLocation` : Vector
  - `CapsuleHalfHeight` : Float (double-precision)
  - `FrontEdgeLocation` : Vector
- 返回值 (Result `K2Node_FunctionResult_0`):
  - `ReturnValue` : Float (double-precision)
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Math|Float|Absolute(Float)

### DSL

```lisp
(fn Int_CalculateObstacleHegiht (OwnerLocation CapsuleHalfHeight FrontEdgeLocation)
  (return (Math|Float|Absolute(Float) (Math|Vector|vector-vector (Math|Vector|vector-vector OwnerLocation 0.0 0.0 CapsuleHalfHeight) FrontEdgeLocation))))

```

## Int_SelectActionTypeAndMontages

- Graph: `Graphs/Int_SelectActionTypeAndMontages.json` | 节点数: 11 | 连接数: 20
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `S_TraversalCheckResult` : S Traversal Check Result Structure (by ref)
- 返回值 (Result `K2Node_FunctionResult_0`):
  - `ActionType` : E_TraversalActionType Enum
  - `Result` : Array of Anim Montage Object References
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Math|Vector|VectorLengthXY

### DSL

```lisp
(fn Int_SelectActionTypeAndMontages (S_TraversalCheckResult)
  (bind (_s_traversalchooseroutputs _result) (Animation|EvaluateChooser:CHT_TraversalAnims (Utilities|Struct|MakeSTraversalChooserInputs (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Utilities|Struct|BreakSTraversalCheckResult S_TraversalCheckResult) (Class|ACFMMTemplateABP|GetMovementMode (Variables|Components|GetCharacterMovement)) (Variables|Movement|GetGait) (Math|Vector|VectorLengthXY (Transformation|GetVelocity (Variables|Components|GetCharacterMovement)))))
    (:execute
      (return (Utilities|Struct|BreakSTraversalChooserOutputs _s_traversalchooseroutputs) _result))))

```

## GenericTryTravesal

- Graph: `Graphs/GenericTryTravesal.json` | 节点数: 64 | 连接数: 77
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `StructRef` : S Traversal Check Result Structure (by ref)
- 返回值 (Result `K2Node_FunctionResult_2`):
  - `FinalTraversal` : S Traversal Check Result Structure
  - `Success` : Boolean
- 局部变量: ActorLocation, ActorForwardVector, TraceForwardDistance, DrawDebugLevel, DrawDebugDuration, Vautltable, OutTraversal, vaultdir, FrontEdge
- 本图调用的其他函数/事件: 
  - Actor|GetComponentByClass, Collision|BreakHitResult, Collision|CapsuleTraceByChannel, Math|Rotator|FindLookAtRotation, Math|Vector|GetForwardVector, Math|Vector|Normalize, Math|Vector|ProjectVectorOnToPlane, Transformation|GetActorForwardVector, Transformation|GetActorLocation, |FindVaultableBackEdge, |FindVaultableFrontEdge

### DSL

```lisp
(fn GenericTryTravesal (StructRef)
  (bind _impactpoint (Collision|BreakHitResult (Class|ACFVaultFunctionLibraryBP|FindVaultableFrontEdge (Variables|Components|GetCharOwner) (|GetACF_VaultComponent_BP) (Variables|Default|GetVautltable) (Variables|Default|GetShowDebug))))
  (bind _charowner (Variables|Components|GetCharOwner))
  (|SetACF_VaultComponent_BP (Actor|GetComponentByClass _charowner "/AscentCombatFramework/Blueprints/Components/ACFVaultComponentBP.ACFVaultComponentBP_C"))
  (Variables|Default|SetActorLocation (Transformation|GetActorLocation _charowner))
  (Variables|Default|SetActorForwardVector (Transformation|GetActorForwardVector _charowner))
  (Variables|Default|SetShowDebug (> (Variables|Debug|GetDrawDebug) 0))
  (bind (_outhit_bblockinghit _outhit_impactpoint _outhit_hitactor) (Collision|CapsuleTraceByChannel (Variables|Default|GetActorLocation) (Math|Vector|vector+vector (Variables|Default|GetActorLocation) (Math|Vector|vector*vector (Variables|Default|GetActorForwardVector) (Variables|Default|GetTraceForwardDistance))) 30.000000 60.000000 "TraceTypeQuery1" false 0 (select (Variables|Default|GetShowDebug) "ForOneFrame" "None") true "(R=0.000000,G=0.000000,B=0.000000,A=1.000000)" "(R=0.000000,G=0.000000,B=0.000000,A=1.000000)" (Variables|Default|GetDrawDebugDuration)))
  (if _outhit_bblockinghit
    (Variables|Default|SetVautltable _outhit_hitactor)
    (bind (_bvalid _topedgehit) (Class|ACFVaultFunctionLibraryBP|FindVaultableFrontEdge (Variables|Components|GetCharOwner) (|GetACF_VaultComponent_BP) (Variables|Default|GetVautltable) (Variables|Default|GetShowDebug)))
    (if _bvalid
      (Variables|Default|SetFrontEdge _topedgehit)
      (Variables|Default|SetVaultdir (Math|Vector|ProjectVectorOnToPlane (Math|Vector|GetForwardVector (Math|Rotator|FindLookAtRotation (Variables|Default|GetActorLocation) _impactpoint)) "0.000000,0.000000,1.000000"))
      (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetOutTraversal) (Collision|BreakHitResult _topedgehit) (Math|Vector|vector-vector (Collision|BreakHitResult _topedgehit) "0.000000,0.000000,40.000000") (Math|Vector|Normalize (Math|Vector|ProjectVectorOnToPlane (Math|Vector|GetForwardVector (Math|Rotator|FindLookAtRotation _impactpoint (Variables|Default|GetActorLocation))) "0.000000,0.000000,1.000000")) (Collision|BreakHitResult _topedgehit))
      (else
        (return 0 false)))
    (bind (_bfoundbackedge _backedgetracehit) (Class|ACFVaultFunctionLibraryBP|FindVaultableBackEdge (Variables|Components|GetCharOwner) (Variables|Default|GetFrontEdge) (Variables|Default|GetVaultdir) 500.000000 (Variables|Default|GetShowDebug)))
    (Utilities|Struct|SetmembersinSTraversalCheckResult (Variables|Default|GetOutTraversal) _bfoundbackedge (Collision|BreakHitResult _backedgetracehit) (Math|Vector|Normalize (Math|Vector|ProjectVectorOnToPlane (Math|Vector|GetForwardVector (Math|Rotator|FindLookAtRotation (Variables|Default|GetActorLocation) (Collision|BreakHitResult _backedgetracehit))) "0.000000,0.000000,1.000000")))
    (return (Variables|Default|GetOutTraversal) true)
    (else
      (return 0 false))))

```

## SelectActionType

- Graph: `Graphs/SelectActionType.json` | 节点数: 28 | 连接数: 42
- 参数 (Entry `K2Node_FunctionEntry_0`):
  - `Traversal` : S Traversal Check Result Structure
- 返回值 (Result `K2Node_FunctionResult_1`):
  - `ActionType` : E_TraversalActionType Enum
- 局部变量: (无)
- 本图调用的其他函数/事件: 
  - Math|Boolean|NOTBoolean, Math|Float|InRange(Float)

### DSL

```lisp
(fn SelectActionType (Traversal)
  (if (and (Utilities|Struct|BreakSTraversalCheckResult Traversal) (Utilities|Struct|BreakSTraversalCheckResult Traversal))
    (return "NewEnumerator1")
    (elif (and (Utilities|Struct|BreakSTraversalCheckResult Traversal) (Utilities|Struct|BreakSTraversalCheckResult Traversal))
      (return "NewEnumerator2")
      (elif (and (Utilities|Struct|BreakSTraversalCheckResult Traversal) (Math|Float|InRange(Float) (Utilities|Struct|BreakSTraversalCheckResult Traversal) (Variables|Default|GetTraversalHeightTreshaold) 275.000000))
        (return "NewEnumerator3")
        (else
          (return "NewEnumerator0"))))))

```
