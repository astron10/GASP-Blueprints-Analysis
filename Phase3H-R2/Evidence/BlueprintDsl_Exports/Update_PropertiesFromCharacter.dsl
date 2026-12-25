(fn `Update_PropertiesFromCharacter`
  (bind _returnvalue (message `/Game/Blueprints/BPI_SandboxCharacter_Pawn.Get_PropertiesForAnimation` (`self.GetOwningActor`)))
  (set `self.CharacterProperties` _returnvalue))
