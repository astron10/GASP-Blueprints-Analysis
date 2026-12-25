(fn `ShouldTurnInPlace` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (bind (_roottransform_location _roottransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.RootTransform`)))
  (bind (_returnvalue_roll _returnvalue_pitch _returnvalue_yaw) (`KismetMathLibrary.BreakRotator` (`KismetMathLibrary.NormalizedDeltaRotator` (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`) _roottransform_rotation)))
  ;[1 1 1] This function is used to determine if the character is turning in place by checking if the root bone rotation is different from the character’s capsule rotation. For this project, if the rotation is greater than 50 degrees and the character is currently aiming, the character should be turned in place. We also allow turn in places to play if the character has just stopped, which gives us a "Stick Flick" behavior.
  ;
  ; Turn in place behavior during the aiming state is still WIP. Additional limits need to be applied to the steering or root offset node to prevent the character from lagging too far behind.
  (return (and (>= (`KismetMathLibrary.Abs` _returnvalue_yaw) 50.0) (or (`PropertyAccess|CharacterProperties.InputState_32_04D997924898849E2B907292D8F9311E.WantsToAim_7_3A4AA0AA4DE529A3B213E68BECD246F8`) (and (`|EnumEquality` (`self.MovementState`) "NewEnumerator4") (`|EnumEquality` (`self.MovementState_LastFrame`) "NewEnumerator0"))))))
