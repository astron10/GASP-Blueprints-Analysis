(fn `Update_EssentialValues` :threadsafe true
  (bind (_roottransform_location _roottransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.RootTransform`)))
  (`|ExecutionSequence`
    (:`then_0`
      ;[1 1 1] Cache the actor (capsule) transform. This is mainly for convenience and to ensure thread safety with Property Access.
      (set `self.CharacterTransform_LastFrame` (`self.CharacterTransform`))
      (set `self.CharacterTransform` (`PropertyAccess|CharacterProperties.ActorTransform_16_F865FEEB42A03F0C9D1B7F8D29ACD19F`)))
    (:`then_1`
      ;[1 1 1] Caches the root bone transform from the offset root bone node if possible. Storing the offset this way instead of using the Get Socket Transform function ensures a more accurate value. Since Skeletal Meshes are rotated -90 degrees by default in editor, an offset is added to make angle comparisons against other transforms easier.
      (if true
        (set `self.RootTransform` (`KismetMathLibrary.MakeTransform` (.location (`AnimationWarpingLibrary.GetOffsetRootTransform` (`AnimNodeReference|OffsetRoot`))) (`KismetMathLibrary.MakeRotator` (.roll (.rotation (`AnimationWarpingLibrary.GetOffsetRootTransform` (`AnimNodeReference|OffsetRoot`)))) (.pitch (.rotation (`AnimationWarpingLibrary.GetOffsetRootTransform` (`AnimNodeReference|OffsetRoot`)))) (+ (.yaw (.rotation (`AnimationWarpingLibrary.GetOffsetRootTransform` (`AnimNodeReference|OffsetRoot`)))) 90.0))))
        (else
          (set `self.RootTransform` (`self.CharacterTransform`)))))
    (:`then_2`
      ;[1 1 1] Caches important information about the Character’s Acceleration, which is the input acceleration applied by the movement component, not the physical acceleration. Although not all of these values are currently used in the graph, they are important to have on hand for additional features.
      (set `self.Acceleration_LastFrame` (`self.Acceleration`))
      (bind _output_get (set `self.Acceleration` (`PropertyAccess|CharacterProperties.InputAcceleration_21_5C93A8BB46763C31AC835FA9A3C9FE88`)))
      (bind _output_get_2 (set `self.AccelerationAmount` (`KismetMathLibrary.SafeDivide` (`KismetMathLibrary.VSize` _output_get) (`PropertyAccess|CharacterProperties.CurrentMaxAcceleration_24_A51F19184F2BACEE0F3F85A780F122D6`))))
      (set `self.HasAcceleration` (> _output_get_2 0.0)))
    (:`then_3`
      ;[1 1 1] Caches important information about the Character’s Velocity. Although not all of these values are currently used in the graph, they are important to have on hand for additional features.
      (set `self.Velocity_LastFrame` (`self.Velocity`))
      (bind _output_get_3 (set `self.Velocity` (`PropertyAccess|CharacterProperties.Velocity_19_E4BA1C9D46E4A6BAC5DD63A4A1A93BE0`)))
      (bind _output_get_4 (set `self.Speed2D` (`KismetMathLibrary.VSizeXY` _output_get_3)))
      (set `self.HasVelocity` (> _output_get_4 5.0))
      (bind _output_get_5 (set `self.VelocityAcceleration` (/ (- (`self.Velocity`) (`self.Velocity_LastFrame`)) (`KismetMathLibrary.FMax` (`PropertyAccess|GetDeltaSeconds`) 0.001))))
      (set `self.RelativeAcceleration` (`KismetMathLibrary.LessLess_VectorRotator` _output_get_5 _roottransform_rotation))
      (if (`self.HasVelocity`)
        (set `self.LastNonZeroVelocity` (`self.Velocity`))))))
