(fn `Update_Trajectory` :threadsafe true
  (locals (NewLocalVar))
  ;[1 1 1] This function updates the trajectory history and generates a future prediction using the motion model from the default character movement component. Custom character movement components may need a custom Generate Trajectory function.
  ;
  ; Known Issues: Montage root motion and warping will not affect trajectory generation.
  ;
  (bind _outtrajectory (`PoseSearchTrajectoryLibrary.PoseSearchGenerateTransformTrajectory` (`PropertyAccess|GetOwningComponent.GetAnimInstance`) (select `bool` (> (`self.Speed2D`) 0.0) :`false` (`self.TrajectoryGenerationData_Idle`) :`true` (`self.TrajectoryGenerationData_Moving`)) (`PropertyAccess|GetDeltaSeconds`) (`self.Trajectory`) (`self.PreviousDesiredControllerYaw`) -1.0 30 0.1 15))
  ;[1 0.8333 0] EXPERIMENTAL!: This function takes the generated trajectory and applies gravity over time, and also uses traces to predict collision, mainly used while in the air.
  ;
  ; Known Issues: collision checks are simple and often produce bad trajectories when near walls and ceilings, in the future we want collision checks to be more robust and handle more cases.
  (bind (_outtrajectory_2 _collisionresult) (`PoseSearchTrajectoryLibrary.HandleTransformTrajectoryWorldCollisions` :`AnimInstance` self :`InTrajectory` _outtrajectory :`bApplyGravity` true :`FloorCollisionsOffset` 0.01 :`MaxObstacleHeight` 150.0))
  (set `self.TrajectoryCollision` _collisionresult)
  (set `self.Trajectory` _outtrajectory_2)
  ;[1 1 1] Get predicted velocities at different points in time.
  (set `self.Trj_PastVelocity` (`PoseSearchTrajectoryLibrary.GetTransformTrajectoryVelocity` (`self.Trajectory`) -0.3 -0.2))
  (set `self.Trj_CurrentVelocity` (`PoseSearchTrajectoryLibrary.GetTransformTrajectoryVelocity` (`self.Trajectory`) 0.0 0.2))
  (set `self.Trj_FutureVelocity` (`PoseSearchTrajectoryLibrary.GetTransformTrajectoryVelocity` (`self.Trajectory`) 0.4 0.5)))
