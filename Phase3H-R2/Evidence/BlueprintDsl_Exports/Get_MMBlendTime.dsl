(fn `Get_MMBlendTime` :threadsafe true
  (returns (ReturnValue :type "Float (double-precision)"))
  (bind (_velocity_x _velocity_y _velocity_z) (`KismetMathLibrary.BreakVector` (`self.Velocity`)))
  ;[1 1 1] This function is used to change the blend time of the Motion Matching node, based on the current and previous states. In the future, we plan to allow blend times to be more directly set from the chosen databases.
  (switch `/Game/Blueprints/Data/E_MovementMode` (`self.MovementMode`)
    (:`NewEnumerator4`
      ;;[1 1 1] If the movement mode is on the ground but the mode last frame was in the air, the character must've just landed, therefore set a shorter blend time for the land animations.
      (switch `/Game/Blueprints/Data/E_MovementMode` (`self.MovementMode_LastFrame`)
        (:`NewEnumerator4`
          (return 0.5))
        (:`NewEnumerator5`
          (return 0.2))))
    (:`NewEnumerator5`
      ;;[1 1 1] If the movement mode is in the air and the character is moving quickly upward, the character must've just jumped, therefore set a very short blend time for the jump animations.
      (if (> _velocity_z 100.0)
        (return 0.15)
        (else
          (return 0.5))))))
