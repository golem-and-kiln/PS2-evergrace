# Evergrace — Upfront PS2 Hardware & Call-Graph Atlas (`HARDWARE_ATLAS.md`)

- **Boot ELF:** `SLUS_200.16` (Entry `0x00100008`, `$gp = 0x00332470`)
- **Functions Indexed:** `2,346` (analyzed in `0.182s`)
- **Data Function-Pointer Tables Indexed:** `275`
- **Static Hardware/DMA Hazards Flagged:** `1`

## 1. Flagged Static Hardware / DMA Hazards

| Function | Name | Hazard Signature |
| :--- | :--- | :--- |
| `0x0010b1d8` | `sub_0010B1D8` | `DMA_SOURCE_CHAIN_NONZERO_QWC(ch=GIF, chcr=0x105, tadr=unset_or_dyn, init_tag_id=0)` |

## 2. Direct Hardware & MMIO Touchpoints

| Hardware Group | Functions Touching MMIO |
| :--- | :--- |
| `DMAC_CTRL` (`7`) | `0x001b0e88` (sub_001B0E88), `0x001c2558` (sceSifInitCmd), `0x001c2c70` (sceDmaReset), `0x001c2d60` (sceDmaPutEnv), `0x001c2f70` (sceDmaPutStallAddr), `0x001d02a8` (_ch3dmaCSC), `0x001d0358` (_doCSC2) |
| `DMA_FROMIPU` (`12`) | `0x001b1f18` (sub_001B1F18), `0x001b2568` (sub_001B2568), `0x001b2668` (sub_001B2668), `0x001c9d78` (sceMpegInit), `0x001ca9c8` (_clearEach), `0x001cd250` (_waitBdecOut), `0x001cdbd8` (_decMB0), `0x001d01c8` (_doCSC) _(+4 more)_ |
| `DMA_FROMSPR` (`1`) | `0x001cfaf8` (_cpr8) |
| `DMA_GIF` (`43`) | `0x001000c0` (sub_001000C0), `0x001012d0` (sub_001012D0), `0x001015a0` (sub_001015A0), `0x00101650` (sub_00101650), `0x001020e0` (sub_001020E0), `0x001021f0` (sub_001021F0), `0x001022e8` (sub_001022E8), `0x001023e8` (sub_001023E8) _(+35 more)_ |
| `DMA_SIF0` (`1`) | `0x001c2558` (sceSifInitCmd) |
| `DMA_TOIPU` (`17`) | `0x001b1f60` (sub_001B1F60), `0x001b1fd0` (sub_001B1FD0), `0x001b2148` (sub_001B2148), `0x001b2378` (sub_001B2378), `0x001b2568` (sub_001B2568), `0x001b2668` (sub_001B2668), `0x001b2988` (sub_001B2988), `0x001b2df8` (sub_001B2DF8) _(+9 more)_ |
| `DMA_TOSPR` (`4`) | `0x001ca9c8` (_clearEach), `0x001cb490` (_motionComp0), `0x001cd6e0` (_pictureData0), `0x001cfaf8` (_cpr8) |
| `DMA_VIF1` (`5`) | `0x00101fb0` (sub_00101FB0), `0x001064c0` (sub_001064C0), `0x001065b0` (sub_001065B0), `0x001bc6a0` (sceGsSyncPath), `0x001bcff0` (SCE::internal_sub_001BCFF0) |
| `GIF_CTRL` (`9`) | `0x001030e8` (sub_001030E8), `0x00121778` (sub_00121778), `0x00121da0` (sub_00121DA0), `0x00122010` (sub_00122010), `0x00193d10` (sub_00193D10), `0x001b55d0` (sub_001B55D0), `0x001bc280` (sceGsResetPath), `0x001bc6a0` (sceGsSyncPath) _(+1 more)_ |
| `GS_PRIV` (`5`) | `0x001b4748` (sub_001B4748), `0x001bc130` (sceGsResetGraph), `0x001bc548` (sceGsPutDispEnv), `0x001bc608` (sceGsSyncV), `0x001bcff0` (SCE::internal_sub_001BCFF0) |
| `INTC` (`2`) | `0x001be890` (VSync), `0x001be8c8` (VSync2) |
| `IPU` (`25`) | `0x001b2568` (sub_001B2568), `0x001b2668` (sub_001B2668), `0x001b2df8` (sub_001B2DF8), `0x001ca9c8` (_clearEach), `0x001cb168` (_setDefaultQM), `0x001cd228` (_ipuSetMPEG1), `0x001cd250` (_waitBdecOut), `0x001cdbd8` (_decMB0) _(+17 more)_ |
| `MMIO_OTHER` (`10`) | `0x001b1f18` (sub_001B1F18), `0x001b1f60` (sub_001B1F60), `0x001bc280` (sceGsResetPath), `0x001bcff0` (SCE::internal_sub_001BCFF0), `0x001bf6c8` (kputchar), `0x001c4368` (sceDevVif0PutFifo), `0x001c46f0` (sceDevVif1PutFifo), `0x001c4750` (sceDevVif1GetFifo) _(+2 more)_ |
| `SPR` (`6`) | `0x00115108` (sub_00115108), `0x0011c738` (sub_0011C738), `0x00122bf0` (sub_00122BF0), `0x00122e38` (sub_00122E38), `0x00122ea8` (sub_00122EA8), `0x00193880` (sub_00193880) |
| `TIMER` (`3`) | `0x00108168` (sub_00108168), `0x001b0620` (sub_001B0620), `0x001b0670` (sub_001B0670) |
| `VIF_REGS` (`19`) | `0x001bc280` (sceGsResetPath), `0x001bc6a0` (sceGsSyncPath), `0x001bcff0` (SCE::internal_sub_001BCFF0), `0x001c4098` (sceDevVif0Reset), `0x001c40c0` (sceDevVif0Pause), `0x001c4128` (sceDevVif0Continue), `0x001c4168` (sceDevVif0PutErr), `0x001c4198` (sceDevVif0Sync) _(+11 more)_ |

## 3. Indirect `JALR` Dispatch Tables Resolved

| Caller | Name | Table Address | Targets |
| :--- | :--- | :--- | :--- |
| `0x00106650` | `sub_00106650` | `0x003232d4` | `0x0010676c` (sub_0010676C), `0x0010676c` (sub_0010676C) |
| `0x00106778` | `sub_00106778` | `0x003232f4` | `0x001068e0` (sub_001068E0), `0x001068e0` (sub_001068E0) |
| `0x00118cd0` | `sub_00118CD0` | `0x003233f4` | `0x001191a0` (sub_001191A0) |
| `0x001191a0` | `sub_001191A0` | `0x00323474` | `0x00119bc8` (sub_00119BC8), `0x00119be0` (sub_00119BE0) |
| `0x00119be0` | `sub_00119BE0` | `0x00323490` | `0x00119cc0` (sub_00119CC0), `0x00119ca8` (sub_00119CA8) |
| `0x0011e170` | `sub_0011E170` | `0x00323554` | `0x0011e400` (sub_0011E400), `0x0011e400` (sub_0011E400) |
| `0x0011e458` | `sub_0011E458` | `0x00323584` | `0x0011e530` (sub_0011E530), `0x0011e530` (sub_0011E530) |
| `0x0011e530` | `sub_0011E530` | `0x003235b0` | `0x0011e568` (sub_0011E568), `0x0011e5a0` (sub_0011E5A0), `0x0011e584` (sub_0011E584), `0x0011e568` (sub_0011E568), `0x0011e568` (sub_0011E568), `0x0011e5a0` (sub_0011E5A0) _(+4 more)_ |
| `0x00124cf8` | `sub_00124CF8` | `0x001e5520` | `0x00129328` (sub_00129328), `0x001293b8` (sub_001293B8), `0x00129460` (sub_00129460), `0x001294e8` (sub_001294E8), `0x001295d0` (sub_001295D0) |
| `0x001382c8` | `sub_001382C8` | `0x001e6390` | `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240), `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240), `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240) _(+26 more)_ |
| `0x00138520` | `sub_00138520` | `0x001e6390` | `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240), `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240), `0x0013f2b8` (sub_0013F2B8), `0x0013f240` (sub_0013F240) _(+26 more)_ |
| `0x00139ac0` | `sub_00139AC0` | `0x003236e4` | `0x00139c60` (sub_00139C60) |
| `0x0013aec0` | `sub_0013AEC0` | `0x00323704` | `0x0013af68` (sub_0013AF68), `0x0013af78` (sub_0013AF78), `0x0013af88` (sub_0013AF88), `0x0013af98` (sub_0013AF98) |
| `0x0013d288` | `sub_0013D288` | `0x00323764` | `0x0013d350` (sub_0013D350), `0x0013d380` (sub_0013D380), `0x0013d3b0` (sub_0013D3B0), `0x0013d3b0` (sub_0013D3B0) |
| `0x0013eac8` | `sub_0013EAC8` | `0x00323784` | `0x0013eb00` (sub_0013EB00), `0x0013eb08` (sub_0013EB08), `0x0013eb10` (sub_0013EB10), `0x0013eb18` (sub_0013EB18), `0x0013eb20` (sub_0013EB20), `0x0013eb28` (sub_0013EB28) _(+24 more)_ |
| `0x0013f2b8` | `sub_0013F2B8` | `0x001ecc90` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x0013f3f0` | `sub_0013F3F0` | `0x001eccd0` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x0013f7a0` | `sub_0013F7A0` | `0x001ecd10` | `0x0013fd08` (sub_0013FD08), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ff18` (sub_0013FF18), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00140168` | `sub_00140168` | `0x001ecd50` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x0013ca88` (sub_0013CA88), `0x0014b5a0` (sub_0014B5A0), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x00140560` | `sub_00140560` | `0x001ecdd8` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x00140940` (sub_00140940), `0x00140a28` (sub_00140A28), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00140f28` | `sub_00140F28` | `0x00323844` | `0x001412f8` (sub_001412F8), `0x00141300` (sub_00141300), `0x00141308` (sub_00141308), `0x00141320` (sub_00141320) |
| `0x00141320` | `sub_00141320` | `0x001ece18` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00141860` | `sub_00141860` | `0x001ece58` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x0013ca88` (sub_0013CA88), `0x0014b5a0` (sub_0014B5A0), `0x0014b698` (sub_0014B698) _(+11 more)_ |
| `0x00141ec8` | `sub_00141EC8` | `0x001ecee8` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x00142010` (sub_00142010), `0x0013ca88` (sub_0013CA88), `0x00142190` (sub_00142190), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x00142348` | `sub_00142348` | `0x001ecf70` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x0013ca88` (sub_0013CA88), `0x0014b5a0` (sub_0014B5A0), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x00142858` | `sub_00142858` | `0x001ecff8` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x0013ca88` (sub_0013CA88), `0x0014b5a0` (sub_0014B5A0), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x001429a0` | `sub_001429A0` | `0x001ed080` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x0013ca88` (sub_0013CA88), `0x0014b5a0` (sub_0014B5A0), `0x0014b698` (sub_0014B698) _(+11 more)_ |
| `0x00142fc8` | `sub_00142FC8` | `0x001ed110` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x001434a0` | `sub_001434A0` | `0x001ed150` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00143770` | `sub_00143770` | `0x001ed190` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0014b468` (sub_0014B468), `0x00143a18` (sub_00143A18), `0x001438e8` (sub_001438E8), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x00143fe8` | `sub_00143FE8` | `0x001ed218` | `0x00144120` (sub_00144120), `0x00144278` (sub_00144278), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00144458` | `sub_00144458` | `0x001ed258` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00144780` | `sub_00144780` | `0x001ed298` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00144ab0` | `sub_00144AB0` | `0x001ed2d8` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00144fd0` | `sub_00144FD0` | `0x001ed318` | `0x00145240` (sub_00145240), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x001452a0` (sub_001452A0), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x001454f8` | `sub_001454F8` | `0x001ed358` | `0x001456d8` (sub_001456D8), `0x00145740` (sub_00145740), `0x00145818` (sub_00145818), `0x001459a8` (sub_001459A8), `0x00145af0` (sub_00145AF0), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00145d18` | `sub_00145D18` | `0x001ed398` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x0013ca10` (sub_0013CA10), `0x0013ca88` (sub_0013CA88), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x00146198` | `sub_00146198` | `0x001ed3d8` | `0x0013c770` (sub_0013C770), `0x00146578` (sub_00146578), `0x001465e0` (sub_001465E0), `0x00146730` (sub_00146730), `0x0013cb18` (sub_0013CB18), `0x0013cd30` (sub_0013CD30) _(+10 more)_ |
| `0x001468c8` | `sub_001468C8` | `0x001ed418` | `0x0013c770` (sub_0013C770), `0x0013c978` (sub_0013C978), `0x00146a30` (sub_00146A30), `0x00146bb0` (sub_00146BB0), `0x00146cc0` (sub_00146CC0), `0x0014b698` (sub_0014B698) _(+10 more)_ |
| `0x001474d0` | `sub_001474D0` | `0x001ed4e4` | `0x001479d8` (sub_001479D8), `0x0014b920` (sub_0014B920), `0x001478b8` (sub_001478B8), `0x0014ba10` (sub_0014BA10) |
