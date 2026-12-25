(fn `BlueprintThreadSafeUpdateAnimation`
  (params (DeltaTime :type "Float (single-precision)"))
  (if (and (`self.HasOwningActor`) (`self.UseThreadSafeUpdateAnimation`))
    (`self.Update_Logic`)))
