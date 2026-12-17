# Evergrace â€” Explorer's Guide

A plain-English map of the **Evergrace** semantic C99 codebase for researchers, modders, and contributors.

## Quick Stats

- **Source Units:** `183` C99 files (`84,312` lines, `0` readability lint findings)
- **Functions & Symbols:** `1,488` lifted functions / `2,363` named symbols
- **Recovered Types:** `2,347` structs, `13,773` named fields, `1,873` named globals

## Where to Find Things (`src/game/`)

| Subsystem | Files | What It Controls | Example Entry Points |
|---|---:|---|---|
| [`actor/`](../src/game/actor/) | 11 | Actor allocation, movement weights, hit effects, and entity spawning | `EgActor_ReturnZero`, `EgActor_NoOp`, `EgActor_AllocDrawPacket` |
| [`ai/`](../src/game/ai/) | 3 | Enemy/NPC behavior states, pathing, and encounter drops | `EgAi_SpawnFollowEffect`, `EgAi_UpdateScreenShakeEffect`, `EgRender_DispatchEffectSlot` |
| [`anim/`](../src/game/anim/) | 15 | Animation command streams, HUD/text layout tasks, and timing | `EgAnim_SetFrameLimit`, `EgAnim_LookupMappingId`, `EgAnim_ApplyDefaultOverlayStyle` |
| [`boot/`](../src/game/boot/) | 21 | Main loop, GS/VIF1 DMA setup, display buffers, and scene submission | `EgBoot_DrawFullscreenTextureQuad`, `EgBoot_DrawCenterFadeOverlay`, `EgBoot_UpdatePlayerOverlayNodes` |
| [`combat/`](../src/game/combat/) | 7 | Action timelines, hit detection, and combat prompt flow | `EgCombat_HandleDialogInput`, `EgCombat_UpdateAndDrawTextBox`, `EgCombat_FlushPendingVoiceSlots` |
| [`core/`](../src/game/core/) | 19 | Core engine tasks, draw slots, overlays, and mesh submission | `EgCore_DrawAttachmentOverlays`, `EgCore_InitHudStripPalette`, `EgCore_AllocDrawSliceWithScratchBanks` |
| [`equip/`](../src/game/equip/) | 14 | Weapons, armor, Palmira/equipment stats, and attachment visuals | `EgEquip_ReturnZero`, `EgEquip_ClearModelSpecSlot`, `EgEquip_MarkActorRewardClear` |
| [`field/`](../src/game/field/) | 12 | Field exploration, player movement, and area interactions | `EgField_IsCullBoxVisible`, `EgField_UpdateLockOnTargets`, `EgField_UpdateCameraAndSky` |
| [`menu/`](../src/game/menu/) | 13 | Pause menus, inventory UI, status screens, and dialog panels | `EgMenu_InitCurrencyBox`, `EgMenu_InitDetailValueBox`, `EgMenu_ConfirmEquipMenuClose` |
| [`render/`](../src/game/render/) | 14 | Scene rendering, particle emitters, lighting, and draw queues | `EgRender_UpdateColorFadeEffect`, `EgRender_NodeSetTargetStateByte`, `EgRender_UpdateLinearProjectileEffect` |
| [`script/`](../src/game/script/) | 11 | Event scripts, stage triggers, and object state controllers | `EgScript_UpdateChainAttackAction`, `EgScript_UpdateBonePursuitAction`, `EgScript_UpdateSideStrafeMotion` |
| [`stage/`](../src/game/stage/) | 5 | Stage/level loading, fog, ambient lighting, and area setup | `EgStage_StepEquipPreviewLoad`, `EgStage_UpdateAndDrawHelpMenu`, `EgStage_UpdateAndDrawItemMenu` |
| [`util/`](../src/game/util/) | 17 | Shared helpers, memory card utilities, audio RPC, and VU0 helpers | `EgUtil_CheckCardInfo`, `EgUtil_PollCdStream`, `EgUtil_LoadFontTexture` |
| [`world/`](../src/game/world/) | 16 | World state, sound bank/save tasks, pad polling, and channel management | `EgWorld_CloneVoiceBankSlot`, `EgWorld_StepWrappedAngle`, `EgWorld_CreateMenuArrowPairTask` |

## Repository Layout Explained

- **`src/game/`** â€” The readable C99 game code, organized by subsystem folder. Every file is standard C99 with named functions, structs, and fields.
- **`include/`** â€” Header files (`*.h`) defining recovered game structs, constants, and function prototypes, mirroring `src/game/`.
- **`config/symbol_addrs.txt`** â€” Master address-to-name map (`Symbol = 0xADDR;`) for every function and global variable. Ideal for importing into Ghidra or Binary Ninja.
- **`bridge/`** â€” Auto-generated ABI glue (`semantic_bridge.c` / `.h`) that connects these C99 functions to a local static recompiler. You do **not** need to read or edit these files to understand the game.
- **`docs/`** â€” Progress telemetry (`progress/`), hardware/memory documentation, and this guide.

## Browsing & Local Syntax Check

- **Search a function or global address:** look up any name in `config/symbol_addrs.txt` (or `config/functions_catalog.json`).
- **Compile-check any C file locally** (requires Clang):

```sh
clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror -Iinclude -Isrc/game src/game/<subsystem>/<file>.c
```

