(fn `Enable_AO` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (bind _returnvalue_x (`KismetMathLibrary.BreakVector2D` (`self.Get_AOValue`)))
  ;[1 1 1] This function enables the aim offset if the character is in strafe mode, and is currently aligned with the camera within a set threshold, but not when a montage is playing in the default slot.
  (return (and (<= (`KismetMathLibrary.Abs` _returnvalue_x) (select `/Game/Blueprints/Data/E_MovementState` (`self.MovementState`) :`NewEnumerator4` 115.0 :`NewEnumerator0` 180.0)) (`|EnumEquality` (`self.RotationMode`) "NewEnumerator1") (< (`self.Blueprint_GetSlotMontageLocalWeight` "DefaultSlot") 0.5))))
