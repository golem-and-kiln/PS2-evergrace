# PS2 Project — Evergrace (`SLUS-20016`)

- **Engine:** Custom PS2 R5900 Engine
- **Developer / Publisher:** Unknown / Unknown (Unknown)
- **Regional Build:** `Evergrace` (`NTSC`, Version `2.00`)
- **Primary ELF:** [`../../recomp/disc/SLUS_200.16`](../../recomp/disc/SLUS_200.16) (`2,291,488` bytes | SHA-256: `c98a0fb7504403a6345ad87925a356ee80fbe0783310f30f20e0c9cbcdcb165b`)
- **MIPS R5900 Entry / `$gp`:** Entry `0x00100008` | `$gp = 0x00332470` *(via .reginfo (ri_gp_value))*
- **Estimated Function Count:** `~1,515` MIPS functions (`534` pre-seeded SDK/symtab symbols)
- **Vanilla Static Recomp (`recomp/src/`):** `2,305` generated C++/H files via `PS2Recomp` (`analyzer=OK`, `recomp=OK`)

---

## Folder Contract (`Vanilla` vs `Modded`)

| Folder | Role | Contents |
| :--- | :--- | :--- |
| **[`../../recomp/`](../../recomp/)** | **Vanilla Baseline** *(Do Not Hand-Edit `src/`)* | `disc/` (Boot ELF, `SYSTEM.CNF`, `.IRX` modules), `config.toml`, and untouched `ps2_recomp` C++ output in `src/` |
| **[`../`](../)** (`decomp/`) | **Modded / Semantic C99** *(Active Workspace)* | `baserom/`, `config/`, `include/common.h`, `src/game/`, `bridge/`, `tools/decomp_tools.py`, and `docs/` (`ELF_ANATOMY_REPORT.md`, `BOOTSTRAP_REPORT.md`, `progress/summary.json`) |
