(fn `Get_LeanAmount` :threadsafe true
  (returns (ReturnValue :type "Vector2D Structure"))
  (bind (_returnvalue_x _returnvalue_y) (`KismetMathLibrary.BreakVector` (`self.CalculateRelativeAccelerationAmount`)))
  ;[1 1 1] This function uses the character’s Relative Acceleration Amount (calculated from the CalculateRelativeAcceleractionAmount function) to determine how far the additive lean blendspace can lean the character. It also scales its value by the current speed so that the character cannot lean as far when moving slowly.
  (return (`KismetMathLibrary.MakeVector2D` (* _returnvalue_y (`KismetMathLibrary.MapRangeClamped` (`self.Speed2D`) 165.0 375.0 0.5 1.0)))))
