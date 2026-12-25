(fn `OnStateEntry_LocomotionLoop` :threadsafe true
  (params (Context :type "AnimUpdateContext Structure (by ref)") (Node :type "AnimNodeReference Structure (by ref)"))
  (set `self.TargetRotationOnTransitionStart` (`self.TargetRotation`))
  (`self.SetBlendStackAnimFromChooser` "NewEnumerator1" false)
  (return))
