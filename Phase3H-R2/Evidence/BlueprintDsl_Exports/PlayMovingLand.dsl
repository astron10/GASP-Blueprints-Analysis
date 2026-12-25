(fn `PlayMovingLand` :threadsafe true
  (returns (ReturnValue :type Boolean))
  ;[1 1 1]
  (return (and (`|EnumEquality` (`self.MovementMode`) "NewEnumerator4") (`|EnumEquality` (`self.MovementMode_LastFrame`) "NewEnumerator5") (<= (`KismetMathLibrary.Abs` (`self.Get_TrajectoryTurnAngle`)) 120.0))))
