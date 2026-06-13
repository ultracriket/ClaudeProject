# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

**ClaudeProject** is an Unreal Engine 5.7 game project with three self-contained gameplay variants (Combat, Platforming, Side-Scrolling) built on a shared third-person template base. Each variant has a parallel folder in both `Source/ClaudeProject/Variant_*` and `Content/Variant_*`.

## Build Commands

**Generate Visual Studio project files** (run after adding/removing .h/.cpp files):
```
"C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\GenerateProjectFiles.bat" ClaudeProject.uproject -game
```

**Build from command line** (DebugGame or Development configuration):
```
"C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\Build.bat" ClaudeProject Win64 Development "C:\UnrealProjects\ClaudeProject\ClaudeProject.uproject"
```

**Open the editor:**
```
"C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe" "C:\UnrealProjects\ClaudeProject\ClaudeProject.uproject"
```

Normal development workflow: build from Visual Studio (Ctrl+Shift+B) with the `ClaudeProject` solution, then launch from VS or open the `.uproject` directly.

## Architecture

### Module Structure

Single module (`ClaudeProject`) with all three variants compiled together. Public include paths expose all variant subfolders globally, so cross-variant includes are possible but should be avoided.

**Key module dependencies:** EnhancedInput, AIModule, StateTreeModule, GameplayStateTreeModule, UMG, Slate.

### Variant Architecture Pattern

Each variant follows the same pattern:
- `Variant_*/[VariantName]Character` — player character, inherits `ACharacter`
- `Variant_*/[VariantName]GameMode` — game mode, inherits `AGameModeBase`
- `Variant_*/[VariantName]PlayerController` — controller
- `Variant_*/AI/` — AI controllers, NPCs, StateTree utilities (Combat and SideScrolling only)
- `Variant_*/Interfaces/` — C++ interfaces for decoupling (Combat and SideScrolling only)
- `Variant_*/Animation/` — `AnimNotify_*` classes that fire gameplay events from montages

The base `AClaudeProjectCharacter` provides the spring-arm camera and core Enhanced Input bindings (Jump, Move, Look, MouseLook). Variants add their own input actions on top.

### Input System

Uses **Enhanced Input** exclusively (no legacy input). Each variant has its own `IMC_*` Input Mapping Context and `IA_*` Input Action assets under `Content/Variant_*/Input/`. Touch UI fallbacks exist for all variants.

### Combat System

`ACombatCharacter` implements both `ICombatAttacker` and `ICombatDamageable`. Key design:
- Hit detection via `AnimNotify_DoAttackTrace` — the anim notify triggers the sweep trace, keeping attack timing tied to animation frames
- Combo validation via `AnimNotify_CheckCombo` — a combo window notify checks if the input was buffered
- `ICombatDamageable::NotifyDanger()` is called on enemies entering attack range, feeding into their StateTree AI
- `ACombatEnemySpawner` + `ACombatActivationVolume` control encounter flow; `ACombatCheckpointVolume` handles respawn

### AI (StateTree)

Enemy AI uses Unreal's **StateTree** plugin (not Behavior Trees). `CombatStateTreeUtility` and `SideScrollingStateTreeUtility` provide static helper functions called from StateTree task nodes. EQS contexts (`EnvQueryContext_Danger`, `EnvQueryContext_Player`) feed environment queries to StateTree evaluators.

### Rendering Configuration

DX12 + SM6, Lumen GI, Substrate materials, ray tracing enabled. Set in `Config/DefaultEngine.ini`. Don't add DX11 fallback code — this project targets DX12 only.

## Key Conventions

- **Interfaces** use the `I` prefix and are pure-virtual where possible (`ICombatAttacker`, `ICombatDamageable`, `ISideScrollingInteractable`). Implement all interface methods in the concrete character class.
- **AnimNotify classes** do gameplay work (traces, state checks) — they are not just cosmetic events.
- **Blueprint subclasses** live in `Content/Variant_*/Blueprints/` and are the gameplay-exposed versions; C++ classes are the authoritative logic layer.
- Config redirects in `DefaultEngine.ini` map old `TP_ThirdPerson` class names to `ClaudeProject` names — don't remove these.

## VibeUE Integration

VibeUE MCP is connected — use it to create and edit Blueprint assets, UMG widgets, materials, and other editor content directly.

@Plugins/VibeUE/Content/samples/AGENTS.md.sample
