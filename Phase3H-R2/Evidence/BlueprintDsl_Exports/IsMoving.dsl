(fn `IsMoving` :threadsafe true
  (returns (ReturnValue :type Boolean))
  ;[1 1 1] Look at the current and future velocities (determined by trajectory generation) to determine if the character is trying to move (future velocity is greater than 0), or trying to stop (future velocity is 0).
  (return (and (!= (`self.Velocity`) _ :`ErrorTolerance` 0.1) true (!= (`self.Acceleration`) _))))
