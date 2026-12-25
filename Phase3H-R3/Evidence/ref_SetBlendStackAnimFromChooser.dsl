(fn `SetBlendStackAnimFromChooser` :threadsafe true
  (params (StateMachineState :type "/Game/Blueprints/Data/E_ExperimentalStateMachineState Enum" :default "NewEnumerator0") (ForceBlend :type Boolean :default true))
  (locals (ChooserOutputs :type "/Game/Blueprints/Data/S_ChooserOutputs Structure") (ChooserResult :type "AnimationAsset Object Reference"))
  (bind (_selectedanim _selectedtime _biscontinuingposesearch _wantedplayrate _bloop _bismirrored _blendparameters _selecteddatabase _searchcost) (break `PoseSearchBlueprintResult` (`PoseSearchLibrary.MotionMatch` self (`self.ValidAnims`) "PoseHistory")))
  (bind ((`StartTime_6_43E5D7A74934F395460447B8CF09CCD0` _starttime) (`BlendTime_17_03484D0C47973BE17EEED696F1BA5A71` _blend_time) (`BlendProfile_20_AEB69035499C59E1822DAABD551E8A04` _blend_profile) (`Tags_10_A4BB08A3498365A2555AB9BD0C25C6D6` _tags)) (break `/Game/Blueprints/Data/S_ChooserOutputs` (`local.ChooserOutputs`)))
  (bind _mmcostlimit (`.MMCostLimit_14_EE821DB04859F3C97C61FDABF10BEDA1` (break `/Game/Blueprints/Data/S_ChooserOutputs` (`local.ChooserOutputs`))))
  (bind (_asanimation_asset _bsuccess) (cast `AnimationAsset` _selectedanim :!pure true))
  (bind _output (`|GetArrayItem` (`self.ValidAnims`)))
  ;[1 1 1] This function is the heart of the Experimental State Machine Setup, and is called in all of the "OnStateEntry_" functions in the State Controller. It's job is to set properties on the Blend Stack (using the Blend Stack Inputs struct) from a chooser, and perform a single-frame motion match when needed. Whenver the Blend Stack Input's anim asset reference is changed, the Blend Stack will automatically trigger a blend to the new animation, using whatever blend parameters are currently input to the Blend Stack node via the struct.
  (`|ExecutionSequence`
    (:`then_0`
      ;;[1 1 1] Set the "State Machine State" from the function's input. This is used within the chooser below to select the main category of animations to select from, and prevents us from needing a separate chooser for each state.
      (set `self.StateMachineState` (`local.StateMachineState`))
      ;;[1 1 1] Cache the previous "Blend Stack Inputs", which is effectively the previously selected animation with all of its metadata. Allthough currently unused, this could be used to do things like override blend times by comparing the current and previous tags.
      (set `self.Previous_BlendStackInputs` (`self.BlendStackInputs`))
      ;;[1 1 1] Reset various bools that are used in transitions. This makes sure that if one of these bools caused a transition into a state (which then calls this function from the "OnStateEntry_" function), these are reset, preventing them from triggering more than one transition.
      (set `self.NoValidAnim` false)
      (set `self.NotifyTransition_Re-Transition` false)
      (set `self.NotifyTransition_ToLoop` false))
    (:`then_1`
      ;;[1 1 1] Evaulate the chooser which contains all the animations for this character's locomotion. The chooser will output every animation that matches the selection criteria, along with an output struct which is used to select additional data such as blend times and tags. (There is currently a limitation in choosers where even if it outputs an array of assets, only the first valid output struct will be output. This should be fixed in a future release). If there are no valid animation, set the "No Valid Anim" condition to true, which will trigger a blend to the next state (if this function is called from a transition state).
      (bind (_s_chooseroutputs _result) (`|EvaluateChooser2` null)
        (:`execute`
          (set `local.ChooserOutputs` _s_chooseroutputs)
          (bind _output_get (set `self.ValidAnims` _result))
          (if (`KismetArrayLibrary.Array_IsNotEmpty` _output_get)
            ;;[1 1 1] If there is a valid animation, set the Blend Stack Inputs from the data output by the chooser. If multiple animations are output, only the first will be used unless overidden by a Motion Match.
            (setmembers `/Game/Blueprints/Data/S_BlendStackInputs` :`StructRef` (`self.BlendStackInputs`) :`Anim` _output :`Loop` (`PoseSearchLibrary.IsAnimationAssetLooping` _output) :`Start Time` _starttime :`Blend Time` _blend_time :`Blend Profile` (`self.GetBlendProfileByName` _blend_profile) :`Tags` _tags)
            (else
              (set `self.NoValidAnim` true)
              (return))))))
    (:`then_2`
      ;;[1 1 1] If the "Use MM" property on the chooser ouput struct is set to true (meaning an animation with this property set was selected by the chooser), perform a motion match on all the animations output by the chooser (could be one or many), and override the Blend Stack Inputs struct's properties based on the Motion Match result. This allows us to use the chooser for broad animation selection, but still rely on motion matching to select animations and entry frames basd on pose or trajectory, giving us lots of control. If the "MM Cost Limit" property is greater than 0, than the best result must pass this threshold in order to be considered valid. In some cases this can be useful if we only want to pick the animation if it's a very close match. If motion matching fails to find a result (usually if an asset is set to use motion matching in the chooser but does not contain a "Branch In" notify state), or if the asset fails to pass the cost limit check, then we set NoValidAnim to true, and exit the function.
      (if (`.UseMM_1_0589FED6454F3E55DCDCAC8A2DC241EE` (break `/Game/Blueprints/Data/S_ChooserOutputs` (`local.ChooserOutputs`)))
        (set `self.Search Cost` _searchcost)
        (if (and _bsuccess (select `bool` (> _mmcostlimit 0.0) :`false` true :`true` (<= _searchcost _mmcostlimit)))
          (setmembers `/Game/Blueprints/Data/S_BlendStackInputs` :`StructRef` (`self.BlendStackInputs`) :`Anim` _asanimation_asset :`Loop` (`PoseSearchLibrary.IsAnimationAssetLooping` _asanimation_asset) :`Start Time` _selectedtime)
          (else
            (set `self.NoValidAnim` true)
            (return)))))
    (:`then_3`
      ;;[1 1 1] If the anim asset reference on the Blend Stack Inputs struct has changed, than the Blend Stack node will automatically trigger a blend to the new animation. However, if the chooser picks an anim asset that is already playing (such as doing the same pivot twice in a row), then we have to force the Blend Stack to re-blend into whatever is set in the struct. This ensures that whenever we call this function, we can always trigger a new blend, regardless of the current animation. The only time that we dont force a blend is on the looping states, since if we are already playing that loop, we dont need to re-blend into it. This can happen in rare instances if we are playing a loop, then try to play something like a pivot but no result is valid, so we transition back to the same looping animation.
      (if (`local.ForceBlend`)
        (`BlendStackAnimNodeLibrary.ForceBlendNextUpdate` (`BlendStackAnimNodeLibrary.ConvertToBlendStackNodePure` (`AnimNodeReference|State Machine Blend Stack`)))))))
