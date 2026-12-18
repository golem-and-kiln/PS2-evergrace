# Bootstrap Report — Evergrace (`SLUS_200.16`)

- **Mode:** `semantic`
- **Boot ELF:** `baserom/SLUS_200.16` (`0x00100008`, `_gp=0x00332470`)
- **ROM bytes (`PT_LOAD`):** `baserom/evergrace.rom` (`2,276,833` B, SHA-1 `614b9a5740868b40d980bdd7c2de4fdaf233500a`)
- **IOPRP:** IOPRP165.IMG
- **Target Compiler:** stripped/unknown
- **Pre-seeded symbols:** `534` (`symtab=0`, `klib=137`, `sdk22=278`, `sdk_ico=312`, `fromsoft=68`)
- **Middleware:** none

## Next Steps
1. Split with `splat split config/evergrace.us.yaml` (when lifting ASM).
2. Run `python tools/decomp_tools.py namepack --top 25` to rank highest-signal unnamed functions.
3. Run `python tools/decomp_tools.py fields --all-globals --top 20` to inspect multi-field structs.
4. Run `python tools/decomp_tools.py fnpack <func> --with-m2c` to draft C99 in `src/game/`.
5. Run `python tools/decomp_tools.py verify --observer` to lint, Clang-check, and update Decomp Observer.
