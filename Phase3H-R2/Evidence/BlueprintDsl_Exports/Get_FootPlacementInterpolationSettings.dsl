(fn `Get_FootPlacementInterpolationSettings` :threadsafe true
  (returns (ReturnValue :type "FootPlacementInterpolationSettings Structure"))
  (bind ((`BlendCurve_33_AB7092AF401C249A0E2A368257ABD445` _blend_curve) (`Tags_19_18D941324A799DF19CBC80B5DC420349` _tags)) (break `/Game/Blueprints/Data/S_BlendStackInputs` (`self.BlendStackInputs`)))
  ;[1 1 1] This function gives the steering node a target rotation. This target is calculated using the future facing direction from the predicted trajectory. This allows the steering node to rotate toward a future direction, rather than always steering toward the current actor rotation, which could cause it to lag too far behind.
  (return (select `bool` (select `bool` (`self.UseExperimentalStateMachine`) :`false` (`KismetArrayLibrary.Array_Contains` (`self.CurrentDatabaseTags`) "Stops") :`true` (`KismetArrayLibrary.Array_Contains` _tags "Stop")) :`false` (`self.InterpolationSettings_Default`) :`true` (`self.InterpolationSettings_Stops`))))
