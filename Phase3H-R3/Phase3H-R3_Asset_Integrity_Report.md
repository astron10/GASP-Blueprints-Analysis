# Phase3H-R3 — Asset Integrity Report

- Start baseline: `Evidence/Asset_Integrity_Start.json` (captured 2026-12-26 00:06 local / ISO in file).
- End check: `Evidence/Asset_Integrity_End.json` (captured 2026-12-26 00:08:10).
- **All protected hashes unchanged: True**
- Task-specified official path `/Game/Characters/UEFN_Mannequin/Animations/SandboxCharacter_CMC_ABP` does not exist (exists=false start and end); actual official asset is `/Game/Blueprints/SandboxCharacter_CMC_ABP` and is unchanged.

| asset | SHA256 | exists | unchanged |
|---|---|---|---|
| altPathAsset |  | exists=False | unchanged=True |
| chooserCopy | 72725B2BF01E09E2187430979DE8C83631BC6F6C703DA137DAEB9A22927CDFF3 | exists=True | unchanged=True |
| officialABP | 2CE5CD694A3ECD6F26136191660C7E65E230A2D41F39D93F0865836F7989EF62 | exists=True | unchanged=True |
| formalABP | 4FBBC8AF2A6C11173E10DA07115A0FC12EC57BFDC40E7C14E80F1FEA319BE383 | exists=True | unchanged=True |
| officialCHT | 73E0FF508ECB53EB34C7D56DF683A5E0F610D4A64BFBF5C45452B289EE976FDA | exists=True | unchanged=True |

- Writes to protected assets in this phase: **NONE** (only BlueprintDslToolset.Read, Editor Python list/read + local docs/Evidence/JSON writes; no Write/Save/Compile/PIE).
- Phase3G Chooser copy hash unchanged; formal ABP SHA256 still Phase3G state; official CHT unchanged.
- No official Sprint/other asset modified. No candidate ABP was created. No C++ changed.
- **Protection conclusion: PASS** (zero protected writes, hashes match).
