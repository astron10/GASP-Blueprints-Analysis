# Phase3H-4B — Asset Integrity Report

- 受保护资产结束 SHA256（均与开始/Phase3G/4A 相同，未改，见 Evidence `Protected_Asset_Hashes_End.json`）：
  - officialABP `2CE5CD694A3ECD6F26136191660C7E65E230A2D41F39D93F0865836F7989EF62`
  - formalABP `4FBBC8AF2A6C11173E10DA07115A0FC12EC57BFDC40E7C14E80F1FEA319BE383`
  - chooserCopy `72725B2BF01E09E2187430979DE8C83631BC6F6C703DA137DAEB9A22927CDFF3`
  - officialCHT `73E0FF508ECB53EB34C7D56DF683A5E0F610D4A64BFBF5C45452B289EE976FDA`
- 修改的 C++：`HyperMotionMatchingAnimInstance.cpp/.h`（仅新增 InputState 字段/Setter），新增 `HyperUEFNPlayerController.h/.cpp`；备份 `_backup/Phase3H-4B_20261226_PreWork/`（含原 cpp/h、Component.h、GM 原资产等），前后哈希/差异见 `Evidence/Modified_Files.json`, `Evidence/Code_Diff.patch`。
- 修改资产：新 `/Game/HyperAnimation/Input/IA_Move/Look/Jump/Sprint/Crouch/Walk` 与 `IMC_HyperUEFN_Player`（新建，由官方复制改键位/动作引用）；修改 `/Game/HyperAnimation/Phase3B/GM_HyperUEFN_Player_Test` CDO PlayerControllerClass → 新 C++ PC（保存）。这是任务允许的输入资产/GameMode 配置修改。
- 未改：官方 GASP ABP/动画/Skeleton/Mesh/PSD/Chooser/ACF 插件源码与 Runtime/正式 `ABP_HyperUEFN_Player`；未启用 Mover/NetworkPrediction/ChaosMover；未产生第二 Mesh/CMC；未 PIE 修改资产保存。
