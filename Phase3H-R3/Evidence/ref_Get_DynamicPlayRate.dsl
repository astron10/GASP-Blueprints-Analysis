(fn `Get_DynamicPlayRate` :threadsafe true
  (params (BlendStackInput :type "AnimNodeReference Structure (by ref)"))
  (returns (ReturnValue :type "Float (double-precision)"))
  (locals (AnimSequence :type "AnimSequence Object Reference") (AnimTime :type "Float (single-precision)" :default 0.0) (SpeedCurve :type "Float (single-precision)" :default 0.0) (AlphaCurve :type "Float (single-precision)" :default 0.0) (MaxDynamicPlayRate :type "Float (single-precision)" :default 0.0) (MinDynamicPlayRate :type "Float (single-precision)" :default 0.0))
  (bind (_outvalue _returnvalue) (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (`local.AnimSequence`) "MinDynamicPlayRate" (`local.AnimTime`)))
  (bind (_outvalue_2 _returnvalue_2) (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (`local.AnimSequence`) "MoveData_Speed" (`local.AnimTime`)))
  (bind (_outvalue_3 _returnvalue_3) (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (`local.AnimSequence`) "Enable_Warping" (`local.AnimTime`)))
  (bind (_outvalue_4 _returnvalue_4) (`AnimationWarpingLibrary.GetCurveValueFromAnimation` (`local.AnimSequence`) "MaxDynamicPlayRate" (`local.AnimTime`)))
  ;[1 1 1] This function is used to dynamically scale the play rate of the animation in the Blend Stack based on the capsule speed and speed curves baked into the animations.
  (bind _asanim_sequence (cast `AnimSequence` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAsset` BlendStackInput))
    (:`then`
      (set `local.AnimSequence` _asanim_sequence)
      (set `local.AnimTime` (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimAssetTime` (`local.BlendStackInput`)))
      (`|ExecutionSequence`
        (:`then_0`
          ;;[1 1 1] Cache the value of the Enable_PlayRateWarping curve at the current frame of the animation. This acts as an alpha, allowing us to smoothly enable and disable rate warping at different points in an animation. If the curve is not found on the animation, then return a Play Rate of 1.
          (if _returnvalue_3
            (set `local.AlphaCurve` _outvalue_3)
            (else
              (return 1.0))))
        (:`then_1`
          ;;[1 1 1] Cache the value of the speed curve at the current frame of the animation. If the curve is not found on the animation, then return a Play Rate of 1.
          (if _returnvalue_2
            (set `local.SpeedCurve` _outvalue_2)
            (else
              (return 1.0))))
        (:`then_2`
          ;;[1 1 1] Set the min and max values of the play rate using curves on the animation. If the curves are not present, use a standard default of Max: 1.25 and Min .75. Currently the only animations that use the min and max curves are some of the backwards run animations, as they dont look good if rate scaled too fast.
          (if _returnvalue_4
            (set `local.MaxDynamicPlayRate` _outvalue_4)
            (else
              (set `local.MaxDynamicPlayRate` 1.25))))
        (:`then_3`
          (if _returnvalue
            (set `local.MinDynamicPlayRate` _outvalue)
            (else
              (set `local.MinDynamicPlayRate` 0.75))))
        (:`then_4`
          ;;[1 1 1] Divide the current speed of the capsule by the current speed of the animation to determine how much the animation should be rate-scaled, and clamp the result using the min and max values. Finally, use the alpha curve to blend in or out of the calculated rate.
          (return (`KismetMathLibrary.Lerp` 1.0 (`KismetMathLibrary.FClamp` (`KismetMathLibrary.SafeDivide` (`self.Speed2D`) (`KismetMathLibrary.FClamp` (`local.SpeedCurve`) 1.0 999.0)) (`local.MinDynamicPlayRate`) (`local.MaxDynamicPlayRate`)) (`local.AlphaCurve`))))))
    (:`CastFailed`
      (return 1.0))))
