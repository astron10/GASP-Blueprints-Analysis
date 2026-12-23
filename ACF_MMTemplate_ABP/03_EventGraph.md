# 03 — EventGraph

- 文件: `Graphs/EventGraph.json` | 节点: 34 | 连接: 33
- Composite 子图: `Graphs/EventGraph.K2Node_Composite_0.SM Transition Debug Events.json`(50 节点;DSL 构建器报错,节点/Pin/连接数据完整)

## 事件入口

| 节点 | 类型 | 参数 |
|---|---|---|
| K2Node_Event_0 | EventBlueprintUpdateAnimation | `DeltaTimeX`:Float (single-precision) |
| K2Node_Event_1 | EventBlueprintInitializeAnimation | (无) |
| K2Node_Event_3 | EventBlueprintPostEvaluateAnimation | (无) |
| K2Node_CustomEvent_0 | Custom|OnRidingStateChanged | `bIsRiding`:Boolean |

## EventGraph DSL

```lisp
(event EventBlueprintInitializeAnimation
  (bind _characterowner (Variables|ACF|GetCharacterOwner))
  (bind _returnvalue (Actor|GetComponentByClass _characterowner "/Script/MountSystem.ACFRiderComponent"))
  (|Parent:BlueprintInitializeAnimation)
  (EventGraph|SetReferences)
  (Utilities|FlowControl|DelayUntilNextTick)
  (Utilities|IsValid _characterowner
    (:"Is Valid"
      (Utilities|IsValid _returnvalue
        (:"Is Valid"
          (bind _output_get (Variables|Default|SetRidingComp _returnvalue))
          (EventDispatchers|BindEventtoOnRidingStateChanged _output_get (AddEvent|Custom|OnRidingStateChanged)))))))

(event Custom|OnRidingStateChanged (bIsRiding)
  (bind _output_get (Variables|ACF|SetRiding bIsRiding))
  (ACF|SetEnableFootIK (not _output_get))
  (if _output_get
    (ACF|SetRidingLayer (ACF|Rider|GetMountTypeTag (Variables|Default|GetRidingComp)))))

(event EventBlueprintUpdateAnimation (DeltaTimeX)
  (Utilities|IsValid (Variables|References|GetMotionComp)
    (:"Is Not Valid"
      (EventGraph|SetReferences))))

(event EventBlueprintPostEvaluateAnimation)

```

## 复合子图: SM Transition Debug Events(状态机调试事件)

- 节点 50 个;内容 = 各转换 notify(AnimNotify_Transition: …)→ PrintString 调试输出(FiB 交叉印证:12 个 PrintString + 转换通知名)。
- 该图 DSL 构建失败(`read_graph_dsl` 内部 traceback),节点/Pin/连接完整保存在 JSON。
