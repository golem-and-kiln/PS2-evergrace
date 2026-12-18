# Evergrace — Translation-Unit Boundaries, Readability Scorecard & Retail Bug Atlas

- **Target Boot ELF:** `SLUS_200.16` (`_gp = 0x00332470`)
- **Studio Functions Scanned:** `2016`
- **Recovered Translation-Unit Groups (`tu_scan`):** `1153` (`32` multi-function TUs covering `895` functions; largest TU `107` functions)
- **Duplicate-String Mandatory Cut Boundaries (`must_cut`):** `6`
- **Relocation-Masked Sony SDK Signatures Indexed (`lib_layout`):** `0` (`utilities/PS2_Macro/sce_sdk22_masked_signatures.json`)
- **Cross-TU ABI Prototype Mismatches (`port_abi_check`):** `0`
- **Original FromSoftware Retail Bugs Mapped to PAL (`SLES_509.20`):** `0`

## 1. Readability & Anti-Machine-Output Scorecard (`readability_scan`)

| Metric | Active `decomp/` Override Tree | Reference `kfiv-decomp` (`SLUS_203.18`) |
|---|---|---|
| Files Scanned | `6` | `-` |
| Structs Recovered (No `unkXX`) | `10 / 10 (100.00%)` | `-` |
| Struct Fields Named | `146 / 146 (100.00%)` | `-` |
| Unused Padding Fields (`padXX`) | `46` | `-` |
| Struct Field Accesses Named | `11 / 11 (100.00%)` | `-` |
| Bitmask Operations Named | `0 / 0 (100.00%)` | `-` |
| Raw Pointer Offset Casts Left | `0` | `-` |
| `goto` Statements Left | `0` | `-` |
| `// match:` Byte-Matching Notes | `0` | `-` |

## 1B. Readability Filter Rule Breakdown (`lint_readability` 15-Rule Gate)

| Rule ID | Target Pattern Rejected | Active `decomp/` Findings | Reference `kfiv-decomp` Findings |
|---|---|---:|---:|
| `m2c-name` | `arg0`, `temp_a0`, `var_v0`, `phi_s1`, `sp10`, `saved_reg_*` | `0` | `-` |
| `raw-type` | `unsigned`, `signed char`, `short`, `long` instead of `u8..u64`/`s8..s64` | `0` | `-` |
| `short-name` | 1–2 char locals/params (`s`, `v`, `p`) or generic (`tmp`, `val`, `ret`, `ptr`) | `0` | `-` |
| `hex-name` | Offset-style names (`f1B4`, `s44`, `p0C`) instead of `unkXX` | `0` | `-` |
| `match-artifact` | Permuter leftovers (`new_var*`, `dummy*`) | `0` | `-` |
| `local-struct` | `struct`/`typedef struct` defined inside `.c`/`.cpp` instead of `.h` | `0` | `-` |
| `generic-type` | Generic type names (`Obj`, `Ctl`, `Actor`, `Data`, `State`, `Work`) | `0` | `-` |
| `offset-cast` | Raw byte-offset casts (`*(T *)((char *)p + 0x10)`) | `0` | `-` |
| `hw-define` | Local `#define` for EE MMIO (`0x1xxxxxxx`) instead of shared header | `0` | `-` |
| `compound-assign` | Expanded `x = x + y;` instead of `x += y;` | `0` | `-` |
| `pasted-types` | Pasted `decomp.me` typedefs or `#define NULL`/`TRUE`/`FALSE` | `0` | `-` |
| `inline-address` | Hardcoded raw EE/SPR pointers (`0x7000xxxx`, `(T *)0x1xxxxxxx`) | `0` | `-` |
| `proto-conflict` | Cross-TU declaration vs. definition signature mismatches | `0` | `-` |
| `raw-case-label` | Raw numeric `case N:` labels instead of named enum constants | `0` | `-` |
| `unnamed-bitmask` | Raw hex bitmasks (`& 0x40000`) instead of `UPPER_CASE` flags | `0` | `-` |
| **Total (15 Rules)** | **6 / 6 clean files** | **`0`** | **`-`** |

## 2. Largest Recovered Original `.c` Translation Units (`tu_scan` Live-Range Solver)

| Start VA | End VA | Functions | First Function | Last Function | Primary Tying Evidence |
|---|---|---:|---|---|---|
| `0x001b63b8` | `0x001bc130` | `107` | `sub_001B63B8` | `sub_001BC0D8` | static 0x0032bedc (.sbss) shared by sub_001B63B8..sub_001B8F68 |
| `0x00163760` | `0x0016ce80` | `102` | `sub_00163760` | `sub_0016CC10` | static 0x01b17380 (.bss) shared by sub_00163760..sub_00163F20 |
| `0x001caa80` | `0x001d4b60` | `98` | `sub_001CAA80` | `sub_001D3FF8` | .bss address order: 0x01ccbd00 used before 0x003efff0 finishes |
| `0x001381a8` | `0x0013ecf8` | `87` | `sub_001381A8` | `sub_0013EC08` | static 0x0032be3c (.sbss) shared by sub_001381A8..sub_0013EC08 |
| `0x0019dfa0` | `0x001a7108` | `80` | `sub_0019DFA0` | `sub_001A6E58` | static 0x01c80ca0 (.bss) shared by sub_0019DFA0..sub_001A1728 |
| `0x00116870` | `0x00121da0` | `65` | `sub_00116870` | `sub_00121778` | static 0x0179da20 (.bss) shared by sub_00116870..sub_00119D20 |
| `0x001da880` | `0x001e03e0` | `55` | `sub_001DA880` | `sub_001E0378` | static 0x0032bf30 (.sbss) shared by sub_001DA880..sub_001E0378 |
| `0x001aaef8` | `0x001aed38` | `51` | `sub_001AAEF8` | `sub_001AEC90` | static 0x01c81e40 (.bss) shared by sub_001AAEF8..sub_001ACE08 |
| `0x0010e820` | `0x00115008` | `27` | `sub_0010E820` | `sub_001145F8` | static 0x00ff0010 (.bss) shared by sub_0010E820..sub_001145F8 |
| `0x0018d190` | `0x0018e0c0` | `27` | `sub_0018D190` | `sub_0018E060` | static 0x0032be50 (.sbss) shared by sub_0018D190..sub_0018E060 |
| `0x00195ed8` | `0x0019b368` | `22` | `sub_00195ED8` | `sub_001997D8` | static 0x0032be74 (.sbss) shared by sub_00195ED8..sub_001997D8 |
| `0x001a7808` | `0x001a96e0` | `20` | `sub_001A7808` | `sub_001A9670` | static 0x0032bea8 (.sbss) shared by sub_001A7808..sub_001A8DA0 |
| `0x00103838` | `0x001064c0` | `18` | `sub_00103838` | `sub_00106160` | static 0x0177d300 (.bss) shared by sub_00103838..sub_00103AB0 |
| `0x0016ce80` | `0x0016f0e0` | `18` | `sub_0016CE80` | `sub_0016EF98` | static 0x0032be4c (.sbss) shared by sub_0016CE80..sub_0016D958 |
| `0x001d67d8` | `0x001d8c20` | `15` | `sub_001D67D8` | `sub_001D8AB8` | static 0x01ccee00 (.bss) shared by sub_001D67D8..sub_001D8AB8 |
| `0x00160168` | `0x001616c8` | `14` | `sub_00160168` | `sub_001614E0` | .rodata address order: 0x003255a0 used before 0x00325588 finishes |
| `0x0019c018` | `0x0019df80` | `13` | `sub_0019C018` | `sub_0019DF50` | static 0x0032be90 (.sbss) shared by sub_0019C018..sub_0019D818 |
| `0x001b4b28` | `0x001b63b8` | `11` | `sub_001B4B28` | `sub_001B6110` | static 0x01c84d00 (.bss) shared by sub_001B4B28..sub_001B55D0 |
| `0x001a7188` | `0x001a7688` | `10` | `sub_001A7188` | `sub_001A7650` | static 0x0032bea0 (.sbss) shared by sub_001A7188..sub_001A7650 |
| `0x001b09a8` | `0x001b1210` | `8` | `sub_001B09A8` | `sub_001B1170` | static 0x01c84a40 (.bss) shared by sub_001B09A8..sub_001B0E88 |

## 3. Original FromSoftware Retail Bugs Mapped to PAL (`SLES_509.20` <-> `SLUS_203.18`)

| Bug Title (`RETAIL_BUGS.md`) | PAL VA (`SLES_509.20`) | US VA (`SLUS_203.18`) | Function / Source | Runtime Effect |
|---|---|---|---|---|
