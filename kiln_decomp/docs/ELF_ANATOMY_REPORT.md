# PS2 MIPS R5900 ELF Anatomy Report — `SLUS_200.16`

- **SHA-256:** `c98a0fb7504403a6345ad87925a356ee80fbe0783310f30f20e0c9cbcdcb165b`
- **File Size:** `2,291,488` bytes
- **Entry Point (`e_entry`):** `0x00100008`
- **Global Pointer (`$gp`):** `0x00332470` *(via .reginfo (ri_gp_value))*
- **ELF Flags (`e_flags`):** `0x20924001`
- **Embedded Symbol Table:** `Stripped retail ELF`
- **Fast MIPS Stack-Prologue Count (`addiu $sp, $sp, -N`):** `~1,515` functions

## 1. Loadable Program Segments (`PT_LOAD`)

| # | Virtual Address | File Offset | File Size | Mem Size | Perms |
| :---: | :---: | :---: | ---: | ---: | :---: |
| 0 | `0x00100000` | `0x00001000` | `2,276,833` | `29,159,392` | `RWX` |

## 2. ELF Section Headers

| # | Name | Virtual Address | File Offset | Size (Bytes) |
| :---: | :--- | :---: | :---: | ---: |
| 1 | `.text` | `0x00100000` | `0x00001000` | `918,496` |
| 2 | `.vutext` | `0x001e03e0` | `0x000e13e0` | `0` |
| 3 | `.reginfo` | `0x001e03e0` | `0x0022ce4c` | `24` |
| 4 | `.data` | `0x001e0400` | `0x000e1400` | `1,312,816` |
| 5 | `.vudata` | `0x00320c30` | `0x00221c30` | `9,072` |
| 6 | `.rodata` | `0x00323000` | `0x00224000` | `29,800` |
| 7 | `.lit4` | `0x0032a480` | `0x0022b480` | `3,756` |
| 8 | `.sdata` | `0x0032b380` | `0x0022c380` | `2,657` |
| 9 | `.sbss` | `0x0032be00` | `0x0022ce00` | `308` |
| 10 | `.bss` | `0x0032bf80` | `0x0022ce4c` | `26,882,144` |
| 11 | `.vubss` | `0x01ccefe0` | `0x0022ce4c` | `0` |
| 12 | `.DVP.ovlytab` | `0x01ccefe0` | `0x0022ce64` | `84` |
| 13 | `.DVP.ovlystrtab` | `0x01ccefe0` | `0x0022ceb8` | `246` |
| 14 | `.DVP.overlay..0x0.3351863.22.0` | `0x00000000` | `0x0022cfae` | `2,048` |
| 15 | `.DVP.overlay..unknvma.3874719.384.1` | `0x00000000` | `0x0022d7ae` | `2,048` |
| 16 | `.DVP.overlay..unknvma.3874719.678.2` | `0x00000000` | `0x0022dfae` | `2,048` |
| 17 | `.DVP.overlay..unknvma.3874719.1049.3` | `0x00000000` | `0x0022e7ae` | `2,048` |
| 18 | `.DVP.overlay..unknvma.3874719.1374.4` | `0x00000000` | `0x0022efae` | `504` |
| 19 | `.DVP.overlay..0x3000.3351863.48.5` | `0x00000000` | `0x0022f1a6` | `96` |
| 20 | `.DVP.overlay..0x3100.3351863.74.6` | `0x00000000` | `0x0022f206` | `48` |
| 21 | `.shstrtab` | `0x00000000` | `0x0022f236` | `377` |

## 3. Detected Sony EE SDK & Middleware Quarantine Markers

`_start`, `cri`, `printf`, `sceCd`, `sceGs`, `sceMpeg`, `sceSif`

## 4. Sample Disc & Asset Reference Strings

- `cdrom0:\IOPRP165.IMG;1`
- `cdrom0:\EG\IOP\SIO2MAN.IRX`
- `cdrom0:\EG\IOP\PADMAN.IRX`
- `cdrom0:\EG\IOP\LIBSD.IRX`
- `cdrom0:\EG\IOP\MODHSYN.IRX`
- `cdrom0:\EG\IOP\MODMIDI.IRX`
- `cdrom0:\EG\IOP\FSIOPSND.IRX`
- `cdrom0:\EG\IOP\MCMAN.IRX`
- `cdrom0:\EG\IOP\MCSERV.IRX`
- `cdrom0:\EG\IOP\SDRDRV.IRX`
- `cdrom0:%s;1`
- `libmc: too old release of mcserv.irx`
- `libmc: too old release of mcman.irx`
- `.data`
