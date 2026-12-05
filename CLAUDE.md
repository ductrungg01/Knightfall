# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Knightfall is a Soulslike action game prototype in **Unreal Engine 5.8** with C++ gameplay code, written while following the Udemy course "Unreal Engine 5: Nhập Môn C++" (Brandon Vox). The course stresses clean code and S.O.L.I.D principles, which is why logic sits in components, data assets and interfaces rather than in the character class. The README's Progress checklist tracks the course sections (currently: Attacking, in progress). Update it when a section is finished.

## Repository boundaries

- Git tracks only `Source/`, `Config/`, `Knightfall.uproject`, `.vsconfig` and `README.md`.
- `Content/` (maps, Blueprints, meshes, animations, data asset instances) lives in **Perforce** and is git-ignored. Do not try to add it to git. C++ changes that rename `UPROPERTY`s or classes can break assets you cannot see. Add redirects in `Config/DefaultEngine.ini` (`+ActiveClassRedirects` / `+ClassRedirects`, which already map the old `LearnCpp` / `TP_ThirdPerson` names) when renaming.
- `.p4ignore` (root, tracked by git) keeps Perforce to `Content/` only: it ignores everything git tracks plus generated folders. It only takes effect after `p4 set P4IGNORE=.p4ignore`. Keep it in sync with `.gitignore` when adding new top-level files.
- `*.sln` / `*.slnx`, `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/` are generated and ignored.

## Build

No tests or lint setup exist. "Build" means compiling the editor target with UnrealBuildTool. `<UE>` is the UE 5.8 install root (not set up anywhere in the repo, so ask the user if it's unknown):

```powershell
& "<UE>\Engine\Build\BatchFiles\Build.bat" KnightfallEditor Win64 Development -Project="D:\Projects\UnrealEngine\Knightfall\Knightfall.uproject" -WaitMutex
```

Regenerate project files after adding or removing source files (or right-click the `.uproject` → Generate Visual Studio project files):

```powershell
& "<UE>\Engine\Build\BatchFiles\Build.bat" -projectfiles -project="D:\Projects\UnrealEngine\Knightfall\Knightfall.uproject" -game -engine
```

If the editor is open with Live Coding active, UBT refuses to build. Compile from the editor (Ctrl+Alt+F11) instead, or close it.

## Module layout

Single runtime module `Knightfall` (`Source/Knightfall/Knightfall.Build.cs`). `PublicIncludePaths` adds the module root, so includes are written relative to `Public/` (e.g. `#include "Component/AttackComponent.h"`). Headers go in `Public/<Category>/`, implementations mirror them in `Private/<Category>/`.

The `Knightfall*` classes in the module root (`KnightfallCharacter`, `KnightfallGameMode`, `KnightfallPlayerController`) are the leftover UE Third Person template. The course code is the `Public/`/`Private/` tree, built around `ABaseCharacter`.

## Gameplay architecture

- **`ABaseCharacter`** owns the spring arm and camera, plus `UAttackComponent`. It holds no hard-coded asset references. It is configured through two `UDataAsset`s assigned in its Blueprint subclass:
  - `UEnhancedInputData`: mapping context + `IA_Look` / `IA_Move` / `IA_Attack`. The character adds the mapping context itself in `SetupPlayerInputComponent`, not in the PlayerController.
  - `UBaseCharacterData`: per-character data such as `AttackMontage`. It is passed to the attack component in `PostInitializeComponents`.
- **Attack flow (decoupled through `IAttackInterface`):**
  1. Input `IA_Attack` → `ABaseCharacter::AttackPressed` → `UAttackComponent::RequestAttack`. The request is ignored while `bIsAttacking` is set.
  2. The component never casts to the character. It calls `I_PlayAttackMontage` on its owner through `TScriptInterface<IAttackInterface>`.
  3. The montage contains the `UEndAttack_AN` anim notify. It calls `I_AN_EndAttack` on the mesh owner, which forwards to `UAttackComponent::EN_EndAttack` to clear `bIsAttacking`.

  Naming convention: `I_` prefixes interface functions, `AN_` / `_AN` marks anim-notify-driven calls.
- **`ABaseCharacter::Tick`** currently runs a debug forward multi line trace (`TraceObjectTypes`, `TraceIgnoreActors`) as the start of hit detection. Debug drawing and on-screen messages are wrapped in `#if !UE_BUILD_SHIPPING`.
- **`UBaseAnimInstance`** computes `bShouldMove` from XY ground speed for the AnimBP.
