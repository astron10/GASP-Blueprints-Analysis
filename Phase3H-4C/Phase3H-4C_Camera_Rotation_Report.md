# Phase3H-4C — Camera / Rotation Report

## 实际配置（VERIFIED from transient instance of BP_HyperUEFN_PlayerCharacter_C）

- SpringArm：AttachParent/Capsule parent（由组件结构继承；值如下）TargetArmLength=300，SocketOffset X0 Y50 Z100，TargetOffset (0,0,0)，bUsePawnControlRotation=True，bInheritPitch/Yaw/Roll 全 True，bDoCollisionTest=True，EnableCameraLag=True，CameraLagSpeed=10。
- Camera：bUsePawnControlRotation=False，FieldOfView=90，RelativeLocation(0,0,0)，RelativeRotation(Pitch=-10,Yaw=0,Roll=0)。Camera 挂在 SpringArm 下；只有 SpringArm 应用 ControlRotation，不存在 Camera 重复应用。
- Character：bUseControllerRotationYaw/Pitch/Roll 均 False。CMC：bOrientRotationToMovement=False，bUseControllerDesiredRotation=False，RotationRate Yaw=360。MaxWalkSpeed=600, MaxAcceleration=2048, BrakingDecelerationWalking=2048。

## 结论/状态

- **RotationMode 目前未真正配置成功**：OrientToMovement 需要 CMC bOrientRotationToMovement=true（或等价旋转驱动）；Strafe 需要角色跟 ControlRotation yaw 的既有策略。当前二者都没启用，这解释“角色不能正确跟随转向”（VERIFIED config, runtime未新测）。
- Camera 无重复旋转；SpringArm use-pawn=true，Camera false，继承三项 true，相对 Pitch -10 是固定第三人称俯角。鼠标方向问题可能由 ControlRotation Pitch 轴符号/灵敏度/SpringArm 继承共同造成；4B T05/T06 实测 ControlYaw 150→350，Pitch 45→70(clamp)，但未能证明异常“转头向地面”根因（UNRESOLVED）。本轮没有改 Look 符号或灵敏度。
- 4A OrientationIntent=actor rotation、AimingRotation=ControlRotation（本地）语义保持不变；本轮未修改。
- 未实施：OrientToMovement/Strafe 切换接口、pitch sensitivity 可配置参数、Camera 回归测试。未改 C++。
