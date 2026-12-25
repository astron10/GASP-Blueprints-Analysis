(fn `OnUpdate_TransitionToLocomotion` :threadsafe true
  (params (Context :type "AnimUpdateContext Structure (by ref)") (Node :type "AnimNodeReference Structure (by ref)"))
  ;[1 1 1] This value is used in a transition condition that handles the "breaking" of a rotational start or pivot animation.
  (bind _output_get (set `self.TargetRotationOnTransitionStart` (`KismetMathLibrary.RInterpTo` (stale _output_get) (`self.TargetRotation`) (`self.GetDeltaSeconds`) 5.0)))
  (return))
