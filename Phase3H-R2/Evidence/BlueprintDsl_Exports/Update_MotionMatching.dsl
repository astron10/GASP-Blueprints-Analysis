(fn `Update_MotionMatching` :threadsafe true
  (params (Context :type "AnimUpdateContext Structure (by ref)") (Node :type "AnimNodeReference Structure (by ref)"))
  ;[1 1 1] This Anim Node Function is called whenever the Motion Matching node is updated. It evaluates a Chooser asset which returns an array of Pose Search Database assets based on the current gameplay context. This allows us to perform higher level filtering, giving us more control over what animations the motion matching system is able to select from.
  ;
  ; For example, we only search from the walk databases when the character is walking (controlled via the player’s input), preventing motion matching from selecting runs when the character is trying to walk.
  ;
  (bind _result (`|EvaluateChooser2` self)
    (:`execute`
      (bind _output_get (set `self.ValidDatabases` _result))
      (`MotionMatchingAnimNodeLibrary.SetDatabasesToSearch` (`MotionMatchingAnimNodeLibrary.ConvertToMotionMatchingNodePure` Node) _output_get (`self.Get_MMInterruptMode`))
      (return))))
