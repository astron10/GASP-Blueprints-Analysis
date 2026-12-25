(fn `Get_PoseHistory_Old`
  (returns (ReturnValue :type "PoseHistoryReference Structure"))
  (return (`PoseSearchHistoryCollectorAnimNodeLibrary.GetPoseHistoryReference` (`PoseSearchHistoryCollectorAnimNodeLibrary.ConvertToPoseHistoryNodePure` (`AnimNodeReference|PoseHistory`)))))
