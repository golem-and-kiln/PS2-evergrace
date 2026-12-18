#include "common.h"
#include "script/select_slot_upload.h"

void EgScript_SelectRenderSlot(s32 slot_index) {
    s8 prev_slot = (s8)(g_egscript_render_buffer_config.reserved_flags & 0xFFU);
    s32 i;

    for (i = 0; i < 5; i++) {
        if (prev_slot == i) {
            EgCore_ScrollModelUvCoords(
                g_egscript_render_bank.transform_block,
                0,
                -(g_egscript_render_bank.slot_step_shifts[i] * 4)
            );
            break;
        }
    }

    g_egscript_render_bank.active_target->active_param = g_egscript_render_bank.slot_params[slot_index];
    EgCore_ScrollModelUvCoords(
        g_egscript_render_bank.transform_block,
        0,
        g_egscript_render_bank.slot_step_shifts[slot_index] * 4
    );
    g_egscript_render_buffer_config.reserved_flags =
        (u16)((g_egscript_render_buffer_config.reserved_flags & 0xFF00U) | ((u8)slot_index));
}

void EgScript_UploadVramTextures(void) {
    EgScriptVramPacket *packet;

    EgUtil_StartCdRead(2, g_egcore_draw_pool_cursor, 0, 0x200);
    EgUtil_PollCdStream(1);

    packet = (EgScriptVramPacket *)(u64)g_egcore_draw_pool_cursor;
    EgField_AdvancePacketChainA(packet->payload, packet->data_size);

    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[0], 0x1C40, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[1], 0x2640, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[2], 0x1A40, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[4], 0x21C0, 0, 0, 0x100, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[5], 0x2240, 0, 0, 0x800, 0x20, 0);
}
