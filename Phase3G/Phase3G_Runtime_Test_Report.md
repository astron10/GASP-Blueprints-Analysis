# Phase3G — ACF Motion Matching 运行时测试报告

- 日期：2026-12-25
- 阶段判定：**Phase3G PASS（数据库选择/状态门控修复完成标准 1–12 均满足）**；TurnInPlace 主动子项 **NOT VERIFIED**（ControlRotation 接口缺口，见 §4）；不代表 Phase3C 完整官方 AnimGraph 或 Phase3D 真实键鼠完成。
- 环境：ProjectA UE5.9、`-unattended`、Editor PIE；脚本 `_analysis/phase3g_pie_acf.py`；最终日志 `_analysis/phase3g_projecta_unattended.log`（重启动后 `phase3g_projecta_after_restart.log`）。
- 角色：`BP_HyperUEFN_PlayerCharacter_C`（父 ACFPlayerCharacterBP_C，单 Mesh/SKM_UEFN_Mannequin + 唯一 HyperCharacterMovementComponent + HyperMotionMatchingComponent）。
- AnimBP：`ABP_HyperUEFN_Player_C`（父 `HyperMotionMatchingAnimInstance`，target SK_UEFN_Mannequin 91骨）。
- 地图/GM：`L_HyperUEFN_CMC_Test`（本轮清空主走廊几何）、`GM_HyperUEFN_Player_Test`（暂用原生 PlayerController）；没有改全局 GameMode。
- 输入方式：**自动 `AddMovementInput` + `SetWantsWalk`/`Sprint`**，仅验证状态/数据/动画逻辑，**不是真实键鼠、不是 Enhanced Input**；本阶段没有视觉/录屏验收。

## 1. 最终干净 PIE 数据

- 最终样本：**220 个**，error=None，10 个阶段全部完成（`Evidence/Phase3G_phase3g_acf_pie_final.json` / `phase3g_acf_pie_summary_final.out` / `Phase3G_ACF_PIE_Final.log.txt`）。
- 最终运行的测试地图已清理：Ramp→y1500，Platform→y2000，FallPlatform→y-2000；PlayerStart 恢复到 z=120；Idle 采样 z=90.1、全部 grounded。
- 最终日志：`LogChooser: Error` **0**；`no trajectory` **0**；所有采样 `traj_samples=46`；falling 共 12 采样（全部在 Jump 阶段，符合真实跳跃）。
- 不再用默认 18 PSD fallback：ABP CDO `fallback_databases=[]`、`dense_database_chooser=CHT_PoseSearchDatabases_Dense_HyperUEFN`；C++ Chooser 路径实际返回单库 PSD 到 MotionMatching。

| 阶段（时长） | 速度/地面/CMC | Gait (Anim / comp) | MovementState | 实际选中 DB（样本数） | 实际选中动画（样本数） | 结果 |
|---|---|---|---|---|---|---|
| Idle (2.0s) | max 0；z90.1；MOVE_WALKING；falling=false 9/9 | WALK / WALK | IDLE 9/9 | **PSD_Dense_Stand_Idles 9** | **M_Neutral_Stand_Idle_Loop 9** | PASS |
| Walk (4.5s) | max 180；z90.1；MOVE_WALKING；Grounded | WALK / WALK | MOVING 28 / IDLE 1（切换帧） | **Stand_Walk_Starts 21 → Stand_Walk_Loops 7**；Stand_Idles 1（切换帧） | **M_Neutral_Walk_Start_F_Rfoot 21 → M_Neutral_Walk_Loop_F 7**；Stand_Idle_Loop 1 | PASS：Start→Loop；无 Land |
| Run (4.5s) | max 350；z90.1；MOVE_WALKING；Grounded | RUN / RUN 29 | MOVING 29 | **PSD_Dense_Stand_Run_Loops 29** | **M_Neutral_Transition_Walk_to_Run_Lfoot 29**（同库内过渡；未出现前轮的 Land_Walk/TurnInPlace） | PASS（数据库正确；Run 相位内仍为过渡动画，未稳定切 Run_Loop_F，留作 BlendStack/StateMachine 后续调优） |
| Sprint (4.5s) | max 550；z90.1；MOVE_WALKING；falling=false 29；**无平台坠落** | SPRINT 28 / RUN 1（首帧）；comp SPRINT 29 | MOVING 29 | **Stand_Sprint_Starts 17 → Stand_Sprint_Loops 11**；Run_Loops 1（首帧切换） | **M_Neutral_Sprint_Reface_Start_F_R_180 17**；**M_Neutral_Transition_Run_to_Sprint_Lfoot/Rfoot 11**；Transition_Walk_to_Run_Lfoot 1 | PASS：无 Land/Jumps 库污染；Sprint Starts→Loops 过渡 |
| Sprint off (2.0s) | max 455；z90.1；Grounded | RUN 18 / SPRINT 2（过渡延迟）；comp RUN 18/SPRINT 2 | MOVING 20 | **Stand_Run_Loops 18**；Stand_Sprint_Loops 2 | M_Neutral_Run_Loop_F 18；Run_to_Sprint 过渡 2 | PASS（Gait 回 RUN，DB 回 Run_Loops） |
| Stop (2.5s) | speed→0（末段）；z90.1；MOVE_WALKING | WALK 18 / RUN 4（过渡）；ACF current IDLE 后期 | IDLE 21 / MOVING 1 | **Stand_Run_Stops 21**；Run_Loops 1（仍在减速） | **M_Neutral_Run_Stop_F_Lfoot 21**；M_Neutral_Run_Loop_F 1 | PASS：Stop_F→Idle，不再 TurnInPlace/Land_Walk |
| Jump (2.0s) | z 90.1→177.8→90.2；CMC MOVE_FALLING 12、falling=true 12；max speed 0 | WALK / WALK | MOVING 11 / IDLE 7（状态切换过渡） | **PSD_Dense_Jumps 12 → Stand_Idle_Lands_Light 5**；Run_Stops 1（起跳过渡） | **M_Neutral_Jump_F_Start_Stand_Rfoot 12**；**M_Neutral_Jump_F_Land_Stand_Light_Lfoot 5**；Run_Stop_F_Lfoot 1 | PASS：Jump Start → 实际 Fall → Land；Fall 数据 12 采样，无 Idle/Walk DB 占位 |
| Land (2.5s) | z90.1；MOVE_WALKING；falling=false 21/21 | WALK / WALK；ACF current IDLE 21/21 | IDLE 21/21 | **Stand_Idle_Lands_Light 15 → Stand_Idles 6** | **M_Neutral_Jump_F_Land_Stand_Light_Lfoot 15 → M_Neutral_Stand_Idle_Loop 6** | PASS：Land→Idle |
| Turn In Place (2.5s) | speed 0；z90.1；IDLE 20/20 | WALK / WALK | IDLE 20/20 | PSD_Dense_Stand_Idles 20 | M_Neutral_Stand_Idle_Loop 20 | **NOT VERIFIED**：control_yaw=0 全 20，actor_yaw=0；PC set_control_rotation 没有进入 anim.ControlRotation，TurnInPlace 未触发（见 §4） |
| Direction（沿 actor right 自动输入 3s） | max 350；x 5444.8–5558.1；y -59.9–47.7；z90.1；Grounded | WALK 10 / RUN 13（ACF state 过渡）；comp WALK10/RUN13 | MOVING 22 / IDLE 1 | **Stand_Walk_Starts 9；Stand_Run_Starts 2；Stand_Run_Loops 3；Stand_Run_SpinTransition 8；Stand_Idles 1** | **M_Neutral_Walk_Reface_Start_F_R_090 9；M_Neutral_Run_Reface_Start_F_R_090/R_180 10；M_Neutral_Run_SpinTransition 8；M_Neutral_Run_Loop_RL 2；M_Neutral_Run_Shuffle_RR_to_RL_Lfoot 1；Run_Starts 1；Idle_Loop 1** | PASS（方向请求→官方 Reface/SpinTransition/Run_Loop_RL；无 Land/Run错库误选） |

- 所有阶段均有 Anim `MovementMode` 字段（如地面 `ON_GROUND`，Jump 时出现 InAir/Falling）——本表用 CMC 的 `MOVE_FALLING`/falling 实测；完整每样本字段在 Evidence JSON。
- ACF `get_acf_current_locomotion_state` 在 Walk=E_WALK、Run/Jog=E_JOG、Sprint=E_SPRINT、Stop/Land/Idle=E_IDLE（阶段内随 CMC 过渡有正常 lag）；`get_acf_target_locomotion_state` 多为 E_JOG（停止后仍目标 JOG 是 ACF 现有默认，非本阶段改）。
- 本阶段只使用 `HyperMotionMatchingComponent.GetGait()`/AnimInstance 的 Gait 状态作为 Chooser 的 `Gait` 输入；没有直接改 CMC 速度或写假 Gait 来人为驱动数据库。

## 2. Chooser Context / 日志验证

- 官方 `CHT_PoseSearchDatabases_Dense` 原资产未改（Context 仍为 `SandboxCharacter_CMC_ABP_C`）。
- 项目副本 `/Game/HyperAnimation/Animation/CHT_PoseSearchDatabases_Dense_HyperUEFN`：根 `FContextObjectTypeClass.Class` 已持久化为 `/Game/HyperAnimation/Animation/ABP_HyperUEFN_Player.ABP_HyperUEFN_Player_C`；重启后 `export_text` 回读确认；7 个嵌套 `context_data` 为空继承根。
- 最终 PIE 日志无 `LogChooser: Error`。此前直接使用官方原表时的类型错误日志和修复日志均保留在 `Evidence/Phase3G_Context_and_Actions.log.txt`。
- PIE 实际使用的 Chooser 路径可从 ABP CDO `dense_database_chooser` 回读得到（项目副本路径）；实际选择的 PSD/Anim 由 C++ PostSelection 回调记录在每个采样里。ABP `Update_MotionMatching` 已有 chooser 评估路径：本阶段没有新增 C++ 日志来打印每帧数据库列表，早期调试日志仅在每进程前 5 次显示 `databases=...`；最终数据库结果以 `CurrentSelectedDatabase` 与 PSD 调用证据为准。

## 3. Trajectory / Pose History / Motion Matching

- **Trajectory**：220/220 采样 `traj_samples=46` 非空；最终 PIE 日志 `no trajectory` 计数 0。
- **Pose History**：`PoseSearchHistoryCollector_0` tag=PoseHistory；CollectedBones=foot_r/foot_l/thigh_r/thigh_l/spine_05/pelvis、Curves=Phase、TransformTrajectory=`PropertyAccess|Trajectory`；与旧可用 ABP 对比属性一致（`Evidence/phase3c_compare_history.out` 在 Phase3C-3F docs）；本阶段未改它，最终 PIE 无相关警告。未独立读取内部 poseCount 次数；以实际正确选库+选动画作为功能证据。
- **Motion Matching 执行**：最终每个阶段都有实际 CurrentSelectedAnimation/CurrentSelectedDatabase 变化，且 Changed DB 与 Gait/State 一致；没有固定播放动画绕过 MM（没有对 AnimSequence 手动 Play 的改动）。
- PostSelection：`CurrentSelectedDatabase/Animation/Time/PlayRate` 持续被 C++ 写入（样本非空）；原 `Update_MotionMatching_PostSelection` 回调仍绑定。

## 4. TurnInPlace / ControlRotation 未验证

- 测试脚本在 turn 阶段执行 `pc.set_control_rotation(current+90°)`；但最终样本 turn 20/20 的 `anim.control_rotation` yaw=0.0、actor_yaw=0.0，动画仍 Idle_Loop/Stand_Idles。C++ `ControlRotation` 只有读取点（`PreviousDesiredControllerYaw = ControlRotation.Yaw`、`FromRotatorToAimOffset(ControlRotation)`、`TargetRotation=ControlRotation`），无 C++ 写入；官方 AnimBP 才有相应图更新，而当前最小 ABP 没接。
- 因而 `ShouldTurnInPlace()` 需要的 yaw 差/停止过渡条件未被激活。**TurnInPlace 子项未验证（NOT TESTED）**；它不是 Chooser 根四个输入的 issue。后续需要按官方 GASP AnimGraph 添加 ControlRotation 更新（优先 Blueprint/AnimGraph、不改 C++），或另做最小受控测试；不得通过改 Skeleton/Mesh/Retarget 或伪造 C++ 属性来宣称通过。
- 本阶段没有改 C++ 父类，也没有改 Skeleton/Mesh/动画；没有启用 Mover。
- 本阶段没有真实键鼠/Enhanced Input、没有视觉/录屏验收；这些仍属 Phase3D/3F 的未完成项，不在本 Phase3G PASS 声明中。

## 5. 附件

- `Evidence/Phase3G_phase3g_acf_pie_final.json`（220 样本原始字段）
- `Evidence/phase3g_acf_pie_summary_final.out`（阶段汇总）
- `Evidence/Phase3G_ACF_PIE_Final.log.txt`（最终 PIE 日志段，485 行）
- `Evidence/Phase3G_Context_and_Actions.log.txt`（Context retarget/save/map geometry 操作记录）
- `Evidence/phase3g_cht_dense_dump.txt` / `phase3g_cht_dense_bindings.txt` / `phase3g_cht_context_detail.txt`（官方 CHT 结构）
- `Evidence/phase3g_official_cmc_animgraph.dsl` / read（官方 AnimGraph）
- `Phase3G_Asset_Change_Log.csv`（资产变更/回滚/来源）

**最终：Phase3G 数据库选择/状态门控修复 PASS（12 条完成标准全部满足）；TurnInPlace 主动子项 NOT VERIFIED（ControlRotation 接口缺口）；不是 Phase3C 全部完成或 Phase3D 真实键鼠完成。**
