(fn `Update_MovementDirection` :threadsafe true
  (locals (Direction :type "Float (single-precision)") (TargetMovementDirection :type "/Game/Blueprints/Data/E_MovementDirection Enum" :default "NewEnumerator0"))
  (bind (_movementdirectionthresholds_fl_3_747c69604f939e7eff347d97bbd8a811 _movementdirectionthresholds_fr_5_790f2c4742cb53a5585dbfaf660f9cf0 _movementdirectionthresholds_bl_7_630adc5a4b6c3af9da182e816edb311b _movementdirectionthresholds_br_9_67df35f84900050330f770a709e84cf7) (break `/Game/Blueprints/Data/S_MovementDirectionThresholds` (`self.MovementDirectionThresholds`)))
  ;[1 1 1] This function sets the "Movement Direction", which determines which set of directional animations to play. Because we do not use blendspaces, we need to be specific about which animations to play depending on the movement direciton. In this setup, we have 4 main directions: Forward (F), Backward (B), Left, and Right, with left and right each having 2 options depending on which foot should be forward: Left with the left foot forward (LL), Left with the right foot forward (LR), and likewise for the right. Certain games may want to control which foot is forward based on things like camera shoulder, or weapon.
  ;;[1 1 1] Cache the last frame's movement direction, and only update the movement direction if we are in the moving state.
  (set `self.MovementDirectionLastFrame` (`self.MovementDirection`))
  (if (`|EnumEquality` (`self.MovementState`) "NewEnumerator0")
    (`|ExecutionSequence`
      (:`then_0`
        ;;[1 1 1] Use the future velocity direction and the current capsule rotation to determine the "Direction" of movement, expressed as an angle from -180 to +180 degrees, with 0 being forward, -90 being left, +90 being right, and +/-180 being backwards.
        (set `local.Direction` (`self.CalculateDirection` (`KismetMathLibrary.Normal` (`self.Trj_FutureVelocity`)) (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`))))
      (:`then_1`
        ;;[1 1 1] Set the movement direction thresholds. These are the thresholds that you can see if you enable the state machine debugging command using the widget.
        (set `self.MovementDirectionThresholds` (`self.Get_MovementDirectionThresholds`)))
      (:`then_2`
        ;;[1 1 1] If the character is in the "OrientToMovement" rotation mode, or is sprinting, than we always set the Movement Direction to F, since we only want to play F animations. If you want to set up omnidirectional sprint, the sprint check could be removed. If the character is in the Strafe Rotation Mode, than set the Movement Direction based on what quadrant the "Direction" value is in, using the thresholds as the boundaries of each quadrant. For the L and R quadrants, the Movement Direction Bias value determines whether the character should have the left or right foot forward when strafing.
        (if (or (`|EnumEquality` (`self.RotationMode`) "NewEnumerator0") (`|EnumEquality` (`self.Gait`) "NewEnumerator2"))
          (set `self.MovementDirection` "NewEnumerator0")
          (elif (`KismetMathLibrary.InRange_FloatFloat` (`local.Direction`) _movementdirectionthresholds_fl_3_747c69604f939e7eff347d97bbd8a811 _movementdirectionthresholds_fr_5_790f2c4742cb53a5585dbfaf660f9cf0)
            (set `self.MovementDirection` "NewEnumerator0")
            (elif (`KismetMathLibrary.InRange_FloatFloat` (`local.Direction`) _movementdirectionthresholds_bl_7_630adc5a4b6c3af9da182e816edb311b _movementdirectionthresholds_fl_3_747c69604f939e7eff347d97bbd8a811)
              (set `self.MovementDirection` (select `/Game/Blueprints/Data/E_MovementDirectionBias` (`self.MovementDirectionBias`) :`NewEnumerator0` "NewEnumerator3" :`NewEnumerator1` "NewEnumerator2" :!type "/Game/Blueprints/Data/E_MovementDirection Enum"))
              (elif (`KismetMathLibrary.InRange_FloatFloat` (`local.Direction`) _movementdirectionthresholds_fr_5_790f2c4742cb53a5585dbfaf660f9cf0 _movementdirectionthresholds_br_9_67df35f84900050330f770a709e84cf7)
                (set `self.MovementDirection` (select `/Game/Blueprints/Data/E_MovementDirectionBias` (`self.MovementDirectionBias`) :`NewEnumerator0` "NewEnumerator4" :`NewEnumerator1` "NewEnumerator5" :!type "/Game/Blueprints/Data/E_MovementDirection Enum"))
                (else
                  (set `self.MovementDirection` "NewEnumerator1"))))))))))
