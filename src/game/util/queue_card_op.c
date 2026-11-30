#include "common.h"
#include "util/queue_card_op.h"

s32 EgUtil_QueueCardOpB(s32 port, s32 slot, u32 param) {
    if (g_egutil_card_cmd.active_cmd != 0) {
        return 1;
    }
    if ((u32)port >= EGUTIL_CARD_PORT_LIMIT || (u32)slot >= EGUTIL_CARD_SLOT_LIMIT) {
        return -1;
    }
    g_egutil_card_cmd.param_0 = param;
    g_egutil_card_cmd.active_cmd = 0xB;
    g_egutil_card_cmd.slot = slot;
    g_egutil_card_cmd.port = port;
    g_egutil_card_cmd.result = 0;
    return 0;
}

s32 EgUtil_QueueCardOpD(s32 port, s32 slot, u32 param) {
    if (g_egutil_card_cmd.active_cmd != 0) {
        return 1;
    }
    if ((u32)port >= EGUTIL_CARD_PORT_LIMIT || (u32)slot >= EGUTIL_CARD_SLOT_LIMIT) {
        return -1;
    }
    g_egutil_card_cmd.param_0 = param;
    g_egutil_card_cmd.active_cmd = 0xD;
    g_egutil_card_cmd.slot = slot;
    g_egutil_card_cmd.port = port;
    g_egutil_card_cmd.result = 0;
    return 0;
}

s32 EgUtil_QueueCardProbe(s32 port, s32 slot) {
    if (g_egutil_card_cmd.active_cmd != 0) {
        return 1;
    }
    if ((u32)port >= EGUTIL_CARD_PORT_LIMIT || (u32)slot >= EGUTIL_CARD_SLOT_LIMIT) {
        return -1;
    }
    g_egutil_card_cmd.error_code = EGUTIL_CARD_ERR_PROBE;
    g_egutil_card_cmd.active_cmd = 9;
    g_egutil_card_cmd.port = port;
    g_egutil_card_cmd.slot = slot;
    g_egutil_card_cmd.result = 0;
    return 0;
}

void EgUtil_UpdateButtonRepeat(EgUtilInputRepeatState *input) {
    u32 i;

    input->repeat_mask = 0U;
    for (i = 0U; i < 16U; i++) {
        u16 bit_mask = (u16)(1U << i);

        if ((input->enabled_mask & bit_mask) != 0U) {
            EgUtilButtonRepeat *entry = &input->entries[i];

            if ((input->held_mask & bit_mask) == 0U) {
                entry->stage = 0U;
            } else if ((input->pressed_mask & bit_mask) != 0U) {
                input->repeat_mask |= bit_mask;
                entry->stage = 1U;
                entry->timer = entry->initial_delay;
            } else {
                entry->timer = (u8)(entry->timer - 1U);
                if (entry->timer == 0U) {
                    input->repeat_mask |= bit_mask;
                    entry->stage = 2U;
                    entry->timer = entry->repeat_interval;
                }
            }
        }
    }
}

void EgUtil_UpdateTimerCounter(void) {
    s32 sample;
    s32 total;

    if (g_egutil_timer_mode != 3 && g_egutil_timer_sample != g_egutil_timer_prev_sample) {
        if (g_egutil_timer_wrap_pending != 0) {
            g_egutil_timer_wrap_pending = 0;
            g_egutil_timer_base += EGUTIL_TIMER_WRAP_PERIOD;
        }
        if (g_egutil_timer_sample < g_egutil_timer_prev_sample && g_egutil_timer_reset_flag == 0) {
            g_egutil_timer_wrap_pending = 1;
        }
        g_egutil_timer_reset_flag = 0;
        g_egutil_timer_prev_sample = g_egutil_timer_sample;
    }

    sample = g_egutil_timer_sample;
    total = g_egutil_timer_base + sample;
    g_egutil_timer_total = total;

    if (g_egutil_timer_wrap_pending != 0 && sample <= g_egutil_timer_prev_sample) {
        g_egutil_timer_total += EGUTIL_TIMER_WRAP_PERIOD;
    }

    if (g_egutil_timer_peak < g_egutil_timer_total) {
        g_egutil_timer_peak = g_egutil_timer_total;
    }
}

void EgUtil_UploadToScratchpad(u32 src_addr, s32 byte_size) {
    s32 remaining = byte_size;
    u32 current_addr = src_addr;
    u32 tag_index = 0U;

    while (remaining > 0) {
        s32 chunk = (remaining > EGUTIL_SPR_MAX_CHUNK) ? EGUTIL_SPR_MAX_CHUNK : remaining;
        s32 qwc = (chunk + 15) / 16;
        u32 tag_id;
        u64 dma_tag;

        remaining -= chunk;
        tag_id = (remaining != 0) ? 3U : 0U;
        dma_tag = ((u64)(current_addr & EGUTIL_SPR_DMAC_ADDR_MASK) << 32) |
                  ((u64)tag_id << 28) |
                  (u64)(u32)qwc;
        g_egutil_spr_dma_tags[tag_index].dma_tag = dma_tag;
        current_addr += (u32)chunk;
        tag_index++;
    }

    *EGUTIL_SPR_DMAC_TADR = (u32)(u64)g_egutil_spr_dma_tags & EGUTIL_SPR_DMAC_ADDR_MASK;
    *EGUTIL_SPR_DMAC_SADR = 0U;
    *EGUTIL_SPR_DMAC_CHCR = EGUTIL_SPR_DMAC_CHCR_CHAIN;
}

void EgUtil_EmitFontGlyph(s8 glyph_char, s32 pos_x, s32 pos_y, s32 pos_z) {
    EgUtilFontQuad *quad = g_egutil_font_ctx.write_ptr;
    s32 selected = (glyph_char > 0x20) ? (s32)glyph_char : 0x80;
    s32 glyph_index = selected - 0x21;
    u32 tex_u0 = (((u32)glyph_index & 0xFU) << 8) | 0x10U;
    u32 tex_v0 = ((u32)(glyph_index / 16) << 8) | 0x10U;

    quad->top_left.tex_u = tex_u0;
    quad->top_left.tex_v = tex_v0;
    quad->top_left.color_r = g_egutil_font_ctx.color_r;
    quad->top_left.color_g = g_egutil_font_ctx.color_g;
    quad->top_left.color_b = g_egutil_font_ctx.color_b;
    quad->top_left.color_a = 0x80U;
    quad->top_left.pos_x = pos_x << 4;
    quad->top_left.pos_y = pos_y << 4;
    quad->top_left.pos_z = pos_z << 4;

    quad->bottom_right.tex_u = tex_u0 + 0x100U;
    quad->bottom_right.tex_v = tex_v0 + 0x100U;
    quad->bottom_right.color_r = g_egutil_font_ctx.color_r;
    quad->bottom_right.color_g = g_egutil_font_ctx.color_g;
    quad->bottom_right.color_b = g_egutil_font_ctx.color_b;
    quad->bottom_right.color_a = 0x80U;
    quad->bottom_right.pos_x = (pos_x + 16) << 4;
    quad->bottom_right.pos_y = (pos_y + 8) << 4;
    quad->bottom_right.pos_z = pos_z << 4;

    g_egutil_font_ctx.write_ptr = quad + 1;
}

void EgUtil_FlushFontSetup(void) {
    u64 tex0_val = ((u64)0x8000U << 48) |
                   ((u64)(u32)g_egutil_font_ctx.clut_base << 37) |
                   ((u64)0xBC28U << 19) |
                   ((u64)(u32)g_egutil_font_ctx.tex_buf_width << 14) |
                   (u64)(s64)g_egutil_font_ctx.tex_base;

    g_egutil_font_gif_packet.giftag_lo = 0x00008005U;
    g_egutil_font_gif_packet.giftag_hi = 0x10004000U;
    g_egutil_font_gif_packet.regs_lo = 0x0000000EU;
    g_egutil_font_gif_packet.regs_hi = 0U;
    g_egutil_font_gif_packet.tex0_val = tex0_val;
    g_egutil_font_gif_packet.tex0_reg = 0x06ULL;
    g_egutil_font_gif_packet.tex1_val = 0x60ULL;
    g_egutil_font_gif_packet.tex1_reg = 0x14ULL;
    g_egutil_font_gif_packet.fba_val = 0ULL;
    g_egutil_font_gif_packet.fba_reg = 0x49ULL;
    g_egutil_font_gif_packet.alpha_val = 0x44ULL;
    g_egutil_font_gif_packet.alpha_reg = 0x42ULL;
    g_egutil_font_gif_packet.dthe_val = 1ULL;
    g_egutil_font_gif_packet.dthe_reg = 0x1CULL;

    while ((*EGUTIL_GIF_DMAC_CHCR & EGUTIL_DMAC_CHCR_BUSY) != 0U) {
    }
    *EGUTIL_GIF_DMAC_QWC = 6U;
    *EGUTIL_GIF_DMAC_MADR = (u32)(u64)&g_egutil_font_gif_packet;
    *EGUTIL_GIF_DMAC_CHCR = EGUTIL_DMAC_CHCR_START_NORMAL;
}
