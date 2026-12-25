# Phase3H-4C — Locomotion Transition / 滑步诊断

- 状态：**UNRESOLVED（未完成根因确认与修复）**。未改任何速度/加速度/减速度/播放速率/PSD。
- 已用现有 4B 自动输入基线样本（`Evidence/Locomotion_Samples.json`）：W 时 Handled74、maxSpeed350，选择 Walk_Starts/Run_Starts 并到 Run_Loops；W释放 T15 maxSpeed350→低/0并回到 Idle/Stop；Sprint W+Shift maxSpeed550 进入 Sprint_Loops。这些只能说明 Start/Stop 数据库曾被选择，不能证明无滑步。
- CMC 当前实际值：MaxWalkSpeed=600, MaxAcceleration=2048, BrakingDecelerationWalking=2048；这些未改。没有采集 RootMotion/RootBone 位移、动画 Root 位移与 Capsule 位移逐帧差、Trajectory FuturePosition 或过渡动画中断时刻数据，因此无法区分 A-G（CMC/轨迹/StartStop 选择/MM 过早切换/RootBone/缺过渡）根因。
- 本轮不降低速度、不改 CMC 减速度或动画速率；未新增过渡控制（当前正式 ABP 仍是 Phase3G 最小图，无官方 StateMachine/BlendStack/Inertialization）。
- 下一步见 Implementation Report；需要在修复 Rotation/Strafe 后补逐帧起停采样并最小修改。
