(fn `Get_OffsetRootTranslationRadius`
  (returns (ReturnValue :type "Float (double-precision)"))
  ;[1 1 1] Set the Offset Root Node's "Max Translation Error" radius froma console variable. This makes it easy to tune while playing.
  (return (`self.OffsetRootTranslationRadius`)))
