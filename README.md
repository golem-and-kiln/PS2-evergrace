<div align="center">
  <h1>Evergrace (PS2)</h1>
  <h3>Kiln Decomp &amp; Golem PC Port</h3>
  <p>
    <img src="Kiln%20Decomp/docs/progress/badge-progress.svg" alt="Progress Status" />
    <img src="Kiln%20Decomp/docs/progress/badge-named.svg" alt="Named Symbols" />
    <img src="Kiln%20Decomp/docs/progress/badge-structs.svg" alt="Structs" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it via Golem NOW!</b></a></p>
</div>

---

**`evergraceps2`** splits the clean vanilla decompilation and the native PC port / mods into two unmistakable top-level folders for **Evergrace** (PS2):

| Folder | Purpose |
|---|---|
| **[`Kiln Decomp/`](Kiln%20Decomp/)** | Clean-room vanilla semantic C99 decompilation (`src/`, `include/`, `config/`, `docs/`, `bridge/`) &mdash; kept strictly separate from PC port changes and mods so researchers can inspect or appraise the vanilla decomp directly. |
| **[`Golem PC Port/`](Golem%20PC%20Port/)** | Native PC port source, HAL, patches, CMake build configuration, and siloed `mods/` built with **Kiln** for **Golem**. |

Clean-room semantic C99 decompilation, recovered type definitions, symbol maps, and hardware documentation live under **`Kiln Decomp/`**, while the native PC port source and mods live under **`Golem PC Port/`**.

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`Kiln Decomp/docs/GUIDE.md`)](Kiln%20Decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- **C99 Source Units:** `183` clean files (`84,312` lines, `0` lint findings)
- **Functions & Symbols:** `1,488` semantic C99 functions / `2,363` named symbols
- **Recovered Types:** `2,347` structs / `13,689` named fields / `1,873` named globals

## Subsystem Map (`Kiln Decomp/src/game/`)

| Folder | Files | Purpose |
|---|---:|---|
| [`Kiln Decomp/src/game/actor/`](Kiln%20Decomp/src/game/actor/) | 11 | Actor allocation, movement weights, hit effects, and entity spawning |
| [`Kiln Decomp/src/game/ai/`](Kiln%20Decomp/src/game/ai/) | 3 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`Kiln Decomp/src/game/anim/`](Kiln%20Decomp/src/game/anim/) | 15 | Animation command streams, HUD/text layout tasks, and timing |
| [`Kiln Decomp/src/game/boot/`](Kiln%20Decomp/src/game/boot/) | 21 | Main loop, display setup, DMA, and scene submission |
| [`Kiln Decomp/src/game/combat/`](Kiln%20Decomp/src/game/combat/) | 7 | Action timelines, hit detection, and combat prompt flow |
| [`Kiln Decomp/src/game/core/`](Kiln%20Decomp/src/game/core/) | 19 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`Kiln Decomp/src/game/equip/`](Kiln%20Decomp/src/game/equip/) | 14 | Weapons, armor, equipment stats, and attachment visuals |
| [`Kiln Decomp/src/game/field/`](Kiln%20Decomp/src/game/field/) | 12 | Field exploration, player movement, and area interactions |
| [`Kiln Decomp/src/game/menu/`](Kiln%20Decomp/src/game/menu/) | 13 | Pause menus, inventory UI, status screens, and dialog panels |
| [`Kiln Decomp/src/game/render/`](Kiln%20Decomp/src/game/render/) | 14 | Scene rendering, particle emitters, lighting, and draw queues |
| [`Kiln Decomp/src/game/script/`](Kiln%20Decomp/src/game/script/) | 11 | Event scripts, stage triggers, and object state controllers |
| [`Kiln Decomp/src/game/stage/`](Kiln%20Decomp/src/game/stage/) | 5 | Stage/level loading, fog, ambient lighting, and area setup |
| [`Kiln Decomp/src/game/util/`](Kiln%20Decomp/src/game/util/) | 17 | Shared helpers, utilities, and low-level runtime support |
| [`Kiln Decomp/src/game/world/`](Kiln%20Decomp/src/game/world/) | 16 | World state, sound bank/save tasks, and channel management |

## Golem PC Port Contents (`Golem PC Port/`)

Native Windows x64 PC port source (port/, game/, patches/, CMakeLists.txt).

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
