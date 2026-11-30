# Evergrace — RDRAM Memory-Location Passthrough Atlas

- **Boot ELF:** `SLUS_200.16` | **`$gp` Base:** `0x00332470`
- **Indexed `$gp` Scalar Globals:** `205` | **Indexed RDRAM Singletons:** `422` | **Curated Semantic Locations:** `35`
- **C++20 Passthrough Header:** [`../include/kf4/kf4_rdram_passthrough.h`](../include/kf4/kf4_rdram_passthrough.h)
- **Machine-Readable Index:** [`RDRAM_PASSTHROUGH_ATLAS.json`](RDRAM_PASSTHROUGH_ATLAS.json)

## 1. Curated & High-Traffic RDRAM Singletons (`0x00240000 .. 0x01FFFFFF`)

| Guest Address | Name | Inferred / Verified Type | Subsystem | R / W / Addr | Top Readers / Writers | Semantic Purpose |
| :---: | :--- | :---: | :---: | :---: | :--- | :--- |
| `0x00348ED0` | `g_WorldEventFlagsBuffer` | `uint8_t[8192]` | `World_State_Flags` | `0/0/0` | `` | 8 KB bitfield/byte array storing world switches, doors, chests & boss flags |
| `0x00369970` | `g_SaveDataStagingBuffer` | `uint8_t[0x15400]` | `Save_MemoryCard` | `0/0/0` | `` | 87,040-byte checksummed /BESLES-50920 savegame staging buffer |
| `0x00389970` | `g_BgmStreamController` | `KF4BgmController` | `Audio_SPU2_IOP` | `0/0/0` | `` | 0x28-byte FSIOPSND.IRX BGM sequence transition controller (+0x10 active, +0x14 queued) |
| `0x00389A58` | `g_ActiveMapZoneResource` | `uint32_t` | `World_Disc_Streaming` | `0/0/0` | `` | Active map zone resource pointer & automap state |
| `0x0038C490` | `g_GameSessionController` | `KF4SessionController` | `Core_Engine_Loop` | `0/0/0` | `` | Master game session & modal state controller (+0x24 modal/menu/warp state) |
| `0x0038C560` | `g_ActiveMapSlotTable` | `KF4MapSlot[2]` | `World_Disc_Streaming` | `0/0/0` | `` | Dual-slot active .map streaming table |
| `0x0038C568` | `g_ActiveMapHeaderPtr` | `uint32_t` | `World_Disc_Streaming` | `0/0/0` | `` | Active .map header pointer (+0x60..+0x6C initial spawn XYZ + yaw) |
| `0x003E6600` | `g_EnemyAiBehaviorTable` | `uint32_t[]` | `Combat_Entities_AI` | `0/0/0` | `` | Monster/NPC .chr AI behavior vtable/class table |
| `0x003EEDD0` | `g_PositionalSfxEmitterPool` | `KF4SfxEmitter[128]` | `Audio_SPU2_IOP` | `0/0/0` | `` | 128 positional 3D sound effect emitters |
| `0x003FE5D0` | `g_Vu1CompositeViewProjMatrix` | `float[4][4]` | `GS_VU1_Renderer` | `0/0/0` | `` | Composite 4x4 View*Proj matrix built via sceVu0MulMatrix and uploaded to VU1 VF01..VF04 |
| `0x00413740` | `g_PlayerCharData` | `KF4PlayerCharData` | `Player_Camera_Input` | `0/0/0` | `` | Global player character state (pos XYZ, rot yaw/pitch, HP/MP, stamina, 10 equips, gold, exp, level) |
| `0x00413FB8` | `g_PlayerInventorySlots` | `uint16_t[]` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Player inventory item slot array (sorted/filtered against g_ItemEquipParamSheet) |
| `0x00420890` | `g_ItemEquipParamSheet` | `uint32_t` | `Data_Params_Reflection` | `0/0/0` | `` | Loaded param/item_*.prm equipment parameter sheet |
| `0x00425C30` | `g_MenuPanelNodeRing` | `KF4MenuPanelNode[5]` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Five 0x50-byte doubly-linked menu panel nodes (0x00425C30..0x00425D70) |
| `0x00431920` | `g_IniReflectionTable` | `KF4IniReflectionEntry[29]` | `Data_Params_Reflection` | `0/0/0` | `` | 29-entry Shift-JIS .ini key-to-setter reflection table |
| `0x004325D0` | `g_BootMenuGsDBuffDc` | `sceGsDBuffDc` | `GS_VU1_Renderer` | `0/0/0` | `` | Boot/Title/Language 640x256 double-buffer descriptor |
| `0x00438330` | `g_MapSlotBufferAllocTable` | `uint32_t[]` | `World_Disc_Streaming` | `0/0/0` | `` | RDRAM arena allocation table for dual .map streaming slots |
| `0x004383E0` | `g_ViewScreenMatrix` | `float[4][4]` | `Player_Camera_Input` | `0/0/0` | `` | Camera view-to-screen projection matrix (Mat4x4f) |
| `0x00438520` | `g_WorldToScreenMatrix` | `float[4][4]` | `Player_Camera_Input` | `0/0/0` | `` | Combined world-to-screen matrix (Mat4x4f) |
| `0x004386E0` | `g_CameraState` | `KF4CameraState` | `Player_Camera_Input` | `0/0/0` | `` | Active first-person camera pose, position, yaw/pitch, walk bob & FOV state |
| `0x00438E60` | `g_DungeonGsDBuffDc` | `sceGsDBuffDc` | `GS_VU1_Renderer` | `0/0/0` | `` | Active 3D dungeon gameplay sceGsDBuffDc double-buffer descriptor |
| `0x00441CB0` | `g_ResidentVU1ShaderA_Map` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 0 (VMA 0x0000, 292 insns): Static .map & .omd world shader |
| `0x00442600` | `g_ResidentVU1ShaderB_Kick` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 1 (VMA 0x13B0, 8 insns): Minimal state kick stub |
| `0x00442670` | `g_ResidentVU1ShaderC_Skin` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 2 (VMA 0x1400, 560 insns): Skinned .chr & .arm shader |
| `0x00443820` | `g_ResidentVU1ShaderD_Fx` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 3 (VMA 0x2D00, 164 insns): Magic projectile & translucent FX shader |
| `0x00443D70` | `g_ResidentVU1ShaderE_Phong` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 4 (VMA 0x3800, 206 insns): Specular / environment-mapped shader |
| `0x0044D4C8` | `g_gpVif1ActiveBufferIdx` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Double-buffered VIF1 DMA command ring index (0 or 1), $gp - 0x63A8 |
| `0x0044DD98` | `g_gpVif1ChainHeadPtrs` | `uint32_t[2]` | `GS_VU1_Renderer` | `0/0/0` | `` | Per-buffer VIF1 DMA source-chain head pointers, $gp - 0x5AD8 |
| `0x0044DDA0` | `g_gpVif1ChainTailPtrs` | `uint32_t[2]` | `GS_VU1_Renderer` | `0/0/0` | `` | Per-buffer VIF1 DMA source-chain tail write cursors, $gp - 0x5AD0 |
| `0x0044DDAC` | `g_gpVif1DmaBusyFlag` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Non-zero while VIF1 -> VU1 -> GS FINISH chain is in flight, $gp - 0x5AC4 |
| `0x0044DDBC` | `g_gpVif1SubmissionDisabled` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Non-zero suppresses VIF1 DMA chain submission in 0x00108698, $gp - 0x5AB4 |
| `0x0044E300` | `g_CdArchiveStreamHandles` | `KF4CdStreamHandle[2]` | `World_Disc_Streaming` | `0/0/0` | `` | Two 0x2C-byte DVD LSN stream handles for DATA/KF4_*.DAT (sceCdSeek/sceCdRead) |
| `0x004556B0` | `g_DialogSubtitleController` | `KF4DialogController` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Subtitle & NPC dialog box state controller |
| `0x00471AD0` | `g_DynamicHeapArenaAllocator` | `KF4HeapArena` | `Memory_Heap_Allocator` | `0/0/0` | `` | Master dynamic RDRAM heap arena descriptor (~26.6 MB pool) |
| `0x005C64A0` | `g_FsiopsndCommandRingBuffer` | `uint32_t[]` | `Audio_SPU2_IOP` | `0/0/0` | `` | EE -> IOP SIF DMA command staging buffer for FSIOPSND.IRX sound driver |
| `0x01CC6EC0` | `g_RPG_01CC6EC0` | `uint32_t` | `RPG_Params_Menus` | `93/194/51` | `sub_001BBD20, sub_001BBA98, sub_001BBD20` | Auto-recovered static singleton |
| `0x0031A300` | `g_GS_0031A300` | `uint8_t` | `GS_VU1_Renderer` | `203/21/86` | `sub_0016CA98, sub_001A3108, sub_0019FCC0` | Auto-recovered static singleton |
| `0x00319598` | `g_GS_00319598` | `uint32_t` | `GS_VU1_Renderer` | `209/0/5` | `sub_0015E928, sub_0015AF78` | Auto-recovered static singleton |
| `0x00317EE8` | `g_GS_00317EE8` | `uint8_t` | `GS_VU1_Renderer` | `75/62/23` | `sub_00192818, sub_00191D10, sub_00192818` | Auto-recovered static singleton |
| `0x0179DC20` | `g_Combat_0179DC20` | `uint8_t` | `Combat_Entities_AI` | `2/126/19` | `sub_0011D910, sub_00118978, sub_00119D20` | Auto-recovered static singleton |
| `0x00319590` | `g_RPG_00319590` | `uint32_t` | `RPG_Params_Menus` | `47/16/60` | `sub_001A7778, sub_00127228, sub_00157508` | Auto-recovered static singleton |
| `0x003196E0` | `g_RPG_003196E0` | `uint32_t` | `RPG_Params_Menus` | `27/36/19` | `sub_001A7EF0, sub_001A8A48, sub_001A7808` | Auto-recovered static singleton |
| `0x01CCA4C0` | `g_Sony_01CCA4C0` | `uint32_t` | `Sony_SCE_SDK` | `23/38/14` | `SCE::scePadSetMainMode, SCE::scePadPortOpen, SCE::scePadSetMainMode` | Auto-recovered static singleton |
| `0x0179DA20` | `g_Combat_0179DA20` | `uint8_t` | `Combat_Entities_AI` | `30/15/13` | `sub_00119D20, sub_001191A0, sub_00119D20` | Auto-recovered static singleton |
| `0x00325BD0` | `g_Combat_00325BD0` | `uint64_t` | `Combat_Entities_AI` | `38/0/19` | `sub_0017A610, sub_0017B228` | Auto-recovered static singleton |
| `0x01C85BC0` | `g_GS_01C85BC0` | `uint32_t` | `GS_VU1_Renderer` | `25/21/10` | `sub_001B55D0, sub_001B6110, sub_001B6110` | Auto-recovered static singleton |
| `0x01CCD880` | `g_Sony_01CCD880` | `uint32_t` | `Sony_SCE_SDK` | `2/29/16` | `SCE::sceMcGetInfo, SCE::sceMcWrite, SCE::sceMcGetInfo` | Auto-recovered static singleton |
| `0x003195E0` | `g_RPG_003195E0` | `int16_t` | `RPG_Params_Menus` | `15/16/14` | `sub_001A8DA0, sub_001A93A0, sub_001A93A0` | Auto-recovered static singleton |
| `0x0031FFF8` | `g_Sony_0031FFF8` | `uint32_t` | `Sony_SCE_SDK` | `16/7/20` | `SCE::_clearOnce, SCE::_pictureData0, SCE::_motionComp0` | Auto-recovered static singleton |
| `0x00325B30` | `g_Math_00325B30` | `uint64_t` | `Math_Vector_MMI` | `28/0/14` | `sub_00171B98, sub_00171F50` | Auto-recovered static singleton |
| `0x0031F8C0` | `g_Sony_0031F8C0` | `uint32_t` | `Sony_SCE_SDK` | `40/1/0` | `SCE::sceCdInit, SCE::sceCdReadChain, SCE::sceCdSearchFile` | Auto-recovered static singleton |
| `0x01CCD800` | `g_Sony_01CCD800` | `uint32_t` | `Sony_SCE_SDK` | `16/3/22` | `SCE::sceMcInit, SCE::sceMcInit, SCE::sceMcWrite` | Auto-recovered static singleton |
| `0x0031F9EC` | `g_Sony_0031F9EC` | `uint32_t` | `Sony_SCE_SDK` | `36/1/0` | `SCE::sceMpegCreate, SCE::_dispRefImageField, SCE::_waitBdecOut` | Auto-recovered static singleton |
| `0x01B17380` | `g_GS_01B17380` | `uint8_t` | `GS_VU1_Renderer` | `20/14/3` | `sub_00163770, sub_00163F20, sub_00163F20` | Auto-recovered static singleton |
| `0x01B17E28` | `g_GS_01B17E28` | `uint32_t` | `GS_VU1_Renderer` | `18/12/7` | `sub_00165630, sub_00165BF0, sub_00165630` | Auto-recovered static singleton |
| `0x002AA2F0` | `g_Combat_002AA2F0` | `uint8_t` | `Combat_Entities_AI` | `9/0/27` | `sub_0017A610, sub_0017C338` | Auto-recovered static singleton |
| `0x01CC6E30` | `g_RPG_01CC6E30` | `uint32_t` | `RPG_Params_Menus` | `10/19/7` | `sub_001B67A8, sub_001B6898, sub_001B6898` | Auto-recovered static singleton |
| `0x01CCD8B0` | `g_Sony_01CCD8B0` | `uint32_t` | `Sony_SCE_SDK` | `0/31/5` | `SCE::sceMcGetDir, SCE::sceMcSetFileInfo, SCE::sceMcGetDir` | Auto-recovered static singleton |
| `0x0031F910` | `g_Sony_0031F910` | `uint32_t` | `Sony_SCE_SDK` | `4/24/7` | `SCE::cd_callback, SCE::sceCdGetToc, SCE::cd_callback` | Auto-recovered static singleton |
| `0x0031FBAC` | `g_Sony_0031FBAC` | `uint32_t` | `Sony_SCE_SDK` | `33/2/0` | `SCE::_sequenceHeader, SCE::_pictureCodingExtension, SCE::_decMB0` | Auto-recovered static singleton |
| `0x003204C8` | `g_Sony_003204C8` | `uint32_t` | `Sony_SCE_SDK` | `17/17/1` | `SCE::sceMcOpen, SCE::sceMcMkdir, SCE::sceMcSync` | Auto-recovered static singleton |
| `0x0031B520` | `g_RPG_0031B520` | `uint8_t` | `RPG_Params_Menus` | `13/18/3` | `sub_001B06B8, sub_001B0690, sub_001B0790` | Auto-recovered static singleton |
| `0x01C84A40` | `g_RPG_01C84A40` | `uint32_t` | `RPG_Params_Menus` | `14/15/5` | `sub_001B0A10, sub_001B09A8, sub_001B0E88` | Auto-recovered static singleton |
| `0x003207C0` | `g_Compiler_003207C0` | `uint32_t` | `Compiler_CRT` | `12/6/12` | `CRT::_free_r, SCE::malloc_extend_top, SCE::malloc_extend_top` | Auto-recovered static singleton |
| `0x0179E0F0` | `g_Combat_0179E0F0` | `float` | `Combat_Entities_AI` | `17/2/11` | `sub_00135500, sub_00134F28, sub_00135500` | Auto-recovered static singleton |

## 2. High-Traffic `$gp`-Relative Globals (`.sdata` / `.sbss`)

| Guest Address | `$gp` Offset | Name | Type | Subsystem | R / W | Init Value | Top Functions |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: | :--- |
| `0x0032B3B8` | `-0x70B8` | `g_gp_gs_0032B3B8` | `uint32_t` | `GS_VU1_Renderer` | `263/67` | `0x00000000` | `sub_0010B338, sub_0010C4B0, sub_0010B338` |
| `0x0032B3EC` | `-0x7084` | `g_gp_gs_0032B3EC` | `uint32_t` | `GS_VU1_Renderer` | `144/111` | `0x00000000` | `sub_00127228, sub_0014F800, sub_00127228` |
| `0x0032B4E8` | `-0x6F88` | `g_gp_gs_0032B4E8` | `uint32_t` | `GS_VU1_Renderer` | `45/205` | `0x00000000` | `sub_00119D20, sub_0011B030, sub_0011B030` |
| `0x0032BE74` | `-0x65FC` | `g_gp_rpg_0032BE74` | `uint32_t` | `RPG_Params_Menus` | `244/1` | `0x00000000` | `sub_00195ED8, sub_001997D8, sub_00198918` |
| `0x0032B3D0` | `-0x70A0` | `g_gp_combat_0032B3D0` | `uint32_t` | `Combat_Entities_AI` | `224/18` | `0x00000000` | `sub_00163770, sub_001000C0, sub_0011C738` |
| `0x0032B3F0` | `-0x7080` | `g_gp_combat_0032B3F0` | `uint32_t` | `Combat_Entities_AI` | `106/124` | `0x00000000` | `sub_00120FB0, sub_00150A10, sub_0014F800` |
| `0x0032B390` | `-0x70E0` | `g_gp_gs_0032B390` | `uint32_t` | `GS_VU1_Renderer` | `3/0` | `0x70001000` | `sub_0010B338, sub_00116A80` |
| `0x0032B434` | `-0x703C` | `g_gp_combat_0032B434` | `uint32_t` | `Combat_Entities_AI` | `87/1` | `0x00000000` | `sub_00150A10, sub_00150A10, sub_00122FB0` |
| `0x0032BEDC` | `-0x6594` | `g_gp_rpg_0032BEDC` | `uint32_t` | `RPG_Params_Menus` | `82/1` | `0x00000000` | `sub_001B63B8, sub_001B6A18, sub_001B7C90` |
| `0x0032B718` | `-0x6D58` | `g_gp_combat_0032B718` | `uint32_t` | `Combat_Entities_AI` | `81/1` | `0x00000000` | `sub_0014F800, sub_00127228, sub_0017A610` |
| `0x0032B444` | `-0x702C` | `g_gp_combat_0032B444` | `uint32_t` | `Combat_Entities_AI` | `65/1` | `0x00000000` | `sub_00150A10, sub_0012BC38, sub_001045F8` |
| `0x0032B518` | `-0x6F58` | `g_gp_combat_0032B518` | `uint32_t` | `Combat_Entities_AI` | `55/11` | `0x00000000` | `sub_001ADE68, sub_001000C0, sub_001000C0` |
| `0x0032BE90` | `-0x65E0` | `g_gp_rpg_0032BE90` | `uint32_t` | `RPG_Params_Menus` | `55/1` | `0x00000000` | `sub_0019C140, sub_0019C220, sub_0019C5C0` |
| `0x0032BE78` | `-0x65F8` | `g_gp_combat_0032BE78` | `uint32_t` | `Combat_Entities_AI` | `53/1` | `0x00000000` | `sub_00195ED8, sub_001997D8, sub_00196398` |
| `0x0032BF18` | `-0x6558` | `g_gp_rpg_0032BF18` | `uint32_t` | `RPG_Params_Menus` | `28/10` | `0x00000000` | `sub_001B9518, sub_001B9688, sub_001BAE90` |
| `0x0032B3B4` | `-0x70BC` | `g_gp_core_0032B3B4` | `uint32_t` | `Core_Engine_Loop` | `33/3` | `0x00000000` | `sub_00103560, sub_00101090, sub_00103560` |
| `0x0032BE84` | `-0x65EC` | `g_gp_rpg_0032BE84` | `uint32_t` | `RPG_Params_Menus` | `29/1` | `0x00000000` | `sub_0019B5A8, sub_0019B698, sub_0019B5A8` |
| `0x0032B524` | `-0x6F4C` | `g_gp_gs_0032B524` | `uint32_t` | `GS_VU1_Renderer` | `28/1` | `0x00000000` | `sub_0014F5B8, sub_0016D958, sub_00127228` |
| `0x0032B42C` | `-0x7044` | `g_gp_combat_0032B42C` | `uint32_t` | `Combat_Entities_AI` | `27/1` | `0x00000000` | `sub_00150A10, sub_00150A10, sub_001040C0` |
| `0x0032B43C` | `-0x7034` | `g_gp_combat_0032B43C` | `uint32_t` | `Combat_Entities_AI` | `27/1` | `0x00000000` | `sub_00150A10, sub_001040C0, sub_00150A10` |
| `0x0032B520` | `-0x6F50` | `g_gp_gs_0032B520` | `uint32_t` | `GS_VU1_Renderer` | `11/16` | `0x00000000` | `sub_00161F68, sub_001000C0, sub_001000C0` |
| `0x0032B410` | `-0x7060` | `g_gp_combat_0032B410` | `uint32_t` | `Combat_Entities_AI` | `21/2` | `0x00000000` | `sub_001000C0, sub_0018E3B8, sub_00100B08` |
| `0x0032B418` | `-0x7058` | `g_gp_math_0032B418` | `uint32_t` | `Math_Vector_MMI` | `6/17` | `0x00000000` | `sub_001ADE68, sub_00138030, sub_00138030` |
| `0x0032B730` | `-0x6D40` | `g_gp_gs_0032B730` | `uint32_t` | `GS_VU1_Renderer` | `17/3` | `0x00000000` | `sub_0018D190, sub_0018E060, sub_001000C0` |
| `0x0032BE4C` | `-0x6624` | `g_gp_gs_0032BE4C` | `uint32_t` | `GS_VU1_Renderer` | `5/15` | `0x00000000` | `sub_0016D958, sub_0016CE80, sub_0016D958` |
| `0x0032B51C` | `-0x6F54` | `g_gp_rpg_0032B51C` | `uint32_t` | `RPG_Params_Menus` | `7/8` | `0x00000000` | `sub_001ADE68, sub_001000C0, sub_001000C0` |
| `0x0032BE94` | `-0x65DC` | `g_gp_rpg_0032BE94` | `uint8_t` | `RPG_Params_Menus` | `13/2` | `0x00000000` | `sub_001A1728, sub_001A09F8, sub_0019E5C0` |
| `0x0032B53C` | `-0x6F34` | `g_gp_gs_0032B53C` | `uint32_t` | `GS_VU1_Renderer` | `10/4` | `0x00000000` | `sub_00153A10, sub_001000C0, sub_001534B0` |
| `0x0032BD04` | `-0x676C` | `g_gp_combat_0032BD04` | `uint32_t` | `Combat_Entities_AI` | `10/4` | `0x00000000` | `sub_001A9D40, sub_001AA758, sub_00123EC0` |
| `0x0032BE9C` | `-0x65D4` | `g_gp_rpg_0032BE9C` | `uint32_t` | `RPG_Params_Menus` | `8/6` | `0x00000000` | `sub_001A71B8, sub_001A7650, sub_001A71B8` |
| `0x0032B3D4` | `-0x709C` | `g_gp_gs_0032B3D4` | `uint32_t` | `GS_VU1_Renderer` | `12/1` | `0x00000000` | `sub_00101BA0, sub_001000C0, sub_00153A10` |
| `0x0032B454` | `-0x701C` | `g_gp_rpg_0032B454` | `uint32_t` | `RPG_Params_Menus` | `11/2` | `0x00000000` | `sub_0014F800, sub_00151EB0, sub_0019E058` |
| `0x0032B514` | `-0x6F5C` | `g_gp_gs_0032B514` | `uint32_t` | `GS_VU1_Renderer` | `2/11` | `0x00000000` | `sub_00190C88, sub_001000C0, sub_001000C0` |
| `0x0032BD28` | `-0x6748` | `g_gp_combat_0032BD28` | `uint32_t` | `Combat_Entities_AI` | `11/2` | `0x00000000` | `sub_001A9D40, sub_001AA758, sub_00124F88` |
| `0x0032BE10` | `-0x6660` | `g_gp_combat_0032BE10` | `float` | `Combat_Entities_AI` | `10/3` | `0.0f` | `sub_0012BC38, sub_0012BC38, sub_0012D370` |
| `0x0032BE6C` | `-0x6604` | `g_gp_rpg_0032BE6C` | `uint32_t` | `RPG_Params_Menus` | `7/6` | `0x00000000` | `sub_00193BF0, sub_00193880, sub_00193880` |
| `0x0032B720` | `-0x6D50` | `g_gp_gs_0032B720` | `uint32_t` | `GS_VU1_Renderer` | `7/5` | `0x00000000` | `sub_001717D0, sub_001750F0, sub_001750F0` |
| `0x0032BCE4` | `-0x678C` | `g_gp_rpg_0032BCE4` | `uint32_t` | `RPG_Params_Menus` | `9/3` | `0x00000000` | `sub_001A7570, sub_001A7628, sub_001B06B8` |
| `0x0032BD00` | `-0x6770` | `g_gp_combat_0032BD00` | `uint32_t` | `Combat_Entities_AI` | `8/4` | `0x00000000` | `sub_001A9D40, sub_001AA758, sub_00123EC0` |
| `0x0032BE1C` | `-0x6654` | `g_gp_combat_0032BE1C` | `float` | `Combat_Entities_AI` | `10/2` | `0.0f` | `sub_0012EED8, sub_0012F908, sub_0012EED8` |
| `0x0032BEC0` | `-0x65B0` | `g_gp_rpg_0032BEC0` | `uint32_t` | `RPG_Params_Menus` | `8/4` | `0x00000000` | `sub_001AE458, sub_001AE4F0, sub_001AE4F0` |
| `0x0032BEC4` | `-0x65AC` | `g_gp_rpg_0032BEC4` | `uint32_t` | `RPG_Params_Menus` | `6/6` | `0x00000000` | `sub_001AE4F0, sub_001AE7C0, sub_001AE4F0` |
| `0x0032B3FC` | `-0x7074` | `g_gp_gs_0032B3FC` | `uint32_t` | `GS_VU1_Renderer` | `5/6` | `0x00000000` | `sub_0018FBB8, sub_001000C0, sub_0018FBB8` |
| `0x0032B48C` | `-0x6FE4` | `g_gp_math_0032B48C` | `float` | `Math_Vector_MMI` | `8/3` | `0.0f` | `sub_001520C0, sub_001520C0, sub_001040C0` |
| `0x0032BCF8` | `-0x6778` | `g_gp_combat_0032BCF8` | `uint32_t` | `Combat_Entities_AI` | `7/4` | `0x00000000` | `sub_001A9D40, sub_001AA758, sub_00123EC0` |
| `0x0032BEB4` | `-0x65BC` | `g_gp_rpg_0032BEB4` | `uint32_t` | `RPG_Params_Menus` | `6/5` | `0x00000000` | `sub_001AAFF0, sub_001AB4B0, sub_001AAFF0` |
| `0x0032B3BC` | `-0x70B4` | `g_gp_core_0032B3BC` | `uint32_t` | `Core_Engine_Loop` | `8/2` | `0x00000000` | `sub_00103560, sub_00103560, sub_0010B338` |
| `0x0032B478` | `-0x6FF8` | `g_gp_core_0032B478` | `uint32_t` | `Core_Engine_Loop` | `4/6` | `0x00000000` | `sub_001040C0, sub_001039A8, sub_001040C0` |
| `0x0032B4F4` | `-0x6F7C` | `g_gp_combat_0032B4F4` | `uint32_t` | `Combat_Entities_AI` | `8/2` | `0x00000000` | `sub_00122EA8, sub_0012D370, sub_0012E758` |
| `0x0032B6F8` | `-0x6D78` | `g_gp_core_0032B6F8` | `uint32_t` | `Core_Engine_Loop` | `9/1` | `0x00000000` | `sub_0016CE80, sub_00105BB8, sub_00127228` |
| `0x0032BCFC` | `-0x6774` | `g_gp_combat_0032BCFC` | `uint32_t` | `Combat_Entities_AI` | `6/4` | `0x00000000` | `sub_001A9D40, sub_001AA758, sub_00123EC0` |
| `0x0032BD1C` | `-0x6754` | `g_gp_combat_0032BD1C` | `uint32_t` | `Combat_Entities_AI` | `7/3` | `0x00000000` | `sub_00190D18, sub_001A9D40, sub_00123EC0` |
| `0x0032BED8` | `-0x6598` | `g_gp_rpg_0032BED8` | `uint32_t` | `RPG_Params_Menus` | `6/4` | `0x00000000` | `sub_001AEA80, sub_001AEA80` |
| `0x0032B388` | `-0x70E8` | `g_gp_core_0032B388` | `float` | `Core_Engine_Loop` | `8/1` | `512.0f` | `sub_001905E8, sub_00101108, sub_00164D28` |
| `0x0032B450` | `-0x7020` | `g_gp_combat_0032B450` | `float` | `Combat_Entities_AI` | `6/3` | `0.0f` | `sub_001229B0, sub_001229B0, sub_0012CD58` |
| `0x0032BEA8` | `-0x65C8` | `g_gp_rpg_0032BEA8` | `uint32_t` | `RPG_Params_Menus` | `3/6` | `0x00000000` | `sub_001A7808, sub_001A8BF0, sub_001A7808` |
| `0x0032B3AC` | `-0x70C4` | `g_gp_core_0032B3AC` | `float` | `Core_Engine_Loop` | `2/6` | `0.0f` | `sub_001524A0, sub_001761E8, sub_00101108` |
| `0x0032B3B0` | `-0x70C0` | `g_gp_core_0032B3B0` | `float` | `Core_Engine_Loop` | `2/6` | `0.0f` | `sub_001524A0, sub_001761E8, sub_00101108` |
| `0x0032B404` | `-0x706C` | `g_gp_core_0032B404` | `uint32_t` | `Core_Engine_Loop` | `3/5` | `0x00000000` | `sub_001000C0, sub_00101C28, sub_00101C28` |
| `0x0032B480` | `-0x6FF0` | `g_gp_gs_0032B480` | `uint32_t` | `GS_VU1_Renderer` | `6/2` | `0x00000000` | `sub_00103838, sub_001065B0, sub_00108A08` |
| `0x0032B6A0` | `-0x6DD0` | `g_gp_combat_0032B6A0` | `uint32_t` | `Combat_Entities_AI` | `7/1` | `0x00000000` | `sub_0014F5B8, sub_0014C138, sub_0014DBF8` |
| `0x0032BD40` | `-0x6730` | `g_gp_rpg_0032BD40` | `uint8_t` | `RPG_Params_Menus` | `0/2` | `0x00000000` | `sub_001AB838, sub_001AB8F0, sub_001AB918` |
| `0x0032BE3C` | `-0x6634` | `g_gp_combat_0032BE3C` | `uint32_t` | `Combat_Entities_AI` | `4/4` | `0x00000000` | `sub_001381A8, sub_00138D98, sub_00138D98` |
| `0x0032B398` | `-0x70D8` | `g_gp_core_0032B398` | `uint32_t` | `Core_Engine_Loop` | `0/0` | `0x70002800` | `sub_0010CDD0, sub_0010D570` |
| `0x0032B460` | `-0x7010` | `g_gp_rpg_0032B460` | `uint32_t` | `RPG_Params_Menus` | `3/4` | `0x00000000` | `sub_001000C0, sub_00196398, sub_001ABB58` |
