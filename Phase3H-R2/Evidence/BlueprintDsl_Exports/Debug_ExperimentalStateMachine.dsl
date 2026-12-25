(fn `Debug_ExperimentalStateMachine`
  (locals (MeshLocation :type "Vector Structure" :default (0.0 0.0 0.0)) (DrawOrigin :type "Vector Structure") (DrawRotation :type "Rotator Structure"))
  (bind _returnvalue (`GameplayStatics.GetPlayerController` 0))
  (bind (_returnvalue_location _returnvalue_rotation) (`KismetMathLibrary.BreakTransform` (`AnimationWarpingLibrary.GetOffsetRootTransform` (`AnimNodeReference|OffsetRoot`))))
  (bind (_movementdirectionthresholds_fl_3_747c69604f939e7eff347d97bbd8a811 _movementdirectionthresholds_fr_5_790f2c4742cb53a5585dbfaf660f9cf0 _movementdirectionthresholds_bl_7_630adc5a4b6c3af9da182e816edb311b _movementdirectionthresholds_br_9_67df35f84900050330f770a709e84cf7) (break `/Game/Blueprints/Data/S_MovementDirectionThresholds` (`self.MovementDirectionThresholds`)))
  (bind (_charactertransform_location _charactertransform_rotation) (`KismetMathLibrary.BreakTransform` (`self.CharacterTransform`)))
  (if (`Pawn.IsLocallyControlled` (`self.TryGetPawnOwner`))
    (set `local.MeshLocation` (`SceneComponent.K2_GetComponentLocation` (`self.GetOwningComponent`)))
    (set `local.DrawOrigin` (+ (`SceneComponent.K2_GetComponentLocation` (`self.GetOwningComponent`)) (0.0 0.0 100.0)))
    (`/Engine/EditorBlueprintResources/StandardMacros.IsValid` _returnvalue
      (:`Is Valid`
        (set `local.DrawRotation` (`Controller.GetControlRotation` _returnvalue)))
      (:`Is Not Valid`
        (set `local.DrawRotation` (struct))))
    (`|ExecutionSequence`
      (:`then_0`
        (bind _returnvalue_2 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCvar.DrawCharacterDebugStates"))
        (if _returnvalue_2
          (`DrawDebugLibrary.DrawDebugString` (`DrawDebugLibrary.MakeVisualLoggerDebugDrawer` "Draw Debug Library") (`KismetStringLibrary.Concat_StrStr` (`|GetEnumeratorNameAsString` (`self.MovementMode`)) " | " (`|GetEnumeratorNameAsString` (`self.Stance`)) " | " (`|GetEnumeratorNameAsString` (`self.Gait`)) " | " (`|GetEnumeratorNameAsString` (`self.MovementDirection`))) (+ (`local.DrawOrigin`) (`KismetMathLibrary.GreaterGreater_VectorRotator` (0.0 50.0 -10.0) (`local.DrawRotation`))) (`local.DrawRotation`) (struct :`Color` (struct :`A` 1.0) :`Thickness` 0.5) false (struct :`Height` 5.0))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_BoolStates` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 -20.0) (`|MakeArray` "Is Moving:" "Is Pivoting: " "Should turn In Place: ") (`|MakeArray` (`self.IsMoving`) (`self.IsPivoting`) (`self.ShouldTurnInPlace`)))
          (switch `int` (`self.LocomotionSetup`)
            (:`0`
              (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_StringArray` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 -40.0) "" "" (`|MakeArray` (`KismetStringLibrary.Concat_StrStr` "Current Anim: " (`KismetSystemLibrary.GetDisplayName` (`self.CurrentSelectedAnim`))) (`KismetStringLibrary.Concat_StrStr` "Current Database: " (`KismetSystemLibrary.GetDisplayName` (`self.CurrentSelectedDatabase`))) (`KismetStringLibrary.Concat_StrStr` "Last MM Cost: " (`KismetStringLibrary.Conv_DoubleToString` (`self.MM Search Cost`)))))
              (bind _returnvalue_3 (`/Game/Blueprints/Data/BFL_HelpfulFunctions.GetObjectNames` (`self.ValidDatabases`)))
              (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_StringArray` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 -60.0) "Chosen Databases:" "   - " _returnvalue_3 (`KismetSystemLibrary.GetDisplayName` (`self.CurrentSelectedDatabase`)) " <<<"))
            (:`1`
              (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_StringArray` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 -40.0) "" "" (`|MakeArray` (`KismetStringLibrary.Concat_StrStr` "Current State: " (`|GetEnumeratorNameAsString` (`self.StateMachineState`))) (`KismetStringLibrary.Concat_StrStr` "Last Transition: " (`|GetArrayItem` (`self.TransitionHistory`))) (`KismetStringLibrary.Concat_StrStr` "Last MM Cost: " (`KismetStringLibrary.Conv_DoubleToString` (`self.Search Cost`)))))
              (bind _returnvalue_4 (`/Game/Blueprints/Data/BFL_HelpfulFunctions.GetObjectNames` (`self.ValidAnims`)))
              (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_StringArray` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 -60.0) "Chosen Anims:" "   - " _returnvalue_4 (`KismetSystemLibrary.GetDisplayName` (`.Anim_3_CE8F6C8948855759C43A24A538203DDC` (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`)))) " <<<")))))
      (:`then_1`
        (bind _returnvalue_5 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCvar.DrawCharacterDebugGraphs"))
        (if _returnvalue_5
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.PawnSpeedHistory`) (`self.Speed2D`) 50)
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.MoveData_Speed_History`) (`self.GetCurveValue` "MoveData_Speed") 50)
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.Phase_History`) (`self.GetCurveValue` "Phase") 100)
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.Contact_L_History`) (`self.GetCurveValue` "contact_l") 100)
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.Contact_R_History`) (`self.GetCurveValue` "contact_r") 100)
          (`DrawDebugLibrary.AddToFloatHistoryArray` (`self.Enable_Warping_History`) (`self.GetCurveValue` "Enable_Warping") 100)
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_MultiLineGraph` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 0.0) (50.0 50.0) (0.0 0.0) (50.0 600.0) "" "0                600" (`|MakeArray` (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Pawn Speed" (struct :`G` 1.0 :`A` 1.0) (`self.PawnSpeedHistory`)) (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Anim Speed (Curve)" (struct :`R` 0.2 :`G` 1.0 :`B` 0.2 :`A` 1.0) (`self.MoveData_Speed_History`))))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_MultiLineGraph` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 110.0 0.0) (50.0 50.0) (0.0 -1.0) (0.0 1.0) "" "-1       0        1" (`|MakeArray` (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Phase" (struct :`R` 1.0 :`G` 1.0 :`B` 1.0 :`A` 1.0) (`self.Phase_History`))))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_MultiLineGraph` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 50.0 65.0) (50.0 50.0) (0.0 0.0) (0.0 100.0) "" "0              100" (`|MakeArray` (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Contact L (Remapped)" (struct :`R` 1.0 :`A` 1.0) (`self.Contact_L_History`)) (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Contact R (Remapped)" (struct :`G` 0.916667 :`B` 1.0 :`A` 1.0) (`self.Contact_R_History`))))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DebugDraw_MultiLineGraph` (`local.DrawOrigin`) (`local.DrawRotation`) (0.0 110.0 65.0) (50.0 50.0) (0.0 0.0) (0.0 1.0) "" "0                1" (`|MakeArray` (make `/Game/Blueprints/Data/S_DebugGraphLineProperties` "Enable Warping" (struct :`R` 1.0 :`G` 1.0 :`A` 1.0) (`self.Enable_Warping_History`))))))
      (:`then_2`
        (bind _returnvalue_6 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCvar.DrawCharacterDebugShapes"))
        (if _returnvalue_6
          (set `local.MeshLocation` (`SceneComponent.K2_GetComponentLocation` (`self.GetOwningComponent`)))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugArrowWithCircle` true false true false "" (0.0 0.0 0.0) (`local.MeshLocation`) (`KismetMathLibrary.Conv_RotatorToVector` _charactertransform_rotation) (0.0 0.0 1.0) 50.0 50.0 50.0 100 (struct :`A` 1.0))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugArrowWithCircle` false false true false "" (0.0 0.0 0.0) (`local.MeshLocation`) (`self.Velocity`) (0.0 0.0 1.5) 0.0 (`KismetMathLibrary.MapRangeClamped` (`KismetMathLibrary.VSize` (`self.Velocity`)) 0.0 500.0 0.0 50.0) 50.0 100 (struct :`R` 1.0 :`G` 0.666667 :`A` 1.0))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugArrowWithCircle` false false true false "" (0.0 0.0 0.0) (`local.MeshLocation`) (`self.Trj_FutureVelocity`) (0.0 0.0 1.0) 0.0 (`KismetMathLibrary.MapRangeClamped` (`KismetMathLibrary.VSize` (`self.Trj_FutureVelocity`)) 0.0 500.0 0.0 50.0) 50.0 100 (struct :`R` 0.7 :`G` 0.466667 :`A` 1.0))
          (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugArrowWithCircle` false false true true "Root Rotation" (0.0 0.0 10.0) (`local.MeshLocation`) (`KismetMathLibrary.Conv_RotatorToVector` (`KismetMathLibrary.ComposeRotators` _returnvalue_rotation (struct :`Yaw` 90.0))) (0.0 0.0 2.0) 50.0 25.0 50.0 100 (struct :`R` 1.0 :`A` 1.0))
          (if (`self.UseExperimentalStateMachine`)
            (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugArrowWithCircle` false false true true "Target Rotation" (0.0 0.0 5.0) (`local.MeshLocation`) (`KismetMathLibrary.Conv_RotatorToVector` (`self.TargetRotation`)) (0.0 0.0 1.5) 50.0 25.0 50.0 100 (struct :`G` 0.333333 :`B` 1.0 :`A` 1.0))
            (`/Game/Blueprints/Data/BFL_HelpfulFunctions.DrawDebugAngleThresholds` (`local.MeshLocation`) (0.0 0.0 1.0) (`PropertyAccess|CharacterProperties.OrientationIntent_49_38FB872B46ADBB0ED766758157174BB1`) (`|MakeArray` _movementdirectionthresholds_fl_3_747c69604f939e7eff347d97bbd8a811 _movementdirectionthresholds_fr_5_790f2c4742cb53a5585dbfaf660f9cf0 _movementdirectionthresholds_bl_7_630adc5a4b6c3af9da182e816edb311b _movementdirectionthresholds_br_9_67df35f84900050330f770a709e84cf7) 40.0 50.0 (struct :`A` 1.0))))))))
