# Phase3H-4B — Input Architecture Audit

- 日期：2026-12-26。审计结论：原工程只有官方 GASP 输入资产 `/Game/Input`（28项：含 IA_Move/Look/Jump/Sprint/Crouch/Walk 与 IMC_Sandbox），`/Game/HyperAnimation/Input` 初始为空。测试 GM `GM_HyperUEFN_Player_Test` 原 DefaultPawn=`BP_HyperUEFN_PlayerCharacter_C`、PlayerControllerClass=`/Script/Engine.PlayerController`。已将 PC 指到新 C++ `AHyperUEFNPlayerController`（GM CDO 设置并保存）。
- 角色父类链：`BP_HyperUEFN_PlayerCharacter_C → ACFPlayerCharacterBP_C → ... ACF/HyperCharacter`；**未改**。ACF CMC 是唯一 CharacterMovementComponent（HyperCharacterMovementComponent），仍由 ACF 驱动。
- 输入绑定入口：新 C++ PC `SetupInputComponent` 中显式创建/使用 `UEnhancedInputComponent`；PlayerTick 在未完成时重试，成功日志 `HyperInput: Enhanced Input bound move=1 look=1 jump=1 sprint=1 crouch=1 walk=1`。原角色/ACF 的旧 input 绑定未替换或新增；未重新展开 Blueprint 图。
- 相机：角色继承 `SpringArm` 与 `Camera`（Phase3B/3C 组件证据）；新 PC 通过 `AddYawInput/AddPitchInput` 写 ControlRotation，Pitch clamp [-70,70]；不改角色 Actor Rotation/OrientationIntent。
- 移动接口：W/S/A/D 来自 IMC 的 IA_Move Axis2D（保留官方 modifiers：W SwizzleAxis，S Swizzle+Negate，A Negate，D 无）；`AddMovementInput` 使用 Controller Yaw 对齐的 forward/right，对角方向按向量和；不另建速度状态机。
- Gait：`HyperMotionMatchingComponent.Sprint(bool)`、`SetWantsWalk(bool)`（现有 ACF/Hyper 接口，未改 Component）；Crouch 用 ACharacter::Crouch/UnCrouch；Jump 用 ACharacter::Jump/StopJumping。
- 原工程 `.uproject` 插件列表未含 GASP Mover/NetworkPrediction；EnhancedInput 已作为模块依赖存在于 HyperCharacterController.Build.cs（未改 Build.cs）。MCP 发现 InputToolset.InputToolset.ApplyInput/IsInputApplied 可用于 PIE 自动化输入事件注入；本阶段没有人工物理键鼠（CUA systemInput 非本阶段可用），以下真实键鼠 test 均为自动化注入，非人工。
