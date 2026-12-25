(fn `JustTraversed` :threadsafe true
  (returns (ReturnValue :type Boolean))
  ;[1 1 1] This function is used to select the tail end of traversal animations when blending back to locomotion. For example, if the MovingTraversal anim curve value is greater than 1, and the default slot is NOT active (slots are not active when blending out), the character must be blending out from a moving traversal action, therefore this function will return true. The chooser then allows the Motion Matching node to select from the "FromTraversal" databases for a seamless followthrough.
  (return (and (not (`self.IsSlotActive` "DefaultSlot")) (> (`self.GetCurveValue` "MovingTraversal") 0.0) (<= (`KismetMathLibrary.Abs` (`self.Get_TrajectoryTurnAngle`)) 50.0))))
