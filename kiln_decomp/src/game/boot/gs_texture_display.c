#include "boot/gs_texture_display.h"

static void egboot_w6_send_gs_ad_packet(volatile EgBootGsAdPacket *pkt, u32 phys_addr, u64 data, s32 reg) {
    pkt->gif_lo = 0x8001U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;
    pkt->data = data;
    pkt->addr = (u64)(u32)reg;

    while ((*EGBOOT_GIF_D2_CHCR & EGBOOT_DMAC_CHCR_ACTIVE) != 0U) {
    }
    *EGBOOT_GIF_D2_QWC = 2U;
    *EGBOOT_GIF_D2_MADR = phys_addr;
    *EGBOOT_GIF_D2_CHCR = EGBOOT_DMAC_CHCR_ACTIVE;
    while ((*EGBOOT_GIF_D2_CHCR & EGBOOT_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

static void egboot_w6_write_sprite_vertex(GsTextureDisplayEgBootSpriteQword *out_qword, s32 screen_x, s32 screen_y) {
    out_qword->w[0] = (u32)((screen_x + EGBOOT_SCREEN_OFF_X_FIXED) << 4);
    out_qword->w[1] = (u32)((screen_y + EGBOOT_SCREEN_OFF_Y_FIXED) << 4);
    out_qword->w[2] = 0U;
    out_qword->w[3] = 0U;
}

void EgBoot_InitDisplayBuffers(void) {
    u64 test_val;
    u64 zero_hi_bit;

    SCE__sceGsSetDefDBuffDc(&g_egcore_display_env, 0, 640, 224, 3, 49, 1);

    test_val = 0x32001ULL;
    zero_hi_bit = 0xC000ULL << 17;
    g_egcore_display_env.reg_160 = test_val;
    g_egcore_display_env.reg_180 = zero_hi_bit;
    g_egcore_display_env.reg_2d0 = test_val;
    g_egcore_display_env.reg_2f0 = zero_hi_bit;

    g_egboot_screen_offset_x = 0.0f;
    g_egboot_screen_offset_y = 0.0f;
    g_egcore_display_env_flag = 0;
    g_egcore_gif_buffer_index = 0U;

    EgBoot_UpdateViewScreenMatrices(1);
}

void EgBoot_InitSubsystems(void) {
    EgAnim_ClearGsTextureMemory();
    EgUtil_InitCdStream();
    EgUtil_InitTimerStub();
    SCE__sceSifInitIopHeap();
    EgWorld_InitSoundSystem();
    EgWorld_ResetDefaultWeights();
    EgBoot_InitMemoryArenas();
    EgField_InitAllSpawnSlots();
    EgRender_NoopStub();
    EgActor_ResetSlotTables();
}

void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c) {
    s32 pass_idx;

    for (pass_idx = 2; pass_idx > 0; pass_idx--) {
        EgBoot_DrawCenterFadeOverlay(param_a, param_b, param_c);
        sceGsSyncPath(0, 0);
        FlushCache(0);
        while ((*EGBOOT_GIF_D2_CHCR & EGBOOT_DMAC_CHCR_ACTIVE) != 0U) {
        }
        EgBoot_SyncAndSwapDisplayBuffers(0);
    }
    sceGsSyncV(0);
}

void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix) {
    u64 data;

    data = ((u64)(u32)a)
        | (((u64)(u32)b) << 2)
        | (((u64)(u32)c) << 4)
        | (((u64)(u32)d) << 6)
        | (((u64)(u32)fix) << 32);
    egboot_w6_send_gs_ad_packet(EGBOOT_PKT_ALPHA_UNCACHED, EGBOOT_PKT_ALPHA_PHYS, data, reg);
}

void EgBoot_SetGsClamp(s32 reg, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv) {
    u64 data;

    data = ((u64)(u32)wms)
        | (((u64)(u32)wmt) << 2)
        | (((u64)(u32)minu) << 4)
        | (((u64)(u32)maxu) << 14)
        | (((u64)(u32)minv) << 24)
        | (((u64)(u32)maxv) << 34);
    egboot_w6_send_gs_ad_packet(EGBOOT_PKT_CLAMP_UNCACHED, EGBOOT_PKT_CLAMP_PHYS, data, reg);
}

void EgBoot_SetGsTex1(s32 reg, s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k) {
    u64 data;

    data = ((u64)(u32)lcm)
        | (((u64)(u32)mxl) << 2)
        | (((u64)(u32)mmag) << 5)
        | (((u64)(u32)mmin) << 6)
        | (((u64)(u32)mtba) << 9)
        | (((u64)(u32)mip_l) << 19)
        | (((u64)(u32)mip_k) << 32);
    egboot_w6_send_gs_ad_packet(EGBOOT_PKT_TEX1_UNCACHED, EGBOOT_PKT_TEX1_PHYS, data, reg);
}

void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm) {
    s32 slot_idx;
    u32 pkt_addr;
    s32 dbw_blocks;
    s32 next_idx;
    s32 wrapped_base;

    slot_idx = g_egboot_load_slot_index;
    pkt_addr = EGBOOT_UNCACHED_U32((u32)(slot_idx * 0x60) + 0x0177A300U);
    dbw_blocks = (width >= 0) ? (width >> 6) : ((width + 63) >> 6);
    if ((width & 0x3F) != 0) {
        dbw_blocks++;
    }

    sceGsSetDefLoadImage(
        pkt_addr,
        (s16)tbp,
        (s16)dbw_blocks,
        (s16)psm,
        (s16)dsax,
        (s16)dsay,
        (s16)width,
        (s16)height);
    FlushCache(0);

    pkt_addr = (u32)(g_egboot_load_slot_index * 0x60) + 0x0177A300U;
    sceGsExecLoadImage(pkt_addr, src);

    next_idx = g_egboot_load_slot_index + 1;
    wrapped_base = (next_idx >= 0) ? next_idx : (next_idx + 63);
    wrapped_base = (wrapped_base >> 6) << 6;
    g_egboot_load_slot_index = next_idx - wrapped_base;
}

s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm) {
    s32 slot_idx;
    u32 pkt_addr;
    s32 sbw_blocks;
    s32 next_idx;
    s32 wrapped_base;

    slot_idx = g_egboot_store_slot_index;
    pkt_addr = EGBOOT_UNCACHED_U32((u32)(slot_idx * EGBOOT_STORE_RING_STRIDE) + EGBOOT_STORE_RING_BASE);
    sbw_blocks = (width >= 0) ? (width >> 6) : ((width + 63) >> 6);
    if ((width & 0x3F) != 0) {
        sbw_blocks++;
    }

    sceGsSetDefStoreImage(
        pkt_addr,
        (s16)sbp,
        (s16)sbw_blocks,
        (s16)psm,
        (s16)ssax,
        (s16)ssay,
        (s16)width,
        (s16)height);
    pkt_addr = (u32)(g_egboot_store_slot_index * EGBOOT_STORE_RING_STRIDE) + EGBOOT_STORE_RING_BASE;
    SCE__sceGsExecStoreImage(pkt_addr, dst);

    next_idx = g_egboot_store_slot_index + 1;
    wrapped_base = (next_idx >= 0) ? next_idx : (next_idx + 31);
    wrapped_base = (wrapped_base >> 5) << 5;
    g_egboot_store_slot_index = next_idx - wrapped_base;

    if (psm == 0) {
        return (width * height) << 2;
    }
    if (psm == 0x13) {
        return width * height;
    }
    if (psm == 0x14) {
        return (width * height) / 2;
    }
    return 0x14;
}

void EgBoot_InitGraphicsState(void) {
    s32 idx;

    EgBoot_SetGsPabe(0);
    EgBoot_WriteGsRegPacked16(0x4C, 0, 0, 0, 0);
    EgBoot_WriteGsRegPacked16(0x4D, 0, 0, 0, 0);
    EgBoot_SetGsClamp(8, 0, 0, 0, 0, 0, 0);
    EgBoot_SetGsClamp(9, 0, 0, 0, 0, 0, 0);
    EgBoot_WriteGsRegPacked15(0x3B, 0x80, 0, 0x80);

    for (idx = 0; idx < EGBOOT_MIP_LOD_TABLE_LEN; idx++) {
        g_egboot_mip_lod_table[idx] = (f32)idx * 11.25f;
    }

    g_egboot_vif_buffer_index = 0;
    Memory_ZeroWords(&g_egscript_overlay_config, 20);
    g_eganim_script_paused.active = 1U;
    g_egscript_overlay_config.status = -1;
    g_egscript_overlay_config.active = 0U;
    g_eganim_script_paused.sub_flag = 0U;
    g_eganim_script_paused.extra_flags = 0U;
}

void EgBoot_SubmitParticleDrawTasks(void) {
    s32 idx;
    EgBootW6ParticleSlot *slot;
    s32 bucket;
    void **table;

    for (idx = 0; idx < EGBOOT_PARTICLE_COUNT; idx++) {
        slot = &g_egrender_particles[idx];
        if (slot->active == 0) {
            continue;
        }
        EgBoot_UpdateParticleTransformScaled(slot);
        bucket = (s32)(slot->sort_depth / EGBOOT_PARTICLE_DEPTH_SCALE) + 2;
        slot->ot_bucket = bucket;
        if ((bucket < EGBOOT_OT_MIN_BUCKET) || (bucket >= EGBOOT_OT_MAX_BUCKET)) {
            slot->visible_flag = 0U;
            continue;
        }
        table = (slot->ot_table_select == 0U) ? g_egboot_slot_id_table_a : g_egboot_slot_id_table_b;
        slot->ot_next = table[bucket];
        table[bucket] = slot;
    }
}

GsTextureDisplayEgBootSpriteQword *EgBoot_AppendSpriteGifQuad(
    GsTextureDisplayEgBootSpriteQword *out_pkt,
    const GsTextureDisplayEgBootSpriteQword *uv_pair,
    const GsTextureDisplayEgBootSpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height) {
    if (uv_pair != NULL) {
        out_pkt[0] = uv_pair[0];
        out_pkt[1] = *rgba_qword;
        out_pkt += 2;
    } else {
        out_pkt[0] = *rgba_qword;
        out_pkt += 1;
    }
    egboot_w6_write_sprite_vertex(out_pkt, x0, y0);
    out_pkt += 1;

    if (uv_pair != NULL) {
        out_pkt[0] = uv_pair[1];
        out_pkt[1] = *rgba_qword;
        out_pkt += 2;
    } else {
        out_pkt[0] = *rgba_qword;
        out_pkt += 1;
    }
    egboot_w6_write_sprite_vertex(out_pkt, x0 + width, y0 + height);
    return out_pkt + 1;
}
