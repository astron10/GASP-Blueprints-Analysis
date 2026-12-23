# 01 — Asset Settings / Class Defaults

| 项 | 值 |
|---|---|
| 资产 | `/Game/FullSample/GASP/Blueprints/ACF_MMTemplate_ABP.ACF_MMTemplate_ABP` |
| 资产类 | `ACF_MMTemplate_ABP_C`(AnimationBlueprintGeneratedClass)| 
| 父类 | `/Script/CharacterController.ACFAnimInstance`(ACF 原生 AnimInstance)|
| Skeleton | `/Game/FullSample/GASP/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin`(依赖列表确认)|
| 引擎 | UE 5.8.2-56702186+++UE5+Release-5.8 |
| ClassFlags | 12847112 |
| 引用者 | ACF_MMFullPlayer_BP, ACF_MMUltPlayer_BP, ACF_MMSparseTemplate_ABP, CHT_PoseSearchDatabases×3, CHT_AnimationsForStateMachine, BP_NotifyState_EarlyTransition |

## CDO 属性(164 项)— 实测默认值

```json
{
 "character": "None",
 "characterMovement": "None",
 "movementMode": "OnGround",
 "movementMode_LastFrame": "OnGround",
 "rotationMode": "OrientToMovement",
 "rotationMode_LastFrame": "OrientToMovement",
 "movementState": "Idle",
 "movementState_LastFrame": "Moving",
 "gait": "Walk",
 "gait_LastFrame": "Walk",
 "stance": "Stand",
 "stance_LastFrame": "Stand",
 "characterTransform": {
  "location": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "rotation": {
   "pitch": 0,
   "yaw": 0,
   "roll": 0
  },
  "scale": {
   "x": 1,
   "y": 1,
   "z": 1
  }
 },
 "characterTransform_LastFrame": {
  "location": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "rotation": {
   "pitch": 0,
   "yaw": 0,
   "roll": 0
  },
  "scale": {
   "x": 1,
   "y": 1,
   "z": 1
  }
 },
 "rootTransform": {
  "location": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "rotation": {
   "pitch": 0,
   "yaw": 0,
   "roll": 0
  },
  "scale": {
   "x": 1,
   "y": 1,
   "z": 1
  }
 },
 "hasAcceleration": false,
 "acceleration_0": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "acceleration_LastFrame": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "accelerationAmount": 0,
 "hasVelocity": false,
 "velocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "velocity_LastFrame": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "velocityAcceleration": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "lastNonZeroVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "speed2D": 0,
 "trajectoryGenerationData_Idle": {
  "rotateTowardsMovementSpeed": 0,
  "maxControllerYawRate": 100,
  "bendVelocityTowardsAcceleration": 0,
  "bUseSpeedRemappingCurve": false,
  "speedRemappingCurve": {
   "editorCurveData": {
    "keys": [],
    "defaultValue": 3.4028234663852886e+38,
    "preInfinityExtrap": "RCCE_Constant",
    "postInfinityExtrap": "RCCE_Constant"
   },
   "externalCurve": "None"
  },
  "bUseAccelerationRemappingCurve": false,
  "accelerationRemappingCurve": {
   "editorCurveData": {
    "keys": [],
    "defaultValue": 3.4028234663852886e+38,
    "preInfinityExtrap": "RCCE_Constant",
    "postInfinityExtrap": "RCCE_Constant"
   },
   "externalCurve": "None"
  }
 },
 "trajectoryGenerationData_Moving": {
  "rotateTowardsMovementSpeed": 0,
  "maxControllerYawRate": 0,
  "bendVelocityTowardsAcceleration": 0,
  "bUseSpeedRemappingCurve": false,
  "speedRemappingCurve": {
   "editorCurveData": {
    "keys": [],
    "defaultValue": 3.4028234663852886e+38,
    "preInfinityExtrap": "RCCE_Constant",
    "postInfinityExtrap": "RCCE_Constant"
   },
   "externalCurve": "None"
  },
  "bUseAccelerationRemappingCurve": false,
  "accelerationRemappingCurve": {
   "editorCurveData": {
    "keys": [],
    "defaultValue": 3.4028234663852886e+38,
    "preInfinityExtrap": "RCCE_Constant",
    "postInfinityExtrap": "RCCE_Constant"
   },
   "externalCurve": "None"
  }
 },
 "trajectory": {
  "samples": []
 },
 "trajectoryCollision": {
  "timeToLand": 0,
  "landSpeed": 0
 },
 "previousDesiredControllerYaw": 0,
 "mMDatabaseLOD": 0,
 "currentSelectedDatabase": "None",
 "currentDatabaseTags": [],
 "heavyLandSpeedThreshold": 700,
 "interactionTransform": {
  "location": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "rotation": {
   "pitch": 0,
   "yaw": 0,
   "roll": 0
  },
  "scale": {
   "x": 1,
   "y": 1,
   "z": 1
  }
 },
 "trj_PastVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "trj_CurrentVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "trj_FutureVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "offsetRootBoneEnabled": true,
 "blendStackInputs": {
  "anim": "None",
  "loop": false,
  "start Time": 0,
  "blend Time": 0,
  "blend Profile": "None",
  "tags": []
 },
 "previous_BlendStackInputs": {
  "anim": "None",
  "loop": false,
  "start Time": 0,
  "blend Time": 0,
  "blend Profile": "None",
  "tags": []
 },
 "stateMachineState": "Idle Loop",
 "noValidAnim": true,
 "notifyTransition_Re-Transition": false,
 "notifyTransition_ToLoop": false,
 "debugExperimentalStateMachine": false,
 "useExperimentalStateMachine": false,
 "plantSettings_Default": {
  "speedThreshold": 60,
  "distanceToGround": 10,
  "lockType": "PivotAroundBall",
  "unplantRadius": 20,
  "replantRadiusRatio": 0.20000000298023224,
  "unplantAngle": 60,
  "replantAngleRatio": 0.20000000298023224,
  "maxExtensionRatio": 0.5,
  "minExtensionRatio": 0.20000000298023224,
  "separatingDistance": 0,
  "unalignmentSpeedThreshold": 200,
  "ankleTwistReduction": 0.75,
  "bReconstructWorldPlantFromVelocity": false,
  "bAdjustHeelBeforePlanting": false
 },
 "plantSettings_Stops": {
  "speedThreshold": 20,
  "distanceToGround": 10,
  "lockType": "PivotAroundBall",
  "unplantRadius": 40,
  "replantRadiusRatio": 0.75,
  "unplantAngle": 60,
  "replantAngleRatio": 0.20000000298023224,
  "maxExtensionRatio": 0.5,
  "minExtensionRatio": 0.20000000298023224,
  "separatingDistance": 0,
  "unalignmentSpeedThreshold": 200,
  "ankleTwistReduction": 0.75,
  "bReconstructWorldPlantFromVelocity": false,
  "bAdjustHeelBeforePlanting": false
 },
 "interpolationSettings_Default": {
  "unplantLinearStiffness": 100,
  "unplantLinearDamping": 1,
  "unplantAngularStiffness": 450,
  "unplantAngularDamping": 1,
  "separationStiffness": 1000,
  "separationDamping": 1,
  "floorLinearStiffness": 1000,
  "floorLinearDamping": 1,
  "floorAngularStiffness": 450,
  "floorAngularDamping": 1,
  "bEnableFloorInterpolation": true,
  "bSmoothRootBone": false,
  "bEnableSeparationInterpolation": true
 },
 "interpolationSettings_Stops": {
  "unplantLinearStiffness": 250,
  "unplantLinearDamping": 1,
  "unplantAngularStiffness": 450,
  "unplantAngularDamping": 1,
  "separationStiffness": 1000,
  "separationDamping": 1,
  "floorLinearStiffness": 1000,
  "floorLinearDamping": 1,
  "floorAngularStiffness": 450,
  "floorAngularDamping": 1,
  "bEnableFloorInterpolation": true,
  "bSmoothRootBone": false,
  "bEnableSeparationInterpolation": true
 },
 "movementDirection": "F",
 "movementDirectionLastFrame": "F",
 "movementDirectionBias": "LeftFootForward",
 "movementDirectionThresholds": {
  "fL": -60,
  "fR": 60,
  "bL": -120,
  "bR": 120
 },
 "targetRotation": {
  "pitch": 0,
  "yaw": 0,
  "roll": 0
 },
 "targetRotationOnTransitionStart": {
  "pitch": 0,
  "yaw": 0,
  "roll": 0
 },
 "offsetRootTranslationRadius": 30,
 "isSandboxCharacterValid": false,
 "useThreadSafeUpdateAnimation": true,
 "search Cost": 0,
 "targetRotationDelta": 0,
 "motionComp": "None",
 "riding": false,
 "ridingComp": "None",
 "turnInPlaceMaxAngle": 50,
 "useDenseDB": true,
 "enableIK": false,
 "handL_IK_Alpha": 0,
 "max Rotation Error": 90,
 "onMovesetChanged": "()",
 "onOverlayChanged": "()",
 "onRiderLayerChanged": "()",
 "isMovingSpeedThreshold": 0.019999999552965164,
 "yawOffsetLimit": 60,
 "directionDeadZone": 10,
 "leaningFactor": 0.5,
 "turnRateSmoothing": 2,
 "aimOffsetInterpSpeed": 10,
 "movesetLayers": [
  {
   "moveset": {
    "refPath": "/Game/FullSample/Animations/Locomotion/Unarmed/ACF_UnarmedMoveset.ACF_UnarmedMoveset_C"
   },
   "tagName": {
    "tagName": "Moveset"
   }
  }
 ],
 "overlayLayers": [
  {
   "overlay": {
    "refPath": "/Game/FullSample/GASP/Animations/Overlays/ACF_MMSwordOverlay.ACF_MMSwordOverlay_C"
   },
   "tagName": {
    "tagName": "Moveset.SingleHandSword"
   }
  },
  {
   "overlay": {
    "refPath": "/Game/FullSample/GASP/Animations/Overlays/Additive/ACF_BowAdditiveOverlay.ACF_BowAdditiveOverlay_C"
   },
   "tagName": {
    "tagName": "Moveset.Bow"
   }
  },
  {
   "overlay": {
    "refPath": "/Game/FullSample/GASP/Animations/Overlays/Additive/Weapons/Rifle/ACF_MMRifleAdditiveOverlay.ACF_MMRifleAdditiveOverlay_C"
   },
   "tagName": {
    "tagName": "Moveset.Rifle"
   }
  },
  {
   "overlay": {
    "refPath": "/Game/FullSample/GASP/Animations/Overlays/Additive/Weapons/Pistol/ACF_MMPistolAdditiveOverlay.ACF_MMPistolAdditiveOverlay_C"
   },
   "tagName": {
    "tagName": "Moveset.Pistol"
   }
  },
  {
   "overlay": {
    "refPath": "/Game/FullSample/Animations/AnimBPs/Overlays/ACF_UnarmedOverlay.ACF_UnarmedOverlay_C"
   },
   "tagName": {
    "tagName": "Moveset"
   }
  }
 ],
 "riderLayers": [
  {
   "riderLayer": {
    "refPath": "/Game/FullSample/Animations/AnimBPs/ACF_HorseRiderLayer.ACF_HorseRiderLayer_C"
   },
   "tagName": {
    "tagName": "Mount.Horse"
   }
  },
  {
   "riderLayer": {
    "refPath": "/Game/FullSample/Animations/AnimBPs/ACF_CarRiderLayer.ACF_CarRiderLayer_C"
   },
   "tagName": {
    "tagName": "Mount.Car"
   }
  }
 ],
 "iKLayer": {
  "refPath": "/AscentCombatFramework/Animation/ACF_IKLayer_ABP.ACF_IKLayer_ABP_C"
 },
 "currentMoveset": {
  "moveset": "None",
  "tagName": {
   "tagName": "None"
  }
 },
 "currentOverlay": {
  "overlay": "None",
  "tagName": {
   "tagName": "None"
  }
 },
 "currentRiderLayer": {
  "riderLayer": "None",
  "tagName": {
   "tagName": "None"
  }
 },
 "currentMovesetInstance": "None",
 "currentOverlayInstance": "None",
 "currentRiderInstance": "None",
 "bUpdateMovementData": true,
 "bUpdateLocationData": true,
 "bUpdateRotationData": true,
 "bUpdateSpeedData": true,
 "bUpdateAccelerationData": true,
 "bUpdateAimData": true,
 "bUpdateJumpData": true,
 "bUpdateLeaningData": true,
 "bCanUseAdditive": false,
 "bIsCrouching": false,
 "bWasCrouching": false,
 "bCrouchChanged": false,
 "bIsOnGround": false,
 "bIsWalking": false,
 "bWasWalking": false,
 "bWalkStateChanged": false,
 "bIsStrafing": false,
 "bIsSwimming": false,
 "displacement": 0,
 "displacementDelta": 0,
 "ownerLocation": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "ownerRotation": {
  "pitch": 0,
  "yaw": 0,
  "roll": 0
 },
 "controlRotation": {
  "pitch": 0,
  "yaw": 0,
  "roll": 0
 },
 "previousRotation": {
  "pitch": 0,
  "yaw": 0,
  "roll": 0
 },
 "yawSpeed": 0,
 "yawDelta": 0,
 "yawOffset": 0,
 "bWasMoving": false,
 "bIsMoving": false,
 "direction": 0,
 "directionWithOffset": 0,
 "speed": 0,
 "deltaInputDirection": 0,
 "normalizedSpeed": 0,
 "previousSpeed": 0,
 "normalizedSwimSpeed": 0,
 "worldSpeed": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "worldSpeed2D": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "localSpeed2D": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "speedDirection": "Front",
 "speedDirectionWithOffset": "Front",
 "lastSpeedDirection": "Front",
 "lastSpeedDirectionWithOffset": "Front",
 "aimOffset": {
  "x": 0,
  "y": 0
 },
 "rootTrans": {
  "location": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "rotation": {
   "pitch": 0,
   "yaw": 0,
   "roll": 0
  },
  "scale": {
   "x": 1,
   "y": 1,
   "z": 1
  }
 },
 "turnRate": 0,
 "bIsInAir": false,
 "bIsJumping": false,
 "bIsFalling": false,
 "groundDistance": -1,
 "timeToApex": 0,
 "bIsAccelerating": false,
 "acceleration": 0,
 "acceleration2D": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "normalizedAccel": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "localAccel2D": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "pivotDirection": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "timeSinceLastPivot": 0,
 "accelerationDirection": "Front",
 "leanAngle": 0,
 "enableFootIK": true,
 "enableHandIK": false,
 "characterOwner": "None",
 "movementComp": "None",
 "desiredStartDirection": "Front",
 "rootMotionMode": "RootMotionFromMontagesOnly",
 "bReceiveNotifiesFromLinkedInstances": false,
 "bPropagateNotifiesToLinkedInstances": false,
 "bUseMainInstanceMontageEvaluationData": false,
 "onMontageBlendingOut": "()",
 "onMontageBlendedIn": "()",
 "onMontageStarted": "()",
 "onMontageEnded": "()",
 "onAllMontageInstancesEnded": "()",
 "onMontageSectionChanged": "()"
}
```

## AnimInstance 生命周期(依据 EventGraph 入口节点,非推测)

- `EventBlueprintUpdateAnimation` → 节点 K2Node_Event_0 @ -976,-160
- `EventBlueprintInitializeAnimation` → 节点 K2Node_Event_1 @ -752,-944
- `EventBlueprintPostEvaluateAnimation` → 节点 K2Node_Event_3 @ -32,368
- `Custom|OnRidingStateChanged` → 节点 K2Node_CustomEvent_0 @ 800,-672

- `BlueprintThreadSafeUpdateAnimation` 为**函数图**(ThreadSafe,PropertyAccess 节点 ×37 与其配合),非事件。
- 生命周期执行顺序(引擎约定): InitializeAnimation → BlueprintThreadSafeUpdateAnimation(每帧 worker)→ BlueprintUpdateAnimation(游戏线程)→ PostEvaluateAnimation。数据依赖见 03/04 报告的函数调用图。