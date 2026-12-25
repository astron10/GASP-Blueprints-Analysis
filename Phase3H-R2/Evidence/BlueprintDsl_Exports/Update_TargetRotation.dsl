(fn `Update_TargetRotation` :threadsafe true
  (bind (_roottransform_location _roottransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.RootTransform`)))
  (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` (`self.TargetRotation`) _roottransform_rotation)))
  (bind (_value_roll _value_pitch _value_yaw) (`KismetMathLibrary.BreakRotator` (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`)))
  ;[1 1 1] In an effor to reduce asset count, the state machine setup uses only the 4 main cardinal directions (F,B,L,R). Typically, blendspaces could be used to solve for 45 or 135 degree angles, however, the heavy use of transition animations makes this difficult. Therefore, instead of relying soley on orientation warping, we give the steering node a custom target rotation, meaning we can make the F run rotate to run at 45 degrees, giving us a more natural feel, and increasing coverage with lower amounts of data. This function sets the Target Rotation to different things based on different conditions.
  (`|ExecutionSequence`
    (:`then_0`
      ;;[1 1 1] If the character is not moving, the target rotation should match the characters rotation.
      (if (`self.IsMoving`)
        (switch `/Game/Blueprints/Data/E_RotationMode` (`self.RotationMode`)
          (:`NewEnumerator0`
            ;;[1 1 1] When in the Orient to Movement rotation mode, the target rotation should always match the capsule rotation.
            (set `self.TargetRotation` (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`)))
          (:`NewEnumerator1`
            ;;[1 1 1] When in the Strafe rotation mode, an offset is applied to the target rotation in order for the directional animations to match the actual strafing angle.
            (set `self.TargetRotation` (`KismetMathLibrary.MakeRotator` _value_roll _value_pitch (+ _value_yaw (`PropertyAccess|Get_StrafeYawRotationOffset@UnBatched_ThreadSafe`))))))
        (else
          (set `self.TargetRotation` (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`)))))
    (:`then_1`
      ;;[1 1 1] Save the delta between the root and target rotation. This is mainly used in the Chooser to select different animations like starts and turns.
      (set `self.TargetRotationDelta` _returnvalue_yaw))))
