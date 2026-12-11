<div align="center">
  <h1>Evergrace (SLUS-20016) — Golem Project</h1>
  <p>
    <img src="docs/progress/badge-progress.svg" alt="Progress Status" />
    <img src="docs/progress/badge-named.svg" alt="Named Symbols" />
    <img src="docs/progress/badge-structs.svg" alt="Structs" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
</div>

---

**`evergrace-golem`** is the Golem repository for **Evergrace** (NTSC-U, `SLUS_200.16`) — housing its clean-room semantic C99 decompilation, recovered type definitions, symbol maps, hardware docs, PC port builds, and mods for **Golem Play**.

> **Start Here:** New to this codebase? Read the plain-English **[Explorer's Guide (`docs/GUIDE.md`)](docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Current Progress

- **C99 Source Units:** `183` clean files (`84,312` lines, `0` lint findings)
- **Functions & Symbols:** `1,488` semantic C99 functions / `2,363` named symbols (`100%` named)
- **Recovered Types:** `2,347` structs / `13,773` named fields / `1,873` named globals

## Subsystem Map (`src/game/`)

| Folder | Files | Purpose |
|---|---:|---|
| [`src/game/actor/`](src/game/actor/) | 11 | Actor allocation, movement weights, hit effects, and entity spawning |
| [`src/game/ai/`](src/game/ai/) | 3 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`src/game/anim/`](src/game/anim/) | 15 | Animation command streams, HUD/text layout tasks, and timing |
| [`src/game/boot/`](src/game/boot/) | 21 | Main loop, GS/VIF1 DMA setup, display buffers, and scene submission |
| [`src/game/combat/`](src/game/combat/) | 7 | Action timelines, hit detection, and combat prompt flow |
| [`src/game/core/`](src/game/core/) | 19 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`src/game/equip/`](src/game/equip/) | 14 | Weapons, armor, Palmira/equipment stats, and attachment visuals |
| [`src/game/field/`](src/game/field/) | 12 | Field exploration, player movement, and area interactions |
| [`src/game/menu/`](src/game/menu/) | 13 | Pause menus, inventory UI, status screens, and dialog panels |
| [`src/game/render/`](src/game/render/) | 14 | Scene rendering, particle emitters, lighting, and draw queues |
| [`src/game/script/`](src/game/script/) | 11 | Event scripts, stage triggers, and object state controllers |
| [`src/game/stage/`](src/game/stage/) | 5 | Stage/level loading, fog, ambient lighting, and area setup |
| [`src/game/util/`](src/game/util/) | 17 | Shared helpers, memory card utilities, audio RPC, and VU0 helpers |
| [`src/game/world/`](src/game/world/) | 16 | World state, sound bank/save tasks, pad polling, and channel management |

## Repository Structure

- `src/game/` — Clean-room semantic C99 source units organized by subsystem
- `include/` — Game, engine, and subsystem header files
- `config/` — Symbol tables (`symbol_addrs.txt`), function catalogs, and override manifests
- `docs/` — Explorer's Guide (`GUIDE.md`), architecture notes, hardware atlases, and progress badges
- `bridge/` — Auto-generated ABI glue connecting C99 units to a local recompiler (no manual editing needed)

## PC Port & Golem Play Releases

Compiled Windows/Linux PC port builds and mods for **Evergrace** will be published via this repository's GitHub Releases for automatic installation and updates in **Golem Play** (paired with your own legally dumped NTSC-U `SLUS_200.16` disc image).

## Legal & Clean-Room Notice

This is an unofficial clean-room project and is not affiliated with or endorsed by the original publisher or rights holders.

This repository contains **no copyrighted game assets, retail binaries, raw disassembly, static recompilation output, or Sony SDK files**.

To verify or build against the target binary locally, you must provide your own legally dumped NTSC-U copy of *Evergrace* (`SLUS_200.16`) matching:

- **Size:** `2,291,488` bytes
- **SHA-1:** `3364c61ee3085df04fec1132cfca5f5dfa9c47ca`
- **SHA-256:** `c98a0fb7504403a6345ad87925a356ee80fbe0783310f30f20e0c9cbcdcb165b`
