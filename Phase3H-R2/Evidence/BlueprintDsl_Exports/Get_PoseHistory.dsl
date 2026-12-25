(fn `Get_PoseHistory`
  (returns (ReturnValue :type "PoseHistoryReference Structure"))
  (return (`PoseSearchHistoryCollectorAnimNodeLibrary.GetPoseHistoryReference` (`PoseSearchHistoryCollectorAnimNodeLibrary.ConvertToPoseHistoryNodePure` (`AnimNodeReference|PoseHistory`)))))
