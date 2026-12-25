# Phase3H-4A — Build & Limited Runtime Test Report

## Build

- 命令：`Engine\Build\BatchFiles\Build.bat ProjectAEditor Win64 Development -Project=...ProjectA.uproject -WaitMutex -FromMsBuild`（关闭编辑器后运行）。
- 结果：**UBT_EXIT=0；Result: Succeeded**；787 actions；`Total time in Unreal Build Accelerator local executor: 612.57 seconds`。日志 `Evidence/Build_Log.txt`。无新增编译错误/链接错误；UHT 生成成功。
- 未新增蓝图/资产改动来“帮助编译”；仅改 2 个C++文件。

## 有限自动 PIE（不是真实键鼠）

- 重建后以 `-unattended` 启动编辑器（pid 30848），加载现有 `L_HyperUEFN_CMC_Test` + `GM_HyperUEFN_Player_Test`，官方角色 `BP_HyperUEFN_PlayerCharacter_C`；自动 AddMovementInput + SetWantsWalk/Sprint；脚本 `_analysis/phase3h4a_pie_acf.py`；Evidence `Evidence/phase3h4a_acf_pie.json` 214 samples error=None。
- 采样结果：Idle 9/9 `PSD_Dense_Stand_Idles`/`M_Neutral_Stand_Idle_Loop`；Walk：Starts 19→Loops 7（1 个切换帧 Idle）；Run 29/29 Run_Loops（Transition_Walk_to_Run）；Sprint Starts 18→Loops 11；Sprint off 17 Run_Loops；Stop 20 Run_Stops（1 Run_Loop）；Jump 12 Jumps→5 Idle_Lands_Light（CMC falling 依之前 PIE/本次 z 动作可读 JSON）；Land 13 Idle_Lands_Light→6 Stand_Idles；Direction 阶段 Reface/SpinTransition/Run_Loop_RL；Trajectory **214/214 = 46 samples**。
- Rotation runtime：Direction 阶段 Actor yaw -141.5…143.0、OrientationIntent 同值逐个变化、TargetRotation 与 OrientationIntent 同值（非SM）；AimingRotation=0、ControlRotation=0（原生 PlayerController、无鼠标输入），两者与 OrientationIntent 已分离；GroundNormal=(0,0,1) 所有 ground 采样。Turn 阶段仍 Idle_Loop（ControlRotation 未恢复）；本阶段不要求 TurnInPlace/Traversal/AnimNotify，未虚报 PIE 通过这些。
- 未发现因本次 C++ 修改导致的新崩溃；未测试真实键鼠/视觉。
- 结论：编译成功；有限自动 PIE 通过；不能将自动输入视为 Phase3D 真实键鼠通过。
