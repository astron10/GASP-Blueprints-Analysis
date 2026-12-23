# 01 — Component Settings / Class Defaults

- 资产: `/Game/FullSample/GASP/Blueprints/ACFMotionMatchingComponentBP.ACFMotionMatchingComponentBP`
- 资产类: `ACFMotionMatchingComponentBP_C` (Blueprint Generated Class)
- 父类: `/Script/Engine.ActorComponent`
- 引擎: UE 5.8.2-56702186+++UE5+Release-5.8(ACF 插件按 5.6.0 设计,兼容性对话框确认加载)
- 引用者: ACF_MMFullPlayer_BP, ACF_MMTemplate_ABP, ACF_MMUltPlayer_BP

## CDO 属性值 (Class Defaults,共 43 项)

### 实测默认值(按属性名 get_properties)

**变量默认值:**

```json
{
 "CharacterMovement": "None",
 "TraversalResult": {
  "actionType": "None",
  "hasFrontLedge": false,
  "frontLedgeLocation": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "frontLedgeNormal": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "hasBackLedge": false,
  "backLedgeLocation": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "backLedgeNormal": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "hasBackFloor": false,
  "backFloorLocation": {
   "x": 0,
   "y": 0,
   "z": 0
  },
  "obstacleHeight": 0,
  "obstacleDepth": 0,
  "backLedgeHeight": 0,
  "hitComponent": "None",
  "chosenMontage": "None",
  "startTime": 0,
  "playRate": 0
 },
 "DoingTraversalAction": false,
 "IgnoreCorrectionsDelay": 0.20000000298023224,
 "WasMovingOnGroundLastFrame_Simulated": true,
 "LastUpdateVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "StrafeSpeedMapCurve": {
  "refPath": "/Game/FullSample/GASP/Blueprints/Data/Curve_StrafeSpeedMap.Curve_StrafeSpeedMap"
 },
 "Gait": "Run",
 "WalkSpeeds": {
  "x": 200,
  "y": 180,
  "z": 150
 },
 "RunSpeeds": {
  "x": 500,
  "y": 350,
  "z": 300
 },
 "SprintSpeeds": {
  "x": 700,
  "y": 700,
  "z": 700
 },
 "CrouchSpeeds": {
  "x": 225,
  "y": 200,
  "z": 180
 },
 "JustLanded": false,
 "LandVelocity": {
  "x": 0,
  "y": 0,
  "z": 0
 },
 "UsingAttributeBasedRootMotion": false,
 "CharacterInputState": {
  "wantsToSprint": false,
  "wantsToWalk": false,
  "wantsToStrafe": true,
  "wantsToAim": false
 },
 "MotionWarping": "None",
 "CharOwner": "None",
 "MovementStickMode": "Fixed Speed - Walk / Run",
 "AnalogWalk/RunThreshold": 0.699999988079071,
 "FoleyAudioBank": {
  "refPath": "/Game/FullSample/GASP/Audio/Foley/DefaultFoleyEventAudioBank.DefaultFoleyEventAudioBank"
 },
 "Mesh": "None",
 "CapsuleComponent": "None",
 "InputVector": {
  "x": 0,
  "y": 0
 },
 "Draw Debug ": 0,
 "Debug Duration": 5,
 "TryVaultEverything": false,
 "ACF_VaultComponent_BP": "None",
 "SkipBack": false,
 "ShowDebug": false,
 "TraversalHeightTreshaold": 30
}
```

**组件设置:**

```json
{
 "primaryComponentTick": {
  "tickGroup": "TG_DuringPhysics",
  "endTickGroup": "TG_PrePhysics",
  "bTickEvenWhenPaused": false,
  "bCanEverTick": true,
  "bStartWithTickEnabled": true,
  "bAllowTickOnDedicatedServer": true,
  "tickInterval": 0
 },
 "componentTags": [],
 "bReplicates": true,
 "bAutoActivate": false,
 "bEditableWhenInherited": true,
 "bCanEverAffectNavigation": false,
 "bIsEditorOnly": false,
 "bReplicateUsingRegisteredSubObjectList": false,
 "assetUserData": [],
 "onComponentActivated": "()",
 "onComponentDeactivated": "()"
}
```

### 属性类型 Schema(list_properties 全量)

```json
{
 "characterMovement": {
  "type": "object",
  "title": "/Script/CharacterController.ACFCharacterMovementComponent",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "traversalResult": {
  "title": "S_TraversalCheckResult",
  "type": "object",
  "properties": {
   "actionType": {
    "type": "string",
    "title": "E_TraversalActionType",
    "enum": [
     "None",
     "Hurdle",
     "Vault",
     "Mantle"
    ]
   },
   "hasFrontLedge": {
    "type": "boolean"
   },
   "frontLedgeLocation": {
    "title": "Vector",
    "type": "object",
    "properties": {
     "x": {
      "type": "number"
     },
     "y": {
      "type": "number"
     },
     "z": {
      "type": "number"
     }
    },
    "required": [
     "x",
     "y",
     "z"
    ]
   },
   "frontLedgeNormal": {
    "title": "Vector",
    "type": "object",
    "properties": {
     "x": {
      "type": "number"
     },
     "y": {
      "type": "number"
     },
     "z": {
      "type": "number"
     }
    },
    "required": [
     "x",
     "y",
     "z"
    ]
   },
   "hasBackLedge": {
    "type": "boolean"
   },
   "backLedgeLocation": {
    "title": "Vector",
    "type": "object",
    "properties": {
     "x": {
      "type": "number"
     },
     "y": {
      "type": "number"
     },
     "z": {
      "type": "number"
     }
    },
    "required": [
     "x",
     "y",
     "z"
    ]
   },
   "backLedgeNormal": {
    "title": "Vector",
    "type": "object",
    "properties": {
     "x": {
      "type": "number"
     },
     "y": {
      "type": "number"
     },
     "z": {
      "type": "number"
     }
    },
    "required": [
     "x",
     "y",
     "z"
    ]
   },
   "hasBackFloor": {
    "type": "boolean"
   },
   "backFloorLocation": {
    "title": "Vector",
    "type": "object",
    "properties": {
     "x": {
      "type": "number"
     },
     "y": {
      "type": "number"
     },
     "z": {
      "type": "number"
     }
    },
    "required": [
     "x",
     "y",
     "z"
    ]
   },
   "obstacleHeight": {
    "type": "number"
   },
   "obstacleDepth": {
    "type": "number"
   },
   "backLedgeHeight": {
    "type": "number"
   },
   "hitComponent": {
    "type": "object",
    "title": "/Script/Engine.PrimitiveComponent",
    "description": "Represents a reference to a UObject or UClass.",
    "properties": {
     "refPath": {
      "type": "string",
      "description": "The reference stored as a soft path string."
     }
    },
    "required": [
     "refPath"
    ]
   },
   "chosenMontage": {
    "type": "object",
    "title": "/Script/Engine.AnimMontage",
    "description": "Represents a reference to a UObject or UClass.",
    "properties": {
     "refPath": {
      "type": "string",
      "description": "The reference stored as a soft path string."
     }
    },
    "required": [
     "refPath"
    ]
   },
   "startTime": {
    "type": "number"
   },
   "playRate": {
    "type": "number"
   }
  },
  "required": [
   "actionType",
   "hasFrontLedge",
   "frontLedgeLocation",
   "frontLedgeNormal",
   "hasBackLedge",
   "backLedgeLocation",
   "backLedgeNormal",
   "hasBackFloor",
   "backFloorLocation",
   "obstacleHeight",
   "obstacleDepth",
   "backLedgeHeight",
   "hitComponent",
   "chosenMontage",
   "startTime",
   "playRate"
  ]
 },
 "doingTraversalAction": {
  "type": "boolean"
 },
 "ignoreCorrectionsDelay": {
  "type": "number"
 },
 "wasMovingOnGroundLastFrame_Simulated": {
  "type": "boolean"
 },
 "lastUpdateVelocity": {
  "title": "Vector",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "strafeSpeedMapCurve": {
  "type": "object",
  "title": "/Script/Engine.CurveFloat",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "gait": {
  "type": "string",
  "title": "E_Gait",
  "enum": [
   "Walk",
   "Run",
   "Sprint"
  ]
 },
 "walkSpeeds": {
  "title": "Vector",
  "description": "X = Forward Speed, Y = Strafe Speed, Z = Backwards Speed",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "runSpeeds": {
  "title": "Vector",
  "description": "X = Forward Speed, Y = Strafe Speed, Z = Backwards Speed",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "sprintSpeeds": {
  "title": "Vector",
  "description": "X = Forward Speed, Y = Strafe Speed, Z = Backwards Speed",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "crouchSpeeds": {
  "title": "Vector",
  "description": "X = Forward Speed, Y = Strafe Speed, Z = Backwards Speed",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "justLanded": {
  "type": "boolean"
 },
 "landVelocity": {
  "title": "Vector",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   },
   "z": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y",
   "z"
  ]
 },
 "usingAttributeBasedRootMotion": {
  "type": "boolean"
 },
 "characterInputState": {
  "title": "CharacterInputState",
  "type": "object",
  "properties": {
   "wantsToSprint": {
    "type": "boolean"
   },
   "wantsToWalk": {
    "type": "boolean"
   },
   "wantsToStrafe": {
    "type": "boolean"
   },
   "wantsToAim": {
    "type": "boolean"
   }
  },
  "required": [
   "wantsToSprint",
   "wantsToWalk",
   "wantsToStrafe",
   "wantsToAim"
  ]
 },
 "motionWarping": {
  "type": "object",
  "title": "/Script/MotionWarping.MotionWarpingComponent",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "charOwner": {
  "type": "object",
  "title": "/Script/Engine.Character",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "movementStickMode": {
  "type": "string",
  "title": "E_AnalogStickBehavior",
  "enum": [
   "Fixed Speed - Single Gait",
   "Fixed Speed - Walk / Run",
   "Variable Speed - Single Gait",
   "Variable Speed - Walk / Run"
  ]
 },
 "analogWalk/RunThreshold": {
  "type": "number"
 },
 "foleyAudioBank": {
  "type": "object",
  "title": "/Game/FullSample/GASP/Audio/Foley/DABP_FoleyAudioBank.DABP_FoleyAudioBank_C",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "mesh": {
  "type": "object",
  "title": "/Script/Engine.SkeletalMeshComponent",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "capsuleComponent": {
  "type": "object",
  "title": "/Script/Engine.CapsuleComponent",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "inputVector": {
  "title": "Vector2D",
  "type": "object",
  "properties": {
   "x": {
    "type": "number"
   },
   "y": {
    "type": "number"
   }
  },
  "required": [
   "x",
   "y"
  ]
 },
 "draw Debug ": {
  "type": "integer"
 },
 "debug Duration": {
  "type": "number"
 },
 "tryVaultEverything": {
  "type": "boolean"
 },
 "aCF_VaultComponent_BP": {
  "type": "object",
  "title": "/AscentCombatFramework/Blueprints/Components/ACFVaultComponentBP.ACFVaultComponentBP_C",
  "description": "Represents a reference to a UObject or UClass.",
  "properties": {
   "refPath": {
    "type": "string",
    "description": "The reference stored as a soft path string."
   }
  },
  "required": [
   "refPath"
  ]
 },
 "skipBack": {
  "type": "boolean"
 },
 "showDebug": {
  "type": "boolean"
 },
 "traversalHeightTreshaold": {
  "type": "number"
 },
 "primaryComponentTick": {
  "title": "ActorComponentTickFunction",
  "description": "Main tick function for the Component",
  "type": "object",
  "properties": {
   "tickGroup": {
    "type": "string",
    "title": "ETickingGroup",
    "enum": [
     "TG_PrePhysics",
     "TG_StartPhysics",
     "TG_DuringPhysics",
     "TG_EndPhysics",
     "TG_PostPhysics",
     "TG_PostUpdateWork",
     "TG_LastDemotable",
     "TG_NewlySpawned"
    ],
    "description": "Defines the first tick group where this function can be executed.\nThese groups determine the relative order of when objects tick during a frame update.\nIf this function has prerequisites, execution may be delayed to a later group."
   },
   "endTickGroup": {
    "type": "string",
    "title": "ETickingGroup",
    "enum": [
     "TG_PrePhysics",
     "TG_StartPhysics",
     "TG_DuringPhysics",
     "TG_EndPhysics",
     "TG_PostPhysics",
     "TG_PostUpdateWork",
     "TG_LastDemotable",
     "TG_NewlySpawned"
    ],
    "description": "Defines the tick group that this tick function must finish within.\nNormal synchronous ticks do not need to set this manually.\nThe game thread will stall at the end of this group if the function (or a spawned task) is still in progress."
   },
   "bTickEvenWhenPaused": {
    "type": "boolean",
    "description": "Bool indicating that this function should execute even if the gameplay is paused. Pause ticks are very limited in capabilities."
   },
   "bStartWithTickEnabled": {
    "type": "boolean",
    "description": "If true, this tick function will start enabled, but can be disabled later on."
   },
   "bAllowTickOnDedicatedServer": {
    "type": "boolean",
    "description": "If we allow this tick to run on a dedicated server"
   },
   "tickInterval": {
    "type": "number",
    "description": "The time in seconds between executions of this tick function. If <= 0 then it will tick every frame."
   }
  },
  "required": [
   "tickGroup",
   "endTickGroup",
   "bTickEvenWhenPaused",
   "bStartWithTickEnabled",
   "bAllowTickOnDedicatedServer",
   "tickInterval"
  ]
 },
 "componentTags": {
  "type": "array",
  "items": {
   "type": "string"
  },
  "description": "Array of tags that can be used for grouping and categorizing. Can also be accessed from scripting."
 },
 "assetUserData": {
  "type": "array",
  "items": {
   "type": "object",
   "title": "/Script/Engine.AssetUserData",
   "properties": {
    "refPath": {
     "type": "string",
     "description": "The reference stored as a soft path string."
    }
   },
   "required": [
    "refPath"
   ]
  },
  "description": "Array of user data stored with the component"
 },
 "assetUserDataEditorOnly": {
  "type": "array",
  "items": {
   "type": "object",
   "title": "/Script/Engine.AssetUserData",
   "properties": {
    "refPath": {
     "type": "string",
     "description": "The reference stored as a soft path string."
    }
   },
   "required": [
    "refPath"
   ]
  },
  "description": "Array of user data stored with the component"
 },
 "bReplicateUsingRegisteredSubObjectList": {
  "type": "boolean",
  "description": "When true the replication system will only replicate the registered subobjects list\nWhen false the replication system will instead call the virtual ReplicateSubObjects() function where the subobjects need to be manually replicated."
 },
 "bReplicates": {
  "type": "boolean",
  "description": "Is this component currently replicating? Should the network code consider it for replication? Owning Actor must be replicating first!"
 },
 "bAutoActivate": {
  "type": "boolean",
  "description": "Whether the component is activated at creation or must be explicitly activated."
 },
 "bEditableWhenInherited": {
  "type": "boolean",
  "description": "True if this component can be modified when it was inherited from a parent actor class"
 },
 "bCanEverAffectNavigation": {
  "type": "boolean",
  "description": "Whether this component can potentially influence navigation"
 },
 "bIsEditorOnly": {
  "type": "boolean",
  "description": "If true, the component will be excluded from non-editor builds"
 },
 "onComponentActivated": {},
 "onComponentDeactivated": {}
}
```

## 资产注册表 Tags

- ClassFlags: 14944260
- BlueprintType: BPTYPE_Normal
- IsDataOnly: False
- NativeParentClass: /Script/Engine.ActorComponent

说明: `primaryComponentTick`、`bReplicates`、`bAutoActivate` 等组件默认设置见上方 CDO JSON。