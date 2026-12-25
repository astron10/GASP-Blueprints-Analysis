(fn `IsAnimationAlmostComplete` :threadsafe true
  (returns (ReturnValue :type Boolean))
  (bind _blendstacknode (`BlendStackAnimNodeLibrary.ConvertToBlendStackNodePure` (`AnimNodeReference|State Machine Blend Stack`)))
  ;[1 1 1] This function is used in the State Controller to trigger a blend whenever the currently playing animation is nearing it's end. At the moment we are using a fixed value of .75 seconds, since all of our transition animations have long "tails". This may need to be adjusted for shorter animation. This value could also be set by adding to the chooser outputs, so that each animation could specify how far from the end should a transition be triggered.
  (return (and (not (`BlendStackAnimNodeLibrary.IsCurrentAssetLooping` _blendstacknode)) (<= (`BlendStackAnimNodeLibrary.GetCurrentAssetTimeRemaining` _blendstacknode) 0.75))))
