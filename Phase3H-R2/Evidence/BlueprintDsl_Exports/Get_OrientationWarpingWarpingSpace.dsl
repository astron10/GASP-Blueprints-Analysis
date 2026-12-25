(fn `Get_OrientationWarpingWarpingSpace` :threadsafe true
  (returns (ReturnValue :type "EOrientationWarpingSpace Enum"))
  ;[1 1 1] Orientation Warping uses Offset Root Bone's root orientation as its warping space when it's enabled.
  ; When warping mode is in Component mode, we assume root bone is identity.
  (if (`self.OffsetRootBoneEnabled`)
    (return "RootBoneTransform")
    (else
      (return "ComponentTransform"))))
