(fn `Get_MovementDirectionThresholds` :threadsafe true
  (returns (ReturnValue :type "/Game/Blueprints/Data/S_MovementDirectionThresholds Structure"))
  ;[1 1 1] This function adjusts the thresholds of the Movement Direction quadrants based on various conditions. These are largely subjective things and can be tuned to fit your needs. You can see the quadrants change if you enable state machine debugging in the widget.
  (switch `/Game/Blueprints/Data/E_MovementDirection` (`self.MovementDirection`)
    (:`NewEnumerator0`
      _)
    (:`NewEnumerator1`
      _)
    (:`NewEnumerator3`
      (if (`self.IsPivoting`) :!label _label
        _
        (elif (and (`.Loop_10_8449993743CEC16731CC8FAB59BD2480` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`))) (not (`PropertyAccess|CharacterProperties.InputState_32_04D997924898849E2B907292D8F9311E.WantsToAim_7_3A4AA0AA4DE529A3B213E68BECD246F8`)))
          ;;[1 1 1] If the character is in the L or R quadrant, widen it only if the character it playing a transition animation or is aiming. This means that whenever the character is playing a looping animation and not aiming, moving at a 45 or 135 will put the character into the F or B direction, which feels a bit more natural.
          (return (struct :`FL` -60.0 :`FR` 60.0 :`BL` -140.0 :`BR` 140.0))
          (else
            (return (struct :`FL` -40.0 :`FR` 40.0 :`BL` -140.0 :`BR` 140.0))))))
    (:`NewEnumerator2`
      (goto _label))
    (:`NewEnumerator4`
      (goto _label))
    (:`NewEnumerator5`
      (goto _label)))
  ;;[1 1 1] Widen the F and B quadrant if the character is currently in the F or B directions, or is pivoting. This makes it less likely to switch to the L and R quadrants if you are already in the F or B one and moving at a 45 or 135 degree angle.
  (return (struct :`FL` -60.0 :`FR` 60.0 :`BL` -120.0 :`BR` 120.0)))
