(fn `ShouldSpinTransition` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (bind (_roottransform_location _roottransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.RootTransform`)))
  (bind (_charactertransform_location _charactertransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.CharacterTransform`)))
  (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` _charactertransform_rotation _roottransform_rotation)))
  ;[1 1 1] If the root bone rotation and character’s capsule rotations are very different while moving, this function will allow a spin transition animation to play. Spin transitions are locomotion animations that rotate the character while moving in a fixed world direction, and are useful when switching rotation modes.
  ;
  ; For example, if the character is running toward the camera using the Orient to Movement mode and then switching to strafe, this would require the character to spin 180 degrees very quickly. A spin transition animation would be an ideal transition for this gameplay scenario. Currently, we are using refacing starts in place of spin transitions, but plan to provide actual spin transition data in a future release.
  (return (and (>= (`KismetMathLibrary.Abs` _returnvalue_yaw) 130.0) (>= (`self.Speed2D`) 150.0) (not (`KismetArrayLibrary.Array_Contains` (`self.CurrentDatabaseTags`) "Pivots")))))
