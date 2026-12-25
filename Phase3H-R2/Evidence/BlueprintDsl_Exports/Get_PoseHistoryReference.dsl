(fn `Get_PoseHistoryReference` :threadsafe true
  (returns (ReturnValue :type "PoseHistoryReference Structure"))
  (return (`PoseSearchHistoryCollectorAnimNodeLibrary.GetPoseHistoryReference` (`PoseSearchHistoryCollectorAnimNodeLibrary.ConvertToPoseHistoryNodePure` (`AnimNodeReference|PoseHistory`)))))
