# Phase3H-4C — Implementation Report

- 日期：2026-12-26；最终状态：**PARTIAL（仅完成配置审计与根因定位；未实施任何修复）**。没有用未经验证的参数调整/伪造结果。所有资产与源码本轮未改。
- 已实际读出的配置（transient spawn CDO 实例，仅审计后销毁）：
  - `SpringArm`: TargetArmLength=300；SocketOffset=(0,50,100)；TargetOffset=(0,0,0)；bUsePawnControlRotation=true；bInheritPitch/Yaw/Roll=true；bDoCollisionTest=true；EnableCameraLag=true；CameraLagSpeed=10。
  - `Camera`: bUsePawnControlRotation=false；FOV=90；RelativeRotation Pitch=-10、Yaw=0、Roll=0；RelativeLocation=(0,0,0)。
  - Character `bUseControllerRotationYaw/Pitch/Roll=false`；CMC `bOrientRotationToMovement=false`；`bUseControllerDesiredRotation=false`；RotationRate Yaw=360；MaxWalkSpeed=600；MaxAcceleration=2048；BrakingDecelerationWalking=2048。
  - 4B Crouch 未成功，可能为 Character bCanCrouch 默认 false；本轮未读取到可以证实的属性（CDO get_editor_property('can_crouch') 抛错），不能确定。
- 已定位根因（VERIFIED config）：Current `bOrientRotationToMovement=false` 且 Character controller-rotation three flags=false，因此默认 ACF 角色既不会随移动方向转动也不会跟 ControlRotation；4B Strafe/strafe 实现前提根本未配置 RotationMode。另 SpringArm 已启用 PawnControlRotation 且 Camera 不重复控制，Camera 继承三项 true，可能放大 pitch；本轮没有证实鼠标倒转/镜头向地面的具体原因。
- 未做：RotationMode 接口/切换、OrientToMovement/Strafe 配置修正、MovementDirection 8-way/Bias、StrafeOffset 查找、起步/停止滑步根因或修复、任何 C++/资产修改、编译/新 PIE。因此 A–D1/D2/D3/D4 全部未通过，只能 PARTIAL/UNRESOLVED。
- 下一步最小工作（未执行）：先修 RotationMode（CMC bOrientRotationToMovement 或明确接口）、复核 Camera pitch/sign/灵敏度；读取实际 ACF Character bCanCrouch；用 4B/本地证据实现 MovementDirection 8向与稳定 Bias；采集起步/停止的 CMC Acceleration/速度/Trajectory/DB/Anim/PlayRate 后再决定对过渡逻辑修改。不要改最大速度/减速度/PDB。
