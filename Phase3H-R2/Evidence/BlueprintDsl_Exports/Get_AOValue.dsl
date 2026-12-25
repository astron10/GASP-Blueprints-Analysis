(fn `Get_AOValue` :threadsafe true
  (returns (ReturnValue :type "Vector2D Structure"))
  (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` (`.AimingRotation_29_9817B3384AC40E67F1E5E39238ADEEEA` (break `/Game/Blueprints/Data/S_CharacterPropertiesForAnimation` (`self.CharacterProperties`))) (.rotation (`self.RootTransform`)))))
  (bind (_returnvalue_x _returnvalue_y) (`KismetMathLibrary.BreakVector` (`KismetMathLibrary.VLerp` (`KismetMathLibrary.MakeVector` _returnvalue_yaw _returnvalue_pitch) (0.0 0.0 0.0) (`self.GetCurveValue` "Disable_AO"))))
  ;[1 1 1] This function calculates the rotation difference between the character’s root bone and the camera’s control rotation. The difference is used to drive the aim offset blendspace.
  (return (`KismetMathLibrary.MakeVector2D` _returnvalue_x _returnvalue_y)))
