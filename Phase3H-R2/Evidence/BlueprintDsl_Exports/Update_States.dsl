(fn `Update_States` :threadsafe true
  ;[1 1 1] This function caches all of the important gameplay relevant states that the character is in as well as saves the last frame's value so that we can determine when the value has changed. It saves them into easy to read Enums for convenience, which are primarily used in the Motion Matching Chooser to filter out motion matching databases, so that only motions from the current gameplay state can be selected.
  (`|ExecutionSequence`
    (:`then_0`
      ;;[1 1 1] Caches the character’s Movement Mode and saves the last frame's value. The Movement Mode Enum is the main mode that the character movement component is in. This mode is saved into a custom Enum with similar names, so that we can map multiple modes into one, and gives us more freedom over the naming.
      (set `self.MovementMode_LastFrame` (`self.MovementMode`))
      (set `self.MovementMode` (`PropertyAccess|CharacterProperties.MovementMode_2_5EAAF2DE40EEFFC0CEB680A055920D1F`)))
    (:`then_1`
      ;;[1 1 1] Caches the character's Rotation Mode and saves the last frame's value. The Rotation Mode Enum describes the rotation behavior of the capsule in the character movement component.
      ;;
      ;; OrientToMovement describes when the character rotates toward the direction of movement (traditional 3rd person action adventure style).
      ;;
      ;; Strafe describes when the character rotates toward the camera direction (traditional 3rd person shooter style).
      ;;
      (set `self.RotationMode_LastFrame` (`self.RotationMode`))
      (set `self.RotationMode` (`PropertyAccess|CharacterProperties.RotationMode_5_09FB56C54CBB02C7BA2238AF05967717`)))
    (:`then_2`
      ;;[1 1 1] Caches the character’s Movement State and saves the last frame's value. The Movement State Enum describes whether or not the character wants to be moving and playing locomotion animations, or wants to be stopped and playing idle animations. It does not represent whether or not the character currently has a velocity, rather it is calculated using the current and future velocities to determine if the character is trying to move (future velocity does not equal 0), or trying to stop (future velocity equals 0).
      (set `self.MovementState_LastFrame` (`self.MovementState`))
      (if (`self.IsMoving`)
        (set `self.MovementState` "NewEnumerator0")
        (else
          (set `self.MovementState` "NewEnumerator4"))))
    (:`then_3`
      ;;[1 1 1] Caches the character's Gait and saves the last frame's value. The Gait Enum describes the intended style of locomotion from input, not the current speed. For example, the character could be moving slowly but still be in the Run Gait Enum state.
      (set `self.Gait_LastFrame` (`self.Gait`))
      (set `self.Gait` (`PropertyAccess|CharacterProperties.Gait_12_F5E602A54C3D796AEF369F97F8840DFA`)))
    (:`then_4`
      ;;[1 1 1] Caches the character Stance and saves the last frame's value. The Stance Enum describes whether the character movement component is in the crouching mode or not.
      (set `self.Stance_LastFrame` (`self.Stance`))
      (set `self.Stance` (`PropertyAccess|CharacterProperties.Stance_9_1D5931DB4C5B00938B77A7B2C5B74DD6`)))))
