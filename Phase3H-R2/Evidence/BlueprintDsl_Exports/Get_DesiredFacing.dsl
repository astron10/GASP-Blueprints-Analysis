(fn `Get_DesiredFacing` :threadsafe true
  (returns (ReturnValue :type "Quat Structure"))
  ;[1 1 1] This function gives the steering node a target rotation. This target is calculated using the future facing direction from the predicted trajectory. This allows the steering node to rotate toward a future direction, rather than always steering toward the current actor rotation, which could cause it to lag too far behind.
  (return (select `bool` (`self.UseExperimentalStateMachine`) :`false` (`.Facing` (break `TransformTrajectorySample` (`PoseSearchTrajectoryLibrary.GetTransformTrajectorySampleAtTime` (`self.Trajectory`) 0.5))) :`true` (`KismetMathLibrary.Conv_RotatorToQuaternion` (`KismetMathLibrary.ComposeRotators` (`self.TargetRotation`) (struct :`Yaw` -90.0))))))
