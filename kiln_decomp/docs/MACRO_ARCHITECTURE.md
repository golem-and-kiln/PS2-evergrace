# Evergrace — PS2 Macro Architecture Atlas

- **Total Recompiled Functions:** `2,302`
- **FromSoftware / Studio Engine Functions:** `1,730` (`754.6 KB` MIPS code)
- **Quarantined Sony SCE SDK + CRT:** `572` (`459` SCE SDK + `113` CRT)
- **`$gp` Global Variables Indexed:** `1,149` (base `0x00332470`)
- **Guest-RAM `$a0` Struct Fields Reconstructed:** `143`

## Subsystem Breakdown

| Subsystem | Functions | Verified / Promoted | MIPS Code Size |
| :--- | ---: | ---: | ---: |
| `RPG_Params_Menus` | `586` | `0` | `115.8 KB` |
| `Combat_Entities_AI` | `534` | `0` | `343.3 KB` |
| `GS_VU1_Renderer` | `438` | `0` | `194.6 KB` |
| `Math_Vector_MMI` | `118` | `0` | `70.4 KB` |
| `Core_Engine_Loop` | `49` | `1` | `27.5 KB` |
| `Player_Camera_Input` | `3` | `0` | `0.3 KB` |
| `Memory_Save_MC` | `2` | `0` | `2.8 KB` |
