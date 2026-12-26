# Official IsAnimationAlmostComplete Function Contract

Source (local R2 Phase3H-R2/Evidence/BlueprintDsl_Exports/IsAnimationAlmostComplete.dsl): `(fn IsAnimationAlmostComplete :threadsafe true (returns (ReturnValue Boolean))`; no parameters.
Body: ConvertToBlendStackNodePure(AnimNodeReference|State Machine Blend Stack); return (and (not (BlendStackAnimNodeLibrary.IsCurrentAssetLooping node)) (<= (BlendStackAnimNodeLibrary.GetCurrentAssetTimeRemaining node) 0.75)).
VERIFIED: no params, bool, threadsafe, 0.75 threshold, loop guard. Official invalid node/null behavior is not specified in the exported DSL → UNRESOLVED. In Hyper adaptation, CurrentSelectedAnimation + CurrentSelectedTime are used because no official BlendStack node exists; invalid/null/negative/out-of-range time returns false explicitly (Hyper adaptation, not claimed as official invalid-node behavior).
