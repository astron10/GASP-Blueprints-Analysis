# Phase3H-4B — Build & Runtime Test Report

- **Build**：最终 UBT `ProjectAEditor Win64 Development` → **UBT_EXIT=0，Result: Succeeded**（`Evidence/Build_Log.txt`）。失败尝试日志保留 `Build_Log_Attempt1_Failed.txt` (FObjectFinder/TObjectPtr C2664)、`Build_Log_Attempt2_Failed.txt` (LoadObject incomplete type C2027)；后续通过修改代码解决。UHT 成功，新类 `/Script/HyperCharacterController.HyperUEFNPlayerController` 可加载，已赋给测试 GM（compile/save 确认）；正式 ABP 仍父类 UHyperMotionMatchingAnimInstance；ACF CMC 唯一、无 Mover。
- **测试方式区分**：全部 PIE 验证为 **MCP InputToolset.ApplyInput 自动注入到 PIE 本地玩家的真实 Enhanced Input 输入栈**（按键/IA 事件；handledTicks>0、mappedTo=新IA、bHasHandler=true）。这不是 `AddMovementInput` 自动脚本，也不是人工物理键盘鼠标；没有人工真实键鼠 PASS 证据。CUA 系统输入不可用。
- 最终 PIE：`L_HyperUEFN_CMC_Test`、GM `GM_HyperUEFN_Player_Test`；PC=`HyperUEFNPlayerController`、pawn=`BP_HyperUEFN_PlayerCharacter_C`、AnimClass=`ABP_HyperUEFN_Player_C`。原始 observer `Evidence/InputState_Runtime.json`，测试摘要 `Evidence/Real_Keyboard_Mouse_Test.json`（22 test records）。

| 测试 | 结果（自动注入） |
|---|---|
| T01 W | handled74；maxSpeed350；Move input active；DB Run/Walk_Starts 等 | PASS（自动） |
| T02 S / T03 A / D | 各自 handled 48–69；速度到350、方向输入朝量变化 | PASS（自动） |
| T04 W+A / W+D | handled55/56；maxSpeed350；输入均激活 | PASS（自动） |
| T05 Look X | handled8；ControlYaw 150→350；look_active/input_look_active true；actor/orientation not overwritten | PASS（自动IA注入） |
| T06 Look Y | handled8；ControlPitch 45→70，钳制70； | PASS（自动IA注入） |
| T07 旋转后W | ControlYaw 保持350；W 沿 ControlYaw 前方移动；maxSpeed350； | PASS（自动） |
| T08 W+LeftShift | handled80；maxSpeed550；Gait SPRINT、PSD_Sprint_Loops、sprint_held/input_sprint_held true | PASS（自动） |
| T09 Sprint 释放 | 见 Real test：释放后输入状态回落（采样窗口包含按住期；最终 sprint_held 需看最后样本） | PARTIALLY VERIFIED |
| T10 CapsLock toggle | T10b W: maxSpeed180、Gait WALK、input_walk_toggled true、Walk_Starts；T10d restore: maxSpeed350、RUN/Starts；toggle 事件 handled1 | PASS（自动） |
| T11/T12 Ctrl Crouch | handled2（mappedTo IA_Crouch），但 observer 未见 bCrouchHeld=true、crouched=false；释放也未验证到 uncrouch | **FAIL/PARTIAL**（未成功） |
| T13 Space Jump | handled2；falling_any=true；PSD_Jumps / Stand_Idle_Lands_Light；jump_held/input_jump_held true | PASS（自动） |
| T14 连续 Jump×2 | 两次 handled2、均 falling_any=true、选中 Jumps/Land；无残留崩溃 | PASS（自动，输入状态在释放后查看 JSON） |
| T15 W释放减速 | max350→最终速度低/0；Idle/Stop 数据库出现 | PASS（自动） |
| T16 同时 W+Look | handled50；ControlYaw 40→355；同时输入move/look active； | PASS（自动） |
| T17 移动中旋转 | T16 体现 move+look 同时；相机/角色未意外锁定； | PARTIAL（自动） |

- **MotionMatching 回归**：自动输入序列全程出现 PSD_Dense_Stand_Idles、Walk_Starts/Walk_Stops、Run_Starts/Run_Loops/Run_Stops、Sprint_Loops、Jumps、Stand_Idle_Lands_Light；Trajectory 在采样中始终 46 点；未见 Chooser error；OrientationIntent 在观测量中为 Actor Rotation；ControlRotation 由 Look 变化但未覆盖 OrientationIntent。完整数值见 `Real_Keyboard_Mouse_Test.json`/`MotionMatching_Regression.json`。
- **未解决/失败**：Crouch 未成功（可能 Character bCanCrouch=false/输入 event 未达 Started；仅观察到 handled=2 不够）；没有人工物理键鼠测试；T09 释放恢复需要进一步精确采样；自动注入 Loop 第一次下探未逐项记录全部 handletick，但对关键项有记录。整体不能判 PASS。
