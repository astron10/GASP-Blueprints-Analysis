(fn `AllowFootPinning` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (return (and (select `/Game/Blueprints/Data/E_MovementMode` (`self.MovementMode`) :`NewEnumerator4` true) (`self.IsMoving`))))
