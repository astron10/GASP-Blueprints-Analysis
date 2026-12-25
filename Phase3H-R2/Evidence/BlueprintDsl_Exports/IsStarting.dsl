(fn `IsStarting` :threadsafe true
  (returns (ReturnValue :type Boolean))
  ;[1 1 1] This function is used to determine if the character is starting to move by checking if the future velocity is greater than the current velocity. If the current Database asset is a pivot database, this function will always return false. This prevents the Motion Matching system from interrupting a pivot, since the second half of a pivot is very similar to a start.
  (return (and (`self.IsMoving`) (>= (`KismetMathLibrary.VSizeXY` (`self.Trj_FutureVelocity`)) (+ (`KismetMathLibrary.VSizeXY` (`self.Velocity`)) 100.0)) (not (`KismetArrayLibrary.Array_Contains` (`self.CurrentDatabaseTags`) "Pivots")))))
