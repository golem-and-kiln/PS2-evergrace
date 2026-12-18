<div align="center">
  <h1>Evergrace (PS2)</h1>
  <h3>Kiln Decomp &amp; Golem PC Port</h3>
  <p>
    <img src=".github/badges/badge-decomp.svg" alt="Decomp Status" />
    <img src=".github/badges/badge-pc-port.svg" alt="PC Port Status" />
    <br />
    <img src=".github/badges/badge-playable.svg" alt="Playable" />
    <img src=".github/badges/badge-finished.svg" alt="Finished" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><img src="https://raw.githubusercontent.com/Golem-and-Kiln/golem/main/src/Assets/golem-logo.png" alt="Golem Logo" width="80" /></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it via Golem NOW!</b></a></p>
</div>

> [!IMPORTANT]
> **Not a Vanilla Recomp:** This is a **heavily modded PC port** built to the personal standards of [SheeshFr](https://github.com/sheeshfr), the author of all these projects. **Do not come looking for a vanilla experience.** If this game doesn't have a vanilla recomp yet and you want one, I am not going to make a vanilla PC port for you — use **[Kiln](https://github.com/Golem-and-Kiln/kiln)** to make it yourself.

---

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`Kiln Decomp/docs/GUIDE.md`)](Kiln%20Decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- 183 files totaling 84,312 lines of code
- 1,488 functions with 2,363 symbols named
- 2,347 structs, 13,689 fields, 1,873 globals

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

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
