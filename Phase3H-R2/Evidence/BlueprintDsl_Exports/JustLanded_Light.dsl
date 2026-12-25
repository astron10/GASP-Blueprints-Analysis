(fn `JustLanded_Light` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (bind (_movementdirection _justlanded _landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb) (break `/Game/Blueprints/Data/S_CharacterPropertiesForAnimation` (`self.CharacterProperties`)))
  (bind (_landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb_x _landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb_y _landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb_z) (`KismetMathLibrary.BreakVector` _landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb))
  ;[1 1 1] If the character has just landed and the land velocity was less than the heavy land speed threshold, play light land animations.
  (return (and _justlanded (< (`KismetMathLibrary.Abs` _landvelocity_40_ad6ed73d49ee6f5998ecd7acb2d5d7eb_z) (`KismetMathLibrary.Abs` (`self.HeavyLandSpeedThreshold`))))))
