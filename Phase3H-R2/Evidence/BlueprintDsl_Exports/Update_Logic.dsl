(fn `Update_Logic` :threadsafe true
  (`self.Update_Trajectory`)
  (`self.Update_EssentialValues`)
  (`self.Update_States`)
  (if (`self.UseExperimentalStateMachine`)
    (`self.Update_MovementDirection`)
    (`self.Update_TargetRotation`)))
