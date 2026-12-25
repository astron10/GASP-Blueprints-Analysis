(fn `EnableSteering` :threadsafe true
  (params (Node :type "AnimNodeReference Structure (by ref)"))
  (returns (ReturnValue :type Boolean))
  ;[1 1 1] This function determines if root motion from the animations can be steered by checking if the character is moving or in the air. This prevents idle animations from getting steered, which could cause sliding.
  (return (and (or (`|EnumEquality` (`self.MovementState`) "NewEnumerator0") (`|EnumEquality` (`self.MovementMode`) "NewEnumerator5")) (`BlendStackAnimNodeLibrary.GetCurrentBlendStackAnimIsActive` Node))))
