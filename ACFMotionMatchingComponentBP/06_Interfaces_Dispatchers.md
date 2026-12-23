# 06 — Interfaces & Event Dispatchers

## Event Dispatchers

`list_event_dispatchers` 返回空 → **本 Blueprint 未定义任何事件分发器**。

## 调用的接口

### BPI_InteractionTransform (/Game/FullSample/GASP/Blueprints/Data/BPI_InteractionTransform)

- 接口函数: `SetInteractionTransform`, `GetInteractionTransform`(来自 `list_functions`)。
- 用法(见 `Graphs/TryTraversalAction.json`):
  - `K2Node_DynamicCast_0` = `CastToBPI_InteractionTransform`(对象: AnimInstance,即运动匹配动画蓝图)。
  - `K2Node_CallFunction_24` = 接口消息 `SetInteractionTransform`,传入 `MakeTransform(FrontLedgeLocation, MakeRotFromZ(FrontLedgeNormal))`。
- 依赖列表中亦包含该接口资产。

## 本类实现的接口

**MCP 限制**: `ObjectTools.get_properties(GeneratedClass, [Interfaces/ImplementedInterfaces])` 对 BlueprintGeneratedClass 失败,MCP 未提供读取已实现接口列表的工具。

已观察到的相关事实:

- `list_functions`/`list_events` 的 `bIsImplemented` 标志全部为 true(表示每个函数/事件都有实现图),不能据此判断实现了哪些接口。
- `Traversal_Server`(自定义事件)+ `Traversal_ServerImplementation`(函数图)是 Server RPC 的标准实现模式,说明存在带 `Reliable Server` 请求的成员;同类模式见 `UpdateInputState_Server`。
- 组件绑定了角色的 `Landed`/`Jumped`/`OnCharacterMovementUpdated`/`OnWalkingOffLedge` 委托(EventGraph BeginPlay 中 BindEvent/CreateEvent)。

**补足方案**: 在 UE 编辑器中执行 Python:`import unreal; bp = unreal.load_object(None, "<path>.ACFMotionMatchingComponentBP"); print([i.get_name() for i in bp.implemented_interfaces])` 或经 C++ Editor Utility 读取 `UBlueprint::ImplementedInterfaces`。