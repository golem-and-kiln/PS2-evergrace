#ifndef EG_SCRIPT_SELECT_SLOT_UPLOAD_H
#define EG_SCRIPT_SELECT_SLOT_UPLOAD_H

#include "common.h"
#include "script/slot_state_tag.h"

typedef struct EgScriptRenderTargetEntry {
    u8 header_bytes[0x30];
    u32 active_param;
} EgScriptRenderTargetEntry;

typedef struct EgScriptRenderBank {
    u32 slot_params[6];
    s8 slot_step_shifts[16];
    u8 transform_block[0x150];
    EgScriptRenderTargetEntry *active_target;
} EgScriptRenderBank;

typedef struct EgScriptVramPacket {
    u32 data_size;
    u32 reserved_04;
    u32 reserved_08;
    u32 reserved_0c;
    u8 payload[16];
} EgScriptVramPacket;

extern EgScriptRenderBank g_egscript_render_bank;
extern u32 g_egscript_vram_texture_handles[6];

extern void EgBoot_DownloadGsTexture(
    u32 texture_handle,
    s32 vram_addr,
    s32 offset_x,
    s32 offset_y,
    s32 width,
    s32 psm,
    s32 flags
);
extern void EgCore_ScrollModelUvCoords(u8 *transform_block, s32 axis_flags, s32 delta);
extern void EgField_AdvancePacketChainA(u8 *payload, u32 data_size);
extern void EgUtil_StartCdRead(s32 channel, u32 buffer_addr, s32 mode, s32 transfer_size);

void EgScript_SelectRenderSlot(s32 slot_index);
void EgScript_UploadVramTextures(void);

#endif /* EG_SCRIPT_SELECT_SLOT_UPLOAD_H */
