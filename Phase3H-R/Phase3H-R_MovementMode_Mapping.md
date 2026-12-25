# Phase3H-R — MovementMode 枚举语义映射

- 日期：2026-12-25
- 来源：Editor Python 读取官方 ABP CDO `MovementMode` 得到 `E_MovementMode` 成员；读取 Plugin Source `EHyperMMMovementMode` 定义（只读，未改 C++）。
- 结论：**Hyper 只有 ON_GROUND/IN_AIR 可直接一对一；SLIDING/TRAVERSING/RAGDOLL/FLYING 没有 Hyper 枚举对应，必须用额外 Blueprint 状态/组合条件表达，不可映射成同一个 Hyper 值。** 本阶段没有创建候选 ABP，因此未落地任何映射代码/变量。

## 1. 官方枚举真实值（E_MovementMode）

| 官方枚举成员（Python member） | 数值 | 语义 |
|---|---:|---|
| ON_GROUND | 0 | 地面移动（走路/跑步等 CMC 地面） |
| IN_AIR | 1 | 空中/下落 |
| SLIDING | 2 | 滑铲/滑行 |
| TRAVERSING | 3 | 穿越（Traversal） |
| RAGDOLL | 4 | 布娃娃 |
| FLYING | 5 | 飞行 |

## 2. Hyper 枚举真实值（EHyperMMMovementMode，C++ 定义）

```
enum class EHyperMMMovementMode : uint8
{
  OnGround, // 0
  InAir,    // 1
  None      // 2
};
```

当前 C++ `Update_States`：`MovementComp->IsFalling()`→`InAir`；否则 `IsMovingOnGround()`→`OnGround`；否则→`None`。不能修改父类。

## 3. 语义映射表

| 官方状态 | 当前 Hyper 值/条件 | 直接映射 | 建议 Blueprint 等价表达 | 注意 |
|---|---|---|---|---|
| ON_GROUND (0) | `OnGround` (0) | **可以** | `GASPMovementMode = ON_GROUND` 当 `MovementMode==OnGround` | 1:1 |
| IN_AIR (1) | `InAir` (1) | **可以** | `IN_AIR` 当 `MovementMode==InAir` | 1:1；Jump/Fall 同属；更细分需其它条件 |
| SLIDING (2) | 无对应值 | **不可以** | 需额外 Blueprint 状态（如 `bIsSliding` + CMC 实际状态），显示为 SLIDING | 不得映射成 OnGround/InAir 冒充；当前无独立滑动数据 |
| TRAVERSING (3) | 无对应值 | **不可以** | 额外 `bIsTraversing` 从 ACF/Character 状态判断 | 需接口/数据源未确认；当前无 |
| RAGDOLL (4) | 无对应值 | **不可以** | 额外 `bIsRagdoll` 从 Character ragdoll/movement mode 得到 | 需接口未确认；当前无 |
| FLYING (5) | 无对应值 | **不可以** | 额外 `bIsFlying` / `MovementComp->IsFlying()` 等 Blueprint 可读接口 | 当前 CMC 定义无 flying；不可假定 |
| Hyper `None` (2) | 没有官方等价单一枚举值 | **不可以直接映射** | 用组合条件：例如 `if MovementMode==OnGround → ON_GROUND elif ==InAir → IN_AIR else → 不写 GASPMovementMode，或仅设无有效 Ground/Air 适配标志` | 不能将 None 直接写成 ON_GROUND/IN_AIR/SLIDING；官方无 None 枚举成员 |

## 4. 关键错误和不可接受做法

- 不可用 `NewEnumerator4` / `NewEnumerator5` 数字直接写作 `EHyperMMMovementMode` 值；官方值 4/5 分别是 RAGDOLL/FLYING，而 Hyper enum 没有这两项；Phase3H 的 `pin-value-rejected` 已证实。
- 不可把 SLIDING/TRAVERSING/RAGDOLL/FLYING 任意映射为 OnGround 或 InAir 以「通过编译」。
- 不可修改 C++ enum 或父类；映射必须是在 Blueprint 使用**独立适配变量**（如保留官方类型的 `GASPMovementMode` 或布尔标志）+ 条件表达式；官方完整 StateMachine 的 Transition 条件要在映射后再恢复。
- 当前 Phase3G 的 4 节点图中 `MovementMode` 仍直接用于根 Dense Chooser（HYPER OnGround/InAir 值域）；该已验证路径不得破坏。官方状态机要用独立映射状态，不能覆盖 Hyper 原字段。

## 5. 当前实现状态

- 枚举对照/语义分析：**完成（本报告）**。
- 适配变量/条件在候选 ABP 中的实际创建：**未实现**（本轮未通过接口/实现提取阶段，不创建假映射）。
- 候选编译/PIE：**未执行**。
- 后续若要完成：先在 Blueprint 建适配变量/函数（含 SLIDING/TRAVERSING/RAGDOLL/FLYING 所需真实数据源检查），再将官方 StateMachine 的官方枚举条件改为映射后的等效条件；不得动 C++/Skeleton/Mesh。
