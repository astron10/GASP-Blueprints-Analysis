(fn `Get_MMNotifyRecencyTimeOut` :threadsafe true
  (returns (ReturnValue :type "Float (double-precision)"))
  ;[1 1 1] This function is used to change the notify recency time out of the Motion Matching node based on the current gait.
  (return (select `/Game/Blueprints/Data/E_Gait` (`self.Gait`) :`NewEnumerator0` 0.2 :`NewEnumerator1` 0.2 :`NewEnumerator2` 0.16)))
