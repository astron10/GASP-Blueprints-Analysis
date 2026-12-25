(fn `Get_OffsetRootTranslationHalfLife` :threadsafe true
  (returns (ReturnValue :type "Float (double-precision)"))
  ;[1 1 1] This function controls the speed at which the Root Offset node can interpolate the root bone's translation. When stopped, we want to interpolate very quickly, so that the stop always ends at the capsule's center, but when moving, we allow for slightly smoother interpolation.
  (switch `/Game/Blueprints/Data/E_MovementState` (`self.MovementState`)
    (:`NewEnumerator4`
      (return 0.1))
    (:`NewEnumerator0`
      (return 0.3))))
