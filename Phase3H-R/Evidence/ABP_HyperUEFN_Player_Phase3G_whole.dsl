(animgraph `AnimGraph`
  (bind MotionMatching_0 (`MotionMatching` :`BlendTime` 0.5 :`BlendOption` HermiteCubic :`bShouldFilterNotifies` true :`MaxBlendInTimeToOverrideAnimation` 0.03 :`PlayerDepthBlendInTimeMultiplier` 1.1))
  (bind PoseSearchHistoryCollector_0 (`PoseSearchHistoryCollector` :`Source` MotionMatching_0 :`TransformTrajectory` (`PropertyAccess|Trajectory`) :`SamplingInterval` 0.0 :`CollectedBones` [(struct :`BoneName` foot_r) (struct :`BoneName` foot_l) (struct :`BoneName` thigh_r) (struct :`BoneName` thigh_l) (struct :`BoneName` spine_05) (struct :`BoneName` pelvis)] :`CollectedCurves` [Phase] :`RootBoneRecoveryTime` 0.3))
  (bind OffsetRootBone_0 (`OffsetRootBone` :`Source` PoseSearchHistoryCollector_0 :`RotationMode` Accumulate :`TranslationHalflife` 0.2 :`RotationHalfLife` 0.0 :`MaxTranslationError` 30.0 :`MaxRotationError` 45.0))
  (bind Root_0 (`Root` :`Result` OffsetRootBone_0)))

(blendstack `AnimGraph/MotionMatching_0`
  (bind BlendStackInput_0 (`BlendStackInput`))
  (bind BlendStackResult_0 (`BlendStackResult` :`Result` BlendStackInput_0)))
