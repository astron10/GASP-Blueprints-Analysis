(fn `Update_CVarDrivenVariables`
  ;[1 1 1] Since getting Console Variables values in Blueprint is not thread safe yet we have to cache the values queried to later be able to be used by BlueprintThreadSafe functions.
  _
  (bind _returnvalue (`self.GetOwningComponent`))
  (`|ExecutionSequence`
    (:`then_0`
      (bind _returnvalue_2 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "a.animnode.offsetrootbone.enable"))
      (set `self.OffsetRootBoneEnabled` _returnvalue_2))
    (:`then_1`
      (bind _returnvalue_3 (`KismetSystemLibrary.GetConsoleVariableIntValue` "DDCvar.MMDatabaseLOD"))
      (set `self.MMDatabaseLOD` _returnvalue_3))
    (:`then_2`
      (bind _returnvalue_4 (`KismetSystemLibrary.GetConsoleVariableFloatValue` "DDCvar.OffsetRootBone.TranslationRadius"))
      (set `self.OffsetRootTranslationRadius` _returnvalue_4))
    (:`then_3`
      (bind _returnvalue_5 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCVar.ThreadSafeAnimationUpdate.Enable"))
      (set `self.UseThreadSafeUpdateAnimation` _returnvalue_5))
    (:`then_4`
      (bind _returnvalue_6 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCvar.DrawCharacterDebugShapes"))
      (set `self.DebugExperimentalStateMachine` _returnvalue_6))
    (:`then_5`
      (bind _returnvalue_7 (`KismetSystemLibrary.GetConsoleVariableBoolValue` "DDCVar.ExperimentalStateMachine.Enable"))
      (set `self.UseExperimentalStateMachine` (and (or _returnvalue_7 (`ActorComponent.ComponentHasTag` _returnvalue "Force SM Setup")) (not (`ActorComponent.ComponentHasTag` _returnvalue "Force MM Setup")))))
    (:`then_6`
      (bind _returnvalue_8 (`KismetSystemLibrary.GetConsoleVariableIntValue` "DDCVar.LocomotionSetupCMC"))
      (bind _output_get (set `self.LocomotionSetup` _returnvalue_8))
      (set `self.UseExperimentalStateMachine` (`KismetMathLibrary.Conv_IntToBool` _output_get)))))
