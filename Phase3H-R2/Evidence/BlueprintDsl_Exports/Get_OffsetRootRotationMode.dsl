(fn `Get_OffsetRootRotationMode` :threadsafe true
  (returns (ReturnValue :type "EOffsetRootBoneMode Enum"))
  ;[1 1 1] This function is used to determine the Offset Root Rotation mode. If there is currently a montage playing in the default slot, we do not want to maintain any rotational offset, therefore release the offset. If not, allow the offset to accumulate.
  ;
  ; The Release Enum essentially blends out any offset, after which it will be locked to the capsule rotation, just as it would be without a root offset node.
  ;
  ; The Accumulate Enum means the root will counter-rotate any changes to the capsule rotation, making it appear to rotate independently from the capsule, which allows root motion and steering to fully control its rotation.
  (if (`self.IsSlotActive` "DefaultSlot")
    (return "Release")
    (else
      (return "Accumulate"))))
