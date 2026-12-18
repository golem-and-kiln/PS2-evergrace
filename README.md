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

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`kiln_decomp/docs/GUIDE.md`)](kiln_decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- 183 files totaling 84,312 lines of code
- 1,488 functions with 2,363 symbols named
- 2,347 structs, 13,689 fields, 1,873 globals

| Folder | Files | Purpose |
|---|---:|---|
| [`kiln_decomp/src/game/actor/`](kiln_decomp/src/game/actor/) | 11 | Actor allocation, movement weights, hit effects, and entity spawning |
| [`kiln_decomp/src/game/ai/`](kiln_decomp/src/game/ai/) | 3 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`kiln_decomp/src/game/anim/`](kiln_decomp/src/game/anim/) | 15 | Animation command streams, HUD/text layout tasks, and timing |
| [`kiln_decomp/src/game/boot/`](kiln_decomp/src/game/boot/) | 21 | Main loop, display setup, DMA, and scene submission |
| [`kiln_decomp/src/game/combat/`](kiln_decomp/src/game/combat/) | 7 | Action timelines, hit detection, and combat prompt flow |
| [`kiln_decomp/src/game/core/`](kiln_decomp/src/game/core/) | 19 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`kiln_decomp/src/game/equip/`](kiln_decomp/src/game/equip/) | 14 | Weapons, armor, equipment stats, and attachment visuals |
| [`kiln_decomp/src/game/field/`](kiln_decomp/src/game/field/) | 12 | Field exploration, player movement, and area interactions |
| [`kiln_decomp/src/game/menu/`](kiln_decomp/src/game/menu/) | 13 | Pause menus, inventory UI, status screens, and dialog panels |
| [`kiln_decomp/src/game/render/`](kiln_decomp/src/game/render/) | 14 | Scene rendering, particle emitters, lighting, and draw queues |
| [`kiln_decomp/src/game/script/`](kiln_decomp/src/game/script/) | 11 | Event scripts, stage triggers, and object state controllers |
| [`kiln_decomp/src/game/stage/`](kiln_decomp/src/game/stage/) | 5 | Stage/level loading, fog, ambient lighting, and area setup |
| [`kiln_decomp/src/game/util/`](kiln_decomp/src/game/util/) | 17 | Shared helpers, utilities, and low-level runtime support |
| [`kiln_decomp/src/game/world/`](kiln_decomp/src/game/world/) | 16 | World state, sound bank/save tasks, and channel management |

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
