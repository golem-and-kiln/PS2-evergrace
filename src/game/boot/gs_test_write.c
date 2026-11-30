#include "boot/gs_test_write.h"

static void egboot_w17_send_gs_ad_packet(
    volatile EgBootW17GsAdPacket *pkt,
    u32 phys_addr,
    u64 data,
    s32 reg) {
    pkt->gif_lo = 0x8001U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;
    pkt->data = data;
    pkt->addr = (u64)(u32)reg;

    while ((*EGBOOT_W17_GIF_D2_CHCR & EGBOOT_W17_DMAC_CHCR_ACTIVE) != 0U) {
    }
    *EGBOOT_W17_GIF_D2_QWC = 2U;
    *EGBOOT_W17_GIF_D2_MADR = phys_addr;
    *EGBOOT_W17_GIF_D2_CHCR = EGBOOT_W17_DMAC_CHCR_ACTIVE;
    while ((*EGBOOT_W17_GIF_D2_CHCR & EGBOOT_W17_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

/* 0x001020E0 */
void EgBoot_SetGsTest(
    s32 reg,
    s32 ate,
    s32 atst,
    s32 aref,
    s32 afail,
    s32 date,
    s32 datm,
    s32 zte,
    s32 ztst) {
    u64 data;

    data = (u64)(s64)ate
        | ((u64)(s64)atst << 1)
        | ((u64)(s64)aref << 4)
        | ((u64)(s64)afail << 12)
        | ((u64)(s64)date << 14)
        | ((u64)(s64)datm << 15)
        | ((u64)(s64)zte << 16)
        | ((u64)(s64)ztst << 17);
    egboot_w17_send_gs_ad_packet(EGBOOT_W17_PKT_TEST_UNCACHED, EGBOOT_W17_PKT_TEST_PHYS, data, reg);
}

/* 0x00102B00 */
void EgBoot_WriteGsRegPacked16x4(
    s32 reg,
    s32 nibble_0,
    s32 nibble_1,
    s32 nibble_2,
    s32 nibble_3,
    s32 nibble_4,
    s32 nibble_5,
    s32 nibble_6,
    s32 nibble_7,
    s32 nibble_8,
    s32 nibble_9,
    s32 nibble_10,
    s32 nibble_11,
    s32 nibble_12,
    s32 nibble_13,
    s32 nibble_14,
    s32 nibble_15) {
    u64 data;

    data = (u64)(s64)nibble_0
        | ((u64)(s64)nibble_1 << 4)
        | ((u64)(s64)nibble_2 << 8)
        | ((u64)(s64)nibble_3 << 12)
        | ((u64)(s64)nibble_4 << 16)
        | ((u64)(s64)nibble_5 << 20)
        | ((u64)(s64)nibble_6 << 24)
        | ((u64)(s64)nibble_7 << 28)
        | ((u64)(u32)nibble_8 << 32)
        | ((u64)(u32)nibble_9 << 36)
        | ((u64)(u32)nibble_10 << 40)
        | ((u64)(u32)nibble_11 << 44)
        | ((u64)(u32)nibble_12 << 48)
        | ((u64)(u32)nibble_13 << 52)
        | ((u64)(u32)nibble_14 << 56)
        | ((u64)(u32)nibble_15 << 60);
    egboot_w17_send_gs_ad_packet(
        EGBOOT_W17_PKT_PACKED16X4_UNCACHED,
        EGBOOT_W17_PKT_PACKED16X4_PHYS,
        data,
        reg);
}

/* 0x001030E8 */
void EgBoot_CopyGsVramImage(
    s32 src_tbp,
    s32 src_x,
    s32 src_y,
    s32 width,
    s32 height,
    s32 dst_tbp,
    s32 dst_x,
    s32 dst_y,
    s32 psm) {
    s32 slot_idx = g_egboot_w17_trx_slot_index;
    EgBootW17TrxPacket *pkt = &g_egboot_w17_trx_packet_ring[slot_idx];
    s32 dbw = (width >= 0) ? (width >> 6) : ((width + 63) >> 6);
    s32 sbw = ((width & 0x3F) != 0) ? (dbw + 1) : dbw;
    s32 next_idx;
    s32 wrapped_base;

    pkt->gif_lo = EGBOOT_W17_GIFTAG_TRX_LO;
    pkt->gif_hi = EGBOOT_W17_GIFTAG_TRX_HI;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;

    pkt->bitbltbuf_data = (u64)(s64)src_tbp
        | ((u64)(s64)sbw << 16)
        | ((u64)(s64)psm << 24)
        | ((u64)(u32)dst_tbp << 32)
        | ((u64)(u32)dbw << 48)
        | ((u64)(u32)psm << 56);
    pkt->bitbltbuf_addr = EGBOOT_W17_GS_REG_BITBLTBUF;

    pkt->trxpos_data = (u64)(s64)src_x
        | ((u64)(s64)src_y << 16)
        | ((u64)(u32)dst_x << 32)
        | ((u64)(u32)dst_y << 48)
        | (EGBOOT_W17_TRXPOS_DIR_LOCAL << 45);
    pkt->trxpos_addr = EGBOOT_W17_GS_REG_TRXPOS;

    pkt->trxreg_data = (u64)(s64)width | ((u64)(u32)height << 32);
    pkt->trxreg_addr = EGBOOT_W17_GS_REG_TRXREG;

    pkt->trxdir_data = EGBOOT_W17_TRXDIR_LOCAL_TO_LOCAL;
    pkt->trxdir_addr = EGBOOT_W17_GS_REG_TRXDIR;

    EgBoot_StartGifDma(egboot_w17_ptr_to_u32(pkt), EGBOOT_W17_TRX_PACKET_QWC, 1U, 0);

    next_idx = g_egboot_w17_trx_slot_index + 1;
    wrapped_base = (next_idx >= 0) ? next_idx : (next_idx + 31);
    wrapped_base = (wrapped_base >> 5) << 5;
    g_egboot_w17_trx_slot_index = next_idx - wrapped_base;

    while (((*EGBOOT_W17_GIF_D2_CHCR & EGBOOT_W17_DMAC_CHCR_ACTIVE) != 0U)
        || ((*EGBOOT_W17_GIF_STAT & EGBOOT_W17_GIF_STAT_FIFO_MASK) != 0U)) {
    }
}

/* 0x0010B258 */
void EgBoot_SetOverlayTransform(
    u64 packed_flags,
    f32 target_r,
    f32 target_g,
    f32 target_b,
    f32 target_a,
    f32 cur_r,
    f32 cur_g,
    f32 cur_b,
    f32 cur_a,
    f32 step_r,
    f32 step_g,
    f32 step_b,
    f32 step_a) {
    g_egscript_overlay_config.fade_target[0] = target_r;
    g_egscript_overlay_config.fade_target[1] = target_g;
    g_egscript_overlay_config.fade_target[2] = target_b;
    g_egscript_overlay_config.fade_target[3] = target_a;
    g_egscript_overlay_config.fade_cur[0] = cur_r;
    g_egscript_overlay_config.fade_cur[1] = cur_g;
    g_egscript_overlay_config.fade_cur[2] = cur_b;
    g_egscript_overlay_config.fade_cur[3] = cur_a;
    g_egscript_overlay_config.fade_step[0] = step_r;
    g_egscript_overlay_config.fade_step[1] = step_g;
    g_egscript_overlay_config.fade_step[2] = step_b;
    g_egscript_overlay_config.fade_step[3] = step_a;
    g_egscript_overlay_config.fade_modes = packed_flags;
    g_egscript_overlay_config.mode_flag = 0U;
}
