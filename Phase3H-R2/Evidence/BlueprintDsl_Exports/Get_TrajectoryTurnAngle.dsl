(fn `Get_TrajectoryTurnAngle` :threadsafe true
  (returns (ReturnValue :type "Float (double-precision)"))
  (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` (`KismetMathLibrary.Conv_VectorToRotator` (`self.Acceleration`)) (`KismetMathLibrary.Conv_VectorToRotator` (`self.Velocity`)))))
  (return _returnvalue_yaw))
