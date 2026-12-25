(fn `Get_AO_Yaw` :threadsafe true
  (returns (ReturnValue :type "Float (double-precision)"))
  (bind _returnvalue_x (`KismetMathLibrary.BreakVector2D` (`self.Get_AOValue`)))
  ;[1 1 1] This gets only the yaw value of the aim offset, and is used in the chooser for the state machine to select which idle breaks to do depending on the look angle.
  (return (select `/Game/Blueprints/Data/E_RotationMode` (`self.RotationMode`) :`NewEnumerator1` _returnvalue_x)))
