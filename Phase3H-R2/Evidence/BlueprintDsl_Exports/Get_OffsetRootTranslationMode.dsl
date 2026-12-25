(fn `Get_OffsetRootTranslationMode` :threadsafe true
  (returns (ReturnValue :type "EOffsetRootBoneMode Enum"))
  ;[1 1 1] This function is used to determine the Offset Root Translation mode. If we are currently playing a montage in the default slot, if we are in the air, or if we are on the ground but not moving, we do not want to maintain any Translational offset.
  ;
  ; The Release Enum essentially blends out any offset, after which it will be locked to the capsule location, just as it would be without a root offset node.
  ;
  ; The Interpolate Enum means the root is allowed to deviate slightly from the capsule location based on root motion, but will always try to interpolate back toward center. This is helpful when the animation data and capsule movement are not perfectly matched, such as during starts, pivots, and other complex movements.
  (if (`self.IsSlotActive` "DefaultSlot")
    (return "Release")
    (else
      (switch `/Game/Blueprints/Data/E_MovementMode` (`self.MovementMode`)
        (:`NewEnumerator4`
          (if (`self.IsMoving`)
            (return "Interpolate")
            (else
              (return "Release"))))
        (:`NewEnumerator5`
          (return "Release"))))))
