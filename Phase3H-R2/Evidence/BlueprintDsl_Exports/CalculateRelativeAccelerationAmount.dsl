(fn `CalculateRelativeAccelerationAmount` :threadsafe true
  (returns (ReturnValue :type "Vector Structure"))
  (bind _value (`PropertyAccess|CharacterProperties.CurrentMaxDeceleration_26_F675EA284CC1A5123C84449BAA351B9A`))
  (bind _value_2 (`PropertyAccess|CharacterProperties.CurrentMaxAcceleration_24_A51F19184F2BACEE0F3F85A780F122D6`))
  (bind (_charactertransform_location _charactertransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.CharacterTransform`)))
  (bind (_charactertransform_location_2 _charactertransform_rotation_2) (`KismetMathLibrary.BreakTransform` (`self.CharacterTransform`)))
  ;[1 1 1] This function calculates the character’s Relative Acceleration Amount. This value represents the current amount of acceleration or deceleration relative to the actor rotation. It is normalized to a range of -1 to 1 so that -1 equals the Max Braking Deceleration, and 1 equals the Max Acceleration of the Character Movement Component.
  (if (and (> (`PropertyAccess|CharacterProperties.CurrentMaxAcceleration_24_A51F19184F2BACEE0F3F85A780F122D6`) 0.0) (> (`PropertyAccess|CharacterProperties.CurrentMaxDeceleration_26_F675EA284CC1A5123C84449BAA351B9A`) 0.0))
    (if (> (`KismetMathLibrary.Dot_VectorVector` (`self.Acceleration`) (`self.Velocity`)) 0.0)
      (return (`KismetMathLibrary.LessLess_VectorRotator` (/ (`KismetMathLibrary.Vector_ClampSizeMax` (`self.VelocityAcceleration`) _value_2) _value_2) _charactertransform_rotation_2))
      (else
        (return (`KismetMathLibrary.LessLess_VectorRotator` (/ (`KismetMathLibrary.Vector_ClampSizeMax` (`self.VelocityAcceleration`) _value) _value) _charactertransform_rotation))))))
