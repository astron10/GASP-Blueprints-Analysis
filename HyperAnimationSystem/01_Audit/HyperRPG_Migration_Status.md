# HyperRPGV1_0 / ProjectA migration status

## Direction

Work is done in `F:\Projects\UnrealEngine5\ProjectA` (UE 5.9), not by back-porting the newer plugins into
`HyperRPGV1_0` (UE 5.8). ProjectA already contains the UE5.9 content, and GASP-Refactored 2.0 targets
Mover 2.0 / NetworkPrediction, which the old UE5.8 project is not built for.

## Completed

- Added a C++ game module and target files to ProjectA (UE5.9, BuildSettings V8).
- Fixed baseline ACF 4.3.5 / GASP 2.0 compile errors for UE5.9:
  - Particle/Cascade types now come from `CascadeRuntime` (Cascade moved to a plugin in 5.9).
  - GASP Mover transition/ragdoll code now uses `UMovementUtils::GetMovingComponentSet(SimContext)`.
- Renamed the complete ACF 4.3.5 plugin to `HyperRPGFramework` (source, modules, classes, config, uplugin)
  and generated CoreRedirects for 464 classes, 200 structs and 77 enums plus asset package redirects.
- Copied ACF's `Content` into the renamed plugin.
- Merged the custom `HyperBossAIFramework` module into the renamed plugin.
- `HyperRPGFramework` now builds for both `ProjectA` (Game) and `ProjectAEditor` targets.
- Original ACF plugin is backed up at `_backup\Plugins\AscentCombatFramework_4.3.5`.

## Not yet done

- GASP 2.0 is not yet wired into the Hyper character/ASC/movement/anim stack. The old HyperRPGV1_0
  integration relies on GASP 1.12's `ACharacter` + `CharacterMovementComponent`; GASP 2.0 uses
  `APawn` + Mover 2.0. This requires an explicit integration choice.
- Content Blueprints have not been resaved under their Hyper class references (redirects cover this
  temporarily). Some ACF sample content points to `/Game/FullSample`, which is not present in ProjectA.
- The Visual Studio installation is 17.7 (MSVC 14.37), older than UE5.9's required 17.14/MSVC 14.44.
  A local AutoSDK under `_autosdk` (extracted from a VS 17.14 component layout) is used by
  `BuildProjectA.cmd`. Updating Visual Studio to 17.14+ is still recommended for normal future builds.

## Build

```bat
cd /d F:\Projects\UnrealEngine5\ProjectA
BuildProjectA.cmd ProjectAEditor Win64 Development
```

The original UE5.9 `Windows_SDK.json` toolchain thresholds were restored; ProjectA pins
`WindowsPlatform.Compiler = WindowsCompiler.VisualStudio2022` in its target rules and finds the
AutoSDK through `UE_SDKS_ROOT`.
