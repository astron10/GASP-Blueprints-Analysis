# 10 — Traversal ↔ AnimBP 集成(与 ACFMotionMatchingComponentBP 的数据交互)

## 1. BPI_InteractionTransform 的实现(实际节点,非名称推测)

| 接口函数 | 图 | 实现 |
|---|---|---|
| `SetInteractionTransform` | `Graphs/SetInteractionTransform.json`(2 节点) | `(fn SetInteractionTransform (InteractionTransform) (SetInteractionTransform 变量写入))` — Component 调用后写入 `Interaction Transform` 变量 |
| `GetInteractionTransform` | `Graphs/GetInteractionTransform.json`(3 节点) | 返回该变量 |

调用链:组件 `TryTraversalAction` → `CastToBPI_InteractionTransform(AnimInstance)` → 消息 `SetInteractionTransform(MakeTransform(FrontLedgeLocation, MakeRotFromZ(FrontLedgeNormal)))` → 本 AnimBP `Interaction Transform` 变量。

## 2. 组件引用

- 变量 `Motion Comp`(motionComp),类型 `ACFMotionMatchingComponentBP_C`(FiB 类型索引 + CDO schema 双重证实)。
- `setReferences` 函数(8 节点,见 04 DSL)在初始化时缓存 Character/CharacterMovement/Motion Comp 等引用。

## 3. Traversal 播放与状态恢复(动画侧)

- `JustTraversed()`:`return !IsSlotActive("DefaultSlot") && GetCurveValue("MovingTraversal") > 0` — 遍历蒙太奇在 **DefaultSlot** 播放,动画曲线 `MovingTraversal` 标记遍历进行中;槽结束后曲线仍 >0 表示"刚完成遍历"。
- EventGraph/AnimGraph 中 Slot 节点:`Slot DefaultSlot`(AnimGraphNode_Slot_3)位于上半身支链,遍历蒙太奇经它播放;`JustLanded_Light/Heavy`、`PlayLand`、`PlayMovingLand` 处理落地。
- 变量 `Notify Transition Re- Transition` / `Notify Transition To Loop`:接收遍历相关 Notify 通知状态(状态机调试事件图 PrintString 输出对应 notifyName)。

## 4. Warp Targets(Motion Warping)

- 本 AnimBP **未直接使用** MotionWarping 节点;Front/Back Ledge 与 Back Floor 变换由组件侧 `UpdateWarpTargets` 写入角色 MotionWarpingComponent(见组件导出报告 08 §7)。
- AnimBP 侧的扭曲是 **AnimationWarpingRuntime**(OrientationWarping/Steering/FootPlacement,见 12)而非 MotionWarping。

## 5. Velocity / Movement Mode 交互

- `Update_EssentialValues`(46 节点)每帧从 Character/CharacterMovement 读取 MovementMode/Gait/Stance/Velocity/Acceleration/Transform 并写入 EssentialValues 类变量(线程安全)。
- `Update_Trajectory`(24 节点)维护 `Trj Past/Current/Future Velocity` — PoseSearch Trajectory 输入。
- `MovementMode` 变量(`E_MovementMode`)+ `SwitchonE_MovementMode` 节点驱动状态机切换(转换规则图引用,见 07)。