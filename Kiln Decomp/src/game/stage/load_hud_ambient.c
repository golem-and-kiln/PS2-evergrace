#include "stage/load_hud_ambient.h"

/* 0x001518F8 */
void EgStage_UpdateSceneNodeCollisions(void) {
    s32 i;

    for (i = 0; i < EGSTAGE_W11_STATIC_NODE_COUNT; i++) {
        EgStageW11EntityNode220 *node = &g_egboot_static_nodes_220[i];
        EgStageW11ModelMeta *meta = node->meta_110;

        if (meta != NULL) {
            EgStageW11ModelFlags24 *flags = meta->flags_24;
            if ((flags->skip_collision_a_134 == 0U) && (flags->skip_collision_b_13f == 0U)) {
                EgField_UpdateAndResolveCollisions(
                    node,
                    &node->push_work_1a0,
                    node->diameter_208,
                    node->step_height_204);
                node->pos.y = node->push_work_1a0.y;
                node->prev_pos = node->pos;
            }
        }
    }

    for (i = 0; i < EGSTAGE_W11_STATIC_NODE_COUNT; i++) {
        EgStageW11EntityNode1B0 *node = &g_egboot_static_nodes_1b0[i];
        EgStageW11ModelMeta *meta = node->meta_110;

        if (meta != NULL) {
            EgStageW11ModelFlags24 *flags = meta->flags_24;
            if (flags->skip_bounds_check_3c == 0U) {
                s32 kind;
                EgStageW11ModelBounds *bounds;
                f32 offset_y;

                EgScript_UpdateActorBoundsAndCollision(node);
                meta = node->meta_110;
                kind = (s32)meta->id_02 / 1000;
                bounds = meta->bounds_08;
                if ((kind == 8) || ((kind & 1) != 0)) {
                    offset_y = bounds->offset_y_a;
                } else {
                    offset_y = bounds->offset_y_b;
                }
                node->pos.y = node->ground_y_164 - (offset_y + 32.0f);
                node->prev_pos = node->pos;
            }
        }
    }
}

/* 0x00151DB8 */
void EgStage_Noop(void) {
}

/* 0x00151DC0 */
void EgStage_LoadHudTextures(s32 wait_mode) {
    u32 aligned_addr = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
    void *tex_pkt = egstage_w11_ptr_from_addr(aligned_addr);

    EgUtil_StartCdRead(9, aligned_addr, g_egboot_w10_rand_shift13 * 0x90U, 0x90U);
    if (wait_mode == -1) {
        EgUtil_PollCdStream(1);
    } else {
        while (EgUtil_PollCdStream(0) == 0) {
            EgMenu_DrawTransitionScreen(wait_mode);
        }
    }

    EgField_UploadTexAndClut(tex_pkt);
    sceGsSyncPath(0, 0);
    EgField_OffsetTexPacket(tex_pkt, 0x400U, 0U);
    EgField_UploadTexOnly(tex_pkt);
    sceGsSyncPath(0, 0);
    EgField_OffsetTexPacket(tex_pkt, 0x500U, 0U);
    EgField_UploadTexOnly(tex_pkt);
    sceGsSyncPath(0, 0);
}

/* 0x00151EB0 */
void EgStage_LoadAnimTextureBank(s32 mode) {
    if (mode != 1) {
        u32 aligned_addr = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
        g_egcore_draw_pool_cursor = aligned_addr;
        EgUtil_StartCdRead(10, aligned_addr, 0U, 0x800U);
        return;
    }

    {
        u32 bank_a_addr = g_egcore_draw_pool_cursor;
        u32 bank_a_size = egstage_w11_read_u32_at_addr(bank_a_addr, 0x08U);
        u32 bank_b_addr = bank_a_addr + bank_a_size;
        u32 bank_b_size = egstage_w11_read_u32_at_addr(bank_b_addr, 0x0CU);

        g_eganim_texture_bank = egstage_w11_ptr_from_addr(bank_a_addr);
        g_egworld_w7_equip_text_bank = egstage_w11_ptr_from_addr(bank_b_addr);
        g_egcore_draw_pool_cursor = bank_b_addr + bank_b_size;
    }
}

/* 0x001520B0 */
void EgStage_ClearSaveChunkB(void) {
    Memory_ZeroWords(g_egworld_save_chunk_b, EGSTAGE_W11_SAVE_CHUNK_B_WORDS);
}

/* 0x00152930 */
void EgStage_ConfigureRenderBuffer(s32 mode_type, s32 item_id, s32 slot_mask) {
    if (g_egscript_render_buffer_config.is_enabled == 0U) {
        return;
    }

    g_egscript_render_buffer_config.mode_type = (u8)mode_type;
    g_egscript_render_buffer_config.item_id = (s16)item_id;
    if ((item_id / 1000) == 8) {
        g_egscript_render_buffer_config.slot_mask = 1U;
    } else {
        g_egscript_render_buffer_config.slot_mask = (u8)slot_mask;
    }
    g_egscript_render_buffer_config.pool_cursor = g_egscript_render_buffer_config.init_pool_cursor;
    g_egscript_render_buffer_config.slice_cursor = g_egscript_render_buffer_config.init_slice_cursor;
    g_egscript_render_buffer_config.step = 0;
}

/* 0x001534E8 */
void EgStage_UpdateAmbientParticles(void) {
    u8 max_alpha;
    u8 speed_param;
    f32 wind_delta;
    f32 spawn_prob;
    s32 pending;
    EgStageW11GsUploadEntry *entries;
    EgStageW11GsUploadEntry *entry;
    EgStageW11GsUploadEntry *end_entry;
    s32 half_alpha;
    s32 neg_alpha;
    s32 half_speed;

    if (g_egscript_gs_upload_state.active == 0U) {
        return;
    }
    if (g_egscript_gs_upload_pending == 0) {
        return;
    }

    max_alpha = g_egscript_gs_upload_state.max_alpha;
    speed_param = g_egscript_gs_upload_state.speed_param;
    wind_delta = g_egscript_gs_upload_state.wind_scale * sinf(g_egmenu_fx_zero_vec.y);
    pending = g_egscript_gs_upload_pending;
    entries = g_egmenu_w6_gs_upload_entries;
    spawn_prob = g_egscript_gs_upload_state.spawn_prob;
    end_entry = entries + pending;
    if (entries == end_entry) {
        return;
    }

    half_alpha = (s32)((u32)max_alpha >> 1);
    neg_alpha = -(s32)max_alpha;
    half_speed = (s32)((u32)speed_param >> 1);

    for (entry = entries; entry != end_entry; entry++) {
        if (entry->height == 0U) {
            f32 inv_rand_max = 1.0f / 2147483648.0f;
            if (((f32)rand() * inv_rand_max) < spawn_prob) {
                u8 depth = (u8)(s32)(((f32)rand() * 255.0f) * inv_rand_max);
                u8 height = (u8)((s32)max_alpha - ((half_alpha * (s32)depth) >> 8));
                s16 pos_x;
                s32 jitter_y;

                entry->depth_level = depth;
                entry->height = height;
                entry->width = (s8)(s32)((f32)height * wind_delta);
                pos_x = (s16)(s32)((384.0f - (((f32)rand() * 384.0f) * (1.0f / 1073741824.0f))) + 320.0f);
                entry->x = pos_x;
                jitter_y = (s32)((((f32)rand() * (f32)max_alpha) * inv_rand_max) * 0.2f);
                entry->speed_y = (u8)((s32)speed_param - ((half_speed * (s32)depth) >> 8));
                entry->y = (s16)(neg_alpha - jitter_y);
            }
        } else {
            if ((s32)entry->y < 0xE0) {
                entry->x = (s16)((s32)entry->x + (s32)entry->width);
                entry->y = (s16)((s32)entry->y + (s32)entry->speed_y);
            } else {
                entry->height = 0U;
            }
        }
    }
}

/* 0x00153A10 */
void EgStage_InitAmbientParticles(
    s32 count,
    s32 max_alpha,
    s32 speed_param,
    f32 wind_scale,
    f32 spawn_prob,
    u32 rgba0,
    u32 rgba1,
    u32 rgba2,
    u32 rgba3) {
    u32 cursor = g_egcore_draw_pool_cursor;

    g_egmenu_w6_gs_upload_entries = egstage_w11_upload_entries_from_addr(cursor);
    g_egscript_gs_upload_pending = 0;

    if (count != 0) {
        s32 remaining = count - 1;
        while (egstage_w11_heap_remaining(cursor) >= 8U) {
            EgStageW11GsUploadEntry *entry = egstage_w11_upload_entries_from_addr(cursor);

            entry->height = 0U;
            remaining--;
            cursor += (u32)sizeof(EgStageW11GsUploadEntry);
            g_egscript_gs_upload_pending++;
            if (remaining == -1) {
                break;
            }
        }
    }

    g_egcore_draw_pool_cursor = cursor;
    g_egscript_gs_upload_state.max_alpha = (u8)max_alpha;
    g_egscript_gs_upload_state.speed_param = (u8)speed_param;
    g_egscript_gs_upload_state.wind_scale = wind_scale;
    g_egscript_gs_upload_state.spawn_prob = spawn_prob;
    g_egscript_gs_upload_state.rgba[0] = rgba0;
    g_egscript_gs_upload_state.rgba[1] = rgba1;
    g_egscript_gs_upload_state.rgba[2] = rgba2;
    g_egscript_gs_upload_state.rgba[3] = rgba3;
}

/* 0x00153AC8 */
void EgStage_LoadGsImageRect(
    const void *src,
    s32 dbp,
    s32 dpsm,
    s32 dsax,
    s32 dsay,
    s32 width,
    s32 height) {
    EgStageW11GsLoadImage load_img;
    s16 dbw;

    if (width < 64) {
        dbw = 1;
    } else {
        dbw = (s16)(width >> 6);
    }

    sceGsSetDefLoadImage(
        &load_img,
        (s16)dbp,
        dbw,
        (s16)dpsm,
        (s16)dsax,
        (s16)dsay,
        (s16)width,
        (s16)height);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, src);
}

/* 0x00153B70 */
void EgStage_ResetMenuAndHudState(void) {
    s32 i;

    Memory_ZeroWords(&g_egcombat_submenu, EGSTAGE_W11_SUBMENU_WORDS);
    Memory_ZeroWords(&g_egcore_hud_overlay, EGSTAGE_W11_HUD_OVERLAY_WORDS);
    g_egcore_hud_overlay.flags_2c = 0U;
    g_egcore_party_status.tint_rgb_8c[0] = 0U;
    g_egcore_party_status.tint_rgb_8c[2] = 0U;
    g_egcore_party_status.tint_rgb_8c[1] = 0U;

    for (i = 11; i >= 0; i--) {
        g_egcore_hud_overlay.slot_order_44[i] = (u8)i;
    }

    for (i = 4; i >= 0; i--) {
        g_egcore_hud_overlay.equip_timers[i] = (u16)((((u32)rand() & 0xFFFFU) * 0x708U) >> 16);
    }

    g_egcore_hud_overlay.save_slot_a = 1;
    g_egcore_hud_overlay.save_slot_b = 0x26;
    EgUtil_InitMemoryCard();
}
