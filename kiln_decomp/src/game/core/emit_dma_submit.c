#include "core/emit_dma_submit.h"
#include <string.h>

static u32 egcore_w6_current_zbuf_page(void) {
    u64 zbuf;

    zbuf = (g_egcore_display_env_flag != 0) ? g_egcore_zbuf_base_page : g_eganim_zbuf_restore_b;
    return (u32)(zbuf & 0x1FFULL);
}

static void egcore_w6_write_rgba_qword(u32 *dst, s32 color, s32 mode) {
    if (color < 0x100) {
        dst[0] = (u32)color;
        dst[1] = (u32)color;
        dst[2] = (u32)color;
    } else {
        dst[0] = (u32)(color >> 16);
        dst[1] = (u32)((color >> 8) & 0xFF);
        dst[2] = (u32)(color & 0xFF);
    }
    dst[3] = (u32)mode;
}

static void egcore_w6_write_line_vertex(u32 *dst, s32 color, s32 mode, s32 sx, s32 sy, s32 z_val) {
    egcore_w6_write_rgba_qword(dst, color, mode);
    dst[4] = (u32)((sx + EGCORE_SCREEN_X_BASE) << 4);
    dst[5] = (u32)((sy + EGCORE_SCREEN_Y_BASE) << 3);
    dst[6] = (u32)z_val;
    dst[7] = 0U;
}

void EgCore_SubmitBlendModePacket(void) {
    u32 idx;
    u32 *pkt;

    idx = g_egcore_gif_buffer_index;
    pkt = g_egcore_gif_buffers[idx];

    pkt[0] = 0x8004U;
    pkt[1] = 0x10000000U;
    pkt[2] = 0xEU;
    pkt[3] = 0U;

    pkt[4] = 5U;
    pkt[5] = 0U;
    pkt[6] = 8U;
    pkt[7] = 0U;

    pkt[8] = 0x5000FU;
    pkt[9] = 0U;
    pkt[10] = 0x47U;
    pkt[11] = 0U;

    pkt[12] = 0x44U;
    pkt[13] = 0U;
    pkt[14] = 0x42U;
    pkt[15] = 0U;

    pkt[16] = 0x31000000U | egcore_w6_current_zbuf_page();
    pkt[17] = 1U;
    pkt[18] = 0x4EU;
    pkt[19] = 0U;

    EgCore_SendGifPacketWords(pkt, 5);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

void EgCore_SubmitZBufMaskClearPacket(void) {
    u32 idx;
    u32 *pkt;

    idx = g_egcore_gif_buffer_index;
    pkt = g_egcore_gif_buffers[idx];

    pkt[0] = 0x8002U;
    pkt[1] = 0x10000000U;
    pkt[2] = 0xEU;
    pkt[3] = 0U;

    pkt[4] = 0U;
    pkt[5] = 0U;
    pkt[6] = 8U;
    pkt[7] = 0U;

    pkt[8] = 0x31000000U | egcore_w6_current_zbuf_page();
    pkt[9] = 0U;
    pkt[10] = 0x4EU;
    pkt[11] = 0U;

    EgCore_SendGifPacketWords(pkt, 3);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

OverlayGifPacketEgCoreTaskSlot *EgCore_AllocTaskSlot64(
    s32 param_0c,
    const OverlayGifPacketEgCoreQuadword *vec_a,
    const OverlayGifPacketEgCoreQuadword *vec_c,
    const OverlayGifPacketEgCoreQuadword *vec_b,
    u8 kind,
    u8 slot_flags,
    f32 val_04) {
    u32 idx;
    OverlayGifPacketEgCoreTaskSlot *slot;

    for (idx = 0U; idx < EGCORE_TASK_SLOT_COUNT; idx++) {
        slot = &g_egcore_task_slots[idx];
        if (slot->active == 0U) {
            slot->active = 1U;
            slot->kind = kind;
            slot->slot_flags = slot_flags;
            memcpy(&slot->payload[0x01], &val_04, sizeof(val_04));
            memcpy(&slot->payload[0x09], &param_0c, sizeof(param_0c));
            if (vec_c != NULL) {
                memcpy(&slot->payload[0x1D], vec_a, sizeof(*vec_a));
                memcpy(&slot->payload[0x0D], vec_b, sizeof(*vec_b));
                memcpy(&slot->payload[0x2D], vec_c, sizeof(*vec_c));
            } else {
                memcpy(&slot->payload[0x1D], vec_a, sizeof(*vec_a));
                memcpy(&slot->payload[0x0D], vec_b, sizeof(*vec_b));
            }
            return slot;
        }
    }
    return &g_egcore_task_slots[0];
}

void EgCore_RefreshHudAndTriggerEffect(void) {
    const EgCoreHudTexConfig *cfg;
    u64 tex0_val;
    u8 slot_id;

    EgCore_ResetHudOverlay();
    EgCore_ClearHudTempBuffer();

    cfg = g_egcore_hud_tex_cfg;
    tex0_val = (u64)(s64)cfg->tbp
        | ((u64)(s64)cfg->tbw << 14)
        | (0x140ULL << 16)
        | ((u64)(s64)cfg->width_log2 << 26)
        | ((u64)(s64)cfg->height_log2 << 30)
        | (0xFFF0ULL << 35)
        | (0x8000ULL << 48);
    g_egcore_hud_gif_tex0 = tex0_val;

    slot_id = g_egcore_hud_overlay.slot_ids[g_egcore_party_status.active_side & 1U];
    if (slot_id != 0xFFU) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x21C0, 0, 0, 0x100, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[5], 0x1A40, 0, 0, 0x800, 0x20, 0);
        slot_id = g_egcore_hud_overlay.slot_ids[g_egcore_party_status.active_side & 1U];
        EgScript_DrawSlotItemIcons(slot_id);
    }
    EgWorld_ClearEquipAlertCount();
}

void EgCore_ClearHudTempBuffer(void) {
    Memory_ZeroWords(g_egcore_hud_temp_buf, EGCORE_HUD_CLEAR_WORDS);
}

void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val) {
    u32 *cur;
    s32 cur_x;
    s32 cur_y;
    s32 vert_idx;

    cur = g_egcore_gif_cursor;
    cur[0] = 2U;
    cur[1] = (mode == EGCORE_LINE_AA_BIT) ? 0x20034000U : 0x20234000U;
    cur[2] = 0x51U;
    cur[3] = 0U;
    cur += 4;
    g_egcore_gif_cursor = cur;

    cur_x = x0;
    cur_y = y0;
    for (vert_idx = 0; vert_idx < 2; vert_idx++) {
        egcore_w6_write_line_vertex(cur, color, mode, cur_x, cur_y, z_val);
        cur += 8;
        g_egcore_gif_cursor = cur;
        cur_x += dx;
        cur_y += dy;
    }
}

void EgCore_EmitDmaBoxOutline(const EmitDmaSubmitEgCoreBoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val) {
    u32 *cur;
    u32 rgba_word;
    s32 vert_idx;
    u32 u_bits;
    u32 v_bits;
    f32 q_one;
    u32 q_bits;
    s32 vx;
    s32 vy;

    cur = g_egcore_gif_cursor;
    cur[0] = 2U;
    cur[1] = 0x34000000U;
    cur[2] = 0x512U;
    cur[3] = 0U;
    cur += 4;
    g_egcore_gif_cursor = cur;

    rgba_word = ((u32)alpha << 24) | (u32)color;
    if (color < 0x100) {
        rgba_word |= ((u32)color << 8) | ((u32)color << 16);
    }

    q_one = 1.0f;
    memcpy(&q_bits, &q_one, sizeof(q_bits));

    for (vert_idx = 0; vert_idx < 2; vert_idx++) {
        if (vert_idx == 0) {
            memcpy(&u_bits, &box->u0, sizeof(u_bits));
            memcpy(&v_bits, &box->v0, sizeof(v_bits));
            vx = (x + EGCORE_SCREEN_X_BASE) << 4;
            vy = (y + EGCORE_SCREEN_Y_BASE) << 3;
        } else {
            memcpy(&u_bits, &box->u1, sizeof(u_bits));
            memcpy(&v_bits, &box->v1, sizeof(v_bits));
            vx = (x + (s32)box->width + EGCORE_SCREEN_X_BASE) << 4;
            vy = (y + (s32)box->height + EGCORE_SCREEN_Y_BASE) << 3;
        }
        cur[0] = u_bits;
        cur[1] = v_bits;
        cur[2] = rgba_word;
        cur[3] = q_bits;
        cur[4] = (u32)(u16)vx | ((u32)(u16)vy << 16);
        cur[5] = (u32)z_val;
        cur += 6;
        g_egcore_gif_cursor = cur;
    }
}

void EgCore_EmitDmaLineQuad(s32 x0, s32 y0, s32 x1, s32 y1, s32 mode, s32 c0, s32 c1, s32 z_val) {
    u32 *cur;

    cur = g_egcore_gif_cursor;
    cur[0] = 2U;
    cur[1] = (mode == EGCORE_LINE_AA_BIT) ? 0x2004C000U : 0x2024C000U;
    cur[2] = 0x51U;
    cur[3] = 0U;
    cur += 4;
    g_egcore_gif_cursor = cur;

    egcore_w6_write_line_vertex(cur, c0, mode, x0, y0, z_val);
    cur += 8;
    g_egcore_gif_cursor = cur;

    egcore_w6_write_line_vertex(cur, c1, mode, x1, y1, z_val);
    cur += 8;
    g_egcore_gif_cursor = cur;
}
