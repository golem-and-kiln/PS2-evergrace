# Evergrace (SLUS-20016) — Semantic C99 Decompilation

![Progress Status](https://img.shields.io/badge/Progress%20Status-100%25-brightgreen)
![Named Symbols](https://img.shields.io/badge/Named%20Symbols-100%25-brightgreen)
![Structs](https://img.shields.io/badge/Structs-100%25-brightgreen)
![Vibe Coded by SheeshFr](https://img.shields.io/badge/Vibe%20Coded%20by-SheeshFr-blueviolet)

*Vibe coded by SheeshFr.*

Clean-room semantic C99 decompilation, recovered type definitions, symbol maps, and hardware documentation for **Evergrace** (NTSC-U, `SLUS-200.16`).

## Current Progress

- **C99 Source Units:** 183 clean C99 files (`84,306` lines, `0` lint findings)
- **Functions & Symbols:** `1,488` semantic C99 functions / `2,363` named symbols (`100%` named)
- **Recovered Types:** `2,357` structs / `13,863` named fields / `1,859` named globals

## Repository Structure

- `src/game/` — Clean-room semantic C99 source units
- `include/` — Game, engine, and helper header files (`.h`, `.inc`)
- `bridge/` — Generated semantic override bridge (`semantic_bridge.c`, `semantic_bridge.h`)
- `config/` — Symbol tables, function catalogs, override manifests, and splat configuration
- `docs/` — Architecture notes, bring-up logs, hardware atlases, and progress badges
- `reconstructed_structs.h` — Consolidated reconstructed structure declarations
- `symbols.json` — Exported symbol database

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail binaries, raw disassembly, static recompilation output, or Sony SDK files**.

To verify or build against the target binary locally, you must provide your own legally dumped NTSC-U copy of *Evergrace* (`SLUS_200.16`) matching:

- **Size:** `2,291,488` bytes
- **SHA-1:** `3364c61ee3085df04fec1132cfca5f5dfa9c47ca`
- **SHA-256:** `c98a0fb7504403a6345ad87925a356ee80fbe0783310f30f20e0c9cbcdcb165b`
