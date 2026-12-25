(fn `Update_MotionMatching_PostSelection` :threadsafe true
  (params (Context :type "AnimUpdateContext Structure (by ref)") (Node :type "AnimNodeReference Structure (by ref)"))
  (bind _result (`MotionMatchingAnimNodeLibrary.GetMotionMatchingSearchResult` (`MotionMatchingAnimNodeLibrary.ConvertToMotionMatchingNodePure` Node)))
  (bind (_result_selectedanim _result_selectedtime _result_biscontinuingposesearch _result_wantedplayrate _result_bloop _result_bismirrored _result_blendparameters _result_selecteddatabase) (break `PoseSearchBlueprintResult` _result))
  ;[1 1 1] This function is called after the Motion Matching node has selected an animation. In this case, we cache the database the selected animation is in, in order to grab the tags in the EventGraph (due to a thread safety issue).
  ;
  ; In the future, we plan to use this function to control additional things such as blend time and blend profiles based on the selected animation.
  (set `self.CurrentSelectedAnim` _result_selectedanim)
  (bind _output_get (set `self.CurrentSelectedDatabase` _result_selecteddatabase))
  (set `self.CurrentDatabaseTags` (`PoseSearchLibrary.GetDatabaseTags` _output_get)))
