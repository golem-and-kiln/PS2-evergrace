#include "core/emit_mesh_batch.h"

void EgCore_EmitMeshBatchPacket(
    EgCoreQuadword *gif_tag_quad,
    const EgCoreQuadword *hdr_quad,
    u32 dmatag_tag,
    const EgCoreMeshDrawHeader *mesh,
    const EgCoreQuadword *vert_table) {
    EgCoreQuadword dmatag_quad;
    u32 remaining_batches;
    const EgCoreMeshBatch *batch;

    (void)memset(&dmatag_quad, 0, sizeof(dmatag_quad));
    remaining_batches = mesh->batch_count;
    eg_write_quad_words(&dmatag_quad, 0U, 0U, 0U, dmatag_tag);
    batch = mesh->first_batch;

    while (remaining_batches != 0U) {
        u32 buf_idx = g_egcore_gif_buffer_index;
        EgCoreQuadword *pkt = eg_gif_buf_quad(buf_idx);
        u32 chunk_batches;
        s32 qwc;

        eg_copy_quadword(pkt, hdr_quad);
        eg_copy_quadword(pkt + 1, &dmatag_quad);
        pkt += 2;

        chunk_batches = (remaining_batches < 3U) ? 1U : 3U;
        remaining_batches -= chunk_batches;

        while (chunk_batches != 0U) {
            u32 nloop = batch->nloop;
            const EgCoreMeshEntry *entry = batch->entries;
            const EgCoreMeshEntry *entry_end = entry + nloop;

            chunk_batches--;
            if (chunk_batches == 0U) {
                eg_set_quad_word0(gif_tag_quad, nloop | 0x8000U);
            } else {
                eg_set_quad_word0(gif_tag_quad, nloop);
            }
            eg_copy_quadword(pkt, gif_tag_quad);
            pkt++;

            while ((entry_end - entry) >= 4) {
                eg_copy_quadword(pkt + 0, &vert_table[entry[0].vert_index]);
                eg_copy_quadword(pkt + 1, &vert_table[entry[1].vert_index]);
                eg_copy_quadword(pkt + 2, &vert_table[entry[2].vert_index]);
                eg_copy_quadword(pkt + 3, &vert_table[entry[3].vert_index]);
                entry += 4;
                pkt += 4;
            }
            while (entry != entry_end) {
                eg_copy_quadword(pkt, &vert_table[entry->vert_index]);
                pkt++;
                entry++;
            }

            batch = eg_mesh_entry_end(batch->entries, nloop);
        }

        qwc = eg_gif_quad_count(pkt, g_egcore_gif_buffers[g_egcore_gif_buffer_index]);
        GifDma_SendScratchpadChain(g_egcore_gif_buffers[g_egcore_gif_buffer_index], qwc);
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

void EgCore_EmitTexturedMeshBatchPacket(
    EgCoreQuadword *gif_tag_scratch,
    const EgCoreQuadword *hdr_quad_b,
    const EgCoreQuadword *hdr_quad_a,
    u32 dmatag_tag,
    const EgCoreMeshDrawHeader *mesh,
    const EgCoreQuadword *vert_table) {
    EgCoreQuadword dmatag_quad;
    s32 remaining_batches;
    const EgCoreMeshBatch *batch;

    (void)memset(&dmatag_quad, 0, sizeof(dmatag_quad));
    remaining_batches = (s32)mesh->batch_count;
    eg_write_quad_words(&dmatag_quad, 0U, 0U, 0U, dmatag_tag);
    batch = mesh->first_batch;

    while (remaining_batches > 0) {
        u32 buf_idx = g_egcore_gif_buffer_index;
        EgCoreQuadword *pkt = eg_gif_buf_quad(buf_idx);
        u32 nloop = batch->nloop;
        const EgCoreMeshEntry *entry = batch->entries;
        const EgCoreMeshEntry *entry_end = entry + nloop;
        u64 gs_test_reg;
        u32 prim_word;
        s32 qwc;

        remaining_batches--;
        eg_copy_quadword(pkt, hdr_quad_a);
        pkt++;

        gs_test_reg = (batch->gs_test & 0xFFFFULL) | 0x30000ULL;
        eg_write_gif_reg_pair(pkt + 0, gs_test_reg, 0x47ULL);
        eg_write_gif_reg_pair(pkt + 1, batch->gs_alpha, 0x42ULL);
        eg_write_gif_reg_pair(pkt + 2, batch->gs_tex1, 0x14ULL);
        eg_write_gif_reg_pair(pkt + 3, batch->gs_tex0, 0x06ULL);
        pkt += 4;

        eg_copy_quadword(pkt + 0, hdr_quad_b);
        eg_copy_quadword(pkt + 1, &dmatag_quad);
        pkt += 2;

        prim_word = (((u32)batch->flags_00 & 0x7DFU) << 15) | 0x20004000U;
        eg_write_quad_words(gif_tag_scratch, nloop | 0x8000U, prim_word, 0U, 0U);
        eg_copy_quadword(pkt, gif_tag_scratch);
        pkt++;

        do {
            eg_copy_quadword(pkt + 0, eg_mesh_entry_as_quad(entry));
            eg_copy_quadword(pkt + 1, &vert_table[entry->vert_index]);
            entry++;
            pkt += 2;
        } while (entry != entry_end);

        batch = eg_mesh_entry_end(batch->entries, nloop);
        qwc = eg_gif_quad_count(pkt, g_egcore_gif_buffers[g_egcore_gif_buffer_index]);
        GifDma_SendScratchpadChain(g_egcore_gif_buffers[g_egcore_gif_buffer_index], qwc);
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

static s32 eg_should_draw_radar(s32 reward_val) {
    if (reward_val < 0x1E) {
        if (reward_val != 0x11 && reward_val != 0x12) {
            return 1;
        }
    }
    return (reward_val == 0x23) ? 1 : 0;
}

void EgCore_DrawHudOverlayAndRadar(s32 mode) {
    s32 slot_values[8];
    s32 slot_flags[8];
    s32 slot_dirty[8];
    u8 item_name_buf[64];
    s32 idx;
    s32 z_fg = (mode != 0) ? 2 : 0x007FFFFF;
    s32 z_hi = (mode != 0) ? 3 : 0x00800000;
    s32 z_line = (mode != 0) ? 4 : 0x00800001;

    EgBoot_SubmitGifTriplet(0x14, 8, 1);

    if (mode == 0 && eg_should_draw_radar(g_egequip_reward_table) != 0) {
        const EmitMeshBatchEgCoreHudTexConfig *cfg = g_egcore_hud_tex_cfg;
        s32 alpha_val = (s32)g_egcore_hud_overlay.alpha;
        s32 region_idx = (s32)cfg->region_count - 1;
        f32 reg_min_x = 0.0f;
        f32 reg_max_x = 0.0f;
        f32 reg_min_z = 0.0f;
        f32 reg_max_z = 0.0f;
        f32 reg_min_y = 0.0f;
        f32 reg_max_y = 0.0f;
        f32 tex_w = 0.0f;
        f32 tex_w_pow2 = 1.0f;
        f32 tex_h = 0.0f;
        f32 tex_h_pow2 = 1.0f;
        f32 tex_x0 = 0.0f;
        f32 tex_y0 = 0.0f;
        f32 min_dim;
        f32 half_win;
        f32 player_tex_x;
        f32 player_tex_z;
        s32 map_draw_x;
        s32 map_draw_y;
        s32 enemy_found = 0;
        s32 radar_dot_x = 0;
        s32 radar_dot_y = 0;
        s32 ent_idx;
        EgCoreEntityBody *ent;
        u32 phase;
        s32 pulse_val;
        s32 y_line_top;
        s32 y_line_bot;

        EgBoot_SetGsTest(0x47, 1, 0, 0, 1, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 2, 2, 0, 1, 0);

        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaTexSprite(&g_egcore_hud_gif_tex0, &g_egcore_w8_hud_boxes[12], 0x1FB, 0x18 - alpha_val, 0x60, 0, z_fg);
        EgCore_FlushGifPacket(0x1C);

        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        alpha_val = (s32)g_egcore_hud_overlay.alpha;
        y_line_top = 0x18 - alpha_val;
        EgCore_EmitDmaShadedTriangle(0x1FB, y_line_top, 0x1FB, 0x46 - alpha_val, 0x224, y_line_top, 0x81, 0, 0, 0, z_fg);

        alpha_val = (s32)g_egcore_hud_overlay.alpha;
        y_line_top -= alpha_val;
        EgCore_EmitDmaShadedTriangle(0x267, y_line_top, 0x267, 0x48 - alpha_val, 0x23D, y_line_top, 0x81, 0, 0, 0, z_fg);

        alpha_val = (s32)g_egcore_hud_overlay.alpha;
        y_line_bot = 0x84 - alpha_val;
        EgCore_EmitDmaShadedTriangle(0x1FB, 0x5C - alpha_val, 0x1FB, y_line_bot, 0x22A, 0x5C - alpha_val, 0x81, 0, 0, 0, z_fg);

        alpha_val = (s32)g_egcore_hud_overlay.alpha;
        y_line_bot -= alpha_val;
        EgCore_EmitDmaShadedTriangle(0x267, 0x5E - alpha_val, 0x267, y_line_bot, 0x23B, 0x5E - alpha_val, 0x81, 0, 0, 0, z_fg);
        EgCore_FlushGifPacket(0x1C);

        EgBoot_SetGsTest(0x47, 1, 0, 0, 0, 1, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

        while (region_idx != -1) {
            const EgCoreMapRegion *reg = &cfg->regions[region_idx];
            f32 py = g_egactor_player_pos_y;

            reg_min_y = reg->min_y;
            reg_max_y = reg->max_y;
            if (!(py < reg_min_y) && !(reg_max_y < py)) {
                f32 px = g_egfield_spawn_pos[0];
                f32 pz = g_egfield_spawn_pos[2];

                reg_min_x = reg->min_x;
                reg_max_x = reg->max_x;
                reg_min_z = reg->min_z;
                reg_max_z = reg->max_z;
                if (!(px < reg_min_x) && !(reg_max_x < px) && !(pz < reg_min_z) && !(reg_max_z < pz)) {
                    tex_w = (f32)reg->tex_w;
                    tex_w_pow2 = (f32)(1 << cfg->tex_w_shift);
                    tex_h = (f32)reg->tex_h;
                    tex_h_pow2 = (f32)(1 << cfg->tex_h_shift);
                    tex_x0 = (f32)reg->tex_x0;
                    tex_y0 = (f32)reg->tex_y0;
                    break;
                }
            }
            region_idx--;
        }

        if (region_idx == -1) {
            region_idx = (s32)cfg->region_count - 1;
            while (region_idx != -1) {
                const EgCoreMapRegion *reg = &cfg->regions[region_idx];
                f32 py = g_egactor_player_pos_y;

                reg_min_y = reg->min_y;
                reg_max_y = reg->max_y;
                if (!((reg_min_y - py) > 500.0f) && !((py - reg_max_y) > 500.0f)) {
                    f32 px = g_egfield_spawn_pos[0];
                    f32 pz = g_egfield_spawn_pos[2];
                    f32 margin = g_egcore_w8_radar_range_margin;

                    reg_min_x = reg->min_x;
                    reg_max_x = reg->max_x;
                    reg_min_z = reg->min_z;
                    reg_max_z = reg->max_z;
                    if (!((reg_min_x - px) > margin) && !((px - reg_max_x) > margin) &&
                        !((reg_min_z - pz) > margin) && !((pz - reg_max_z) > margin)) {
                        tex_w = (f32)reg->tex_w;
                        tex_w_pow2 = (f32)(1 << cfg->tex_w_shift);
                        tex_h = (f32)reg->tex_h;
                        tex_h_pow2 = (f32)(1 << cfg->tex_h_shift);
                        tex_x0 = (f32)reg->tex_x0;
                        tex_y0 = (f32)reg->tex_y0;
                        break;
                    }
                }
                region_idx--;
            }
        }

        min_dim = (tex_w < tex_h) ? tex_w : tex_h;
        if (98.0f < min_dim) {
            min_dim = 98.0f;
        }

        ent = g_egboot_entity_b_list;
        for (ent_idx = 0; ent_idx < g_egboot_entity_b_count; ent_idx++) {
            if (ent->sub->info->kind == 2U) {
                f32 ey = ent->pos[1];
                if (!((reg_min_y - ey) > 500.0f) && !((ey - reg_max_y) > 500.0f)) {
                    f32 dx_span = reg_max_x - reg_min_x;
                    f32 dz_span = reg_max_z - reg_min_z;
                    f32 rel_z = g_egfield_spawn_pos[2] - ent->pos[2];
                    f32 rel_x = ent->pos[0] - g_egfield_spawn_pos[0];

                    enemy_found = 1;
                    radar_dot_y = (s32)((((rel_z * tex_h) / dz_span) * 98.0f) / min_dim);
                    radar_dot_x = (s32)((((rel_x * tex_w) / dx_span) * 98.0f) / min_dim);
                    break;
                }
            }
            ent = eg_entity_step_0x200(ent);
        }

        half_win = min_dim * 0.5f;
        player_tex_x = ((g_egfield_spawn_pos[0] - reg_min_x) * tex_w) / (reg_max_x - reg_min_x);
        player_tex_z = ((reg_max_z - g_egfield_spawn_pos[2]) * tex_h) / (reg_max_z - reg_min_z);

        if (player_tex_x < half_win) {
            g_egcore_w8_hud_boxes[12].u0 = tex_x0 / tex_w_pow2;
            g_egcore_w8_hud_boxes[12].u1 = (tex_x0 + min_dim) / tex_w_pow2;
            map_draw_x = (s32)(((player_tex_x * 49.0f) * 2.0f) / min_dim) + 0x1FC;
        } else if ((tex_w - half_win) < player_tex_x) {
            f32 u_end = tex_x0 + tex_w;
            g_egcore_w8_hud_boxes[12].u1 = u_end / tex_w_pow2;
            g_egcore_w8_hud_boxes[12].u0 = (u_end - min_dim) / tex_w_pow2;
            map_draw_x = (s32)((((player_tex_x - tex_w) * 49.0f) * 2.0f) / min_dim) + 0x25E;
        } else {
            f32 u_mid = tex_x0 + player_tex_x;
            g_egcore_w8_hud_boxes[12].u1 = (u_mid + half_win) / tex_w_pow2;
            g_egcore_w8_hud_boxes[12].u0 = (u_mid - half_win) / tex_w_pow2;
            map_draw_x = 0x22D;
        }

        if (player_tex_z < half_win) {
            g_egcore_w8_hud_boxes[12].v0 = tex_y0 / tex_h_pow2;
            g_egcore_w8_hud_boxes[12].v1 = (tex_y0 + min_dim) / tex_h_pow2;
            map_draw_y = (s32)(((player_tex_z * 49.0f) * 2.0f) / min_dim) + 0x1B;
        } else if ((tex_h - half_win) < player_tex_z) {
            f32 v_end = tex_y0 + tex_h;
            g_egcore_w8_hud_boxes[12].v1 = v_end / tex_h_pow2;
            g_egcore_w8_hud_boxes[12].v0 = (v_end - min_dim) / tex_h_pow2;
            map_draw_y = (s32)((((player_tex_z - tex_h) * 49.0f) * 2.0f) / min_dim) + 0x7D;
        } else {
            f32 v_mid = tex_y0 + player_tex_z;
            g_egcore_w8_hud_boxes[12].v1 = (v_mid + half_win) / tex_h_pow2;
            g_egcore_w8_hud_boxes[12].v0 = (v_mid - half_win) / tex_h_pow2;
            map_draw_y = 0x4C;
        }

        EgCore_EmitDmaTexSprite(
            &g_egcore_hud_gif_tex0,
            &g_egcore_w8_hud_boxes[12],
            0x200,
            0x1D - (s32)g_egcore_hud_overlay.alpha,
            0x60,
            cfg->tint_color,
            z_fg);
        EgCore_FlushGifPacket(0x1C);

        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 1, 2, 2, 0, 0x40);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaAaLine(0x43, (s32)g_egcore_hud_overlay.pos_y + ((s32)g_egcore_hud_overlay.alpha - 1), 0x83, 0x0E, 0x40, 0, z_fg);
        EgCore_FlushGifPacket(0x14);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

        phase = g_egequip_default_state_id % 0x2CU;
        pulse_val = (s32)(sinf((f32)phase / 7.0f) * 60.0f) + 0x40;
        EgCore_EmitDmaTexSprite(
            &g_egcore_w8_tex0_28a8,
            &g_egcore_w8_hud_boxes[2],
            0x1FA,
            0x0E - (s32)g_egcore_hud_overlay.alpha,
            0x80,
            0x80,
            z_hi);
        EgCore_EmitDmaTexSprite(
            &g_egcore_w8_tex0_28b0,
            &g_egcore_w8_hud_boxes[4],
            0x22D,
            0x18 - (s32)g_egcore_hud_overlay.alpha,
            0x80,
            (s32)g_egcore_hud_overlay.wave_alpha,
            z_hi);

        if (g_egboot_active_camera_node.mode_flag != 1U &&
            g_egboot_active_camera_node.mode_flag != 3U &&
            g_egmenu_fx_player_state->state_flag != 0x11U) {
            s32 tri_x0;
            s32 tri_y0;
            s32 tri_x1;
            s32 tri_y1;
            s32 tri_x2;
            s32 tri_y2;
            f32 fov_half = g_egcore_w8_fov_half_angle;
            f32 angle;

            map_draw_x += 5;
            map_draw_y += 4;
            radar_dot_x = (radar_dot_x - 2) + map_draw_x;
            radar_dot_y = (radar_dot_y - 2) + map_draw_y;

            EgWorld_StepWrappedAngle(&g_egcore_hud_overlay.scale, g_egcore_hud_default_scale, g_egcore_w8_fov_step);
            angle = g_egcore_hud_overlay.scale;

            tri_x0 = map_draw_x + (s16)(s32)(sinf(angle) * 12.0f);
            tri_y0 = map_draw_y - (s16)(s32)(CRT__cosf(angle) * 12.0f);
            tri_x1 = map_draw_x + (s16)(s32)(sinf(angle + fov_half) * 8.0f);
            tri_y1 = map_draw_y - (s16)(s32)(CRT__cosf(angle + fov_half) * 8.0f);
            tri_x2 = map_draw_x + (s16)(s32)(sinf(angle - fov_half) * 8.0f);
            tri_y2 = map_draw_y - (s16)(s32)(CRT__cosf(angle - fov_half) * 8.0f);

            if (enemy_found == 1) {
                s32 dx = radar_dot_x - 0x22D;
                s32 dy = radar_dot_y - 0x4C;
                if ((dx * dx + dy * dy) < 0x900) {
                    s32 dot_color = (pulse_val << 17) | (pulse_val << 7) | (pulse_val >> 1);
                    EgCore_EmitDmaTexSprite(
                        &g_egcore_w8_tex0_28b0,
                        &g_egcore_w8_hud_boxes[4],
                        radar_dot_x,
                        radar_dot_y - (s32)g_egcore_hud_overlay.alpha,
                        0x80,
                        dot_color,
                        z_line);
                }
            }

            alpha_val = (s32)g_egcore_hud_overlay.alpha;
            EgCore_EmitDmaShadedTriangle(
                tri_x0,
                tri_y0 - alpha_val,
                tri_x1,
                tri_y1 - alpha_val,
                tri_x2,
                tri_y2 - alpha_val,
                0x7F,
                0x00FF0000,
                0x00FF0000,
                0x00FF0000,
                z_line);
        }
    } else {
        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 1, 2, 2, 0, 0x40);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaAaLine(0x43, (s32)g_egcore_hud_overlay.pos_y + ((s32)g_egcore_hud_overlay.alpha - 1), 0x83, 0x0E, 0x40, 0, z_fg);
        EgCore_FlushGifPacket(0x14);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

        if (mode != 0 && g_egcore_hud_overlay.pos_x == 0xF4) {
            EgBoot_SetGsTest(0x47, 1, 0, 0, 3, 0, 0, 1, 3);
            g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
            EgCore_EmitDmaAaLine(0x1E0, 0x160, 0x90, 0x18, 0x40, (s32)g_egcore_hud_overlay.window_tint_word, 2);
            EgCore_FlushGifPacket(0x14);
        }

        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    }

    EgCore_EmitDmaTexSprite(
        &g_egcore_w8_tex0_28b8,
        &g_egcore_w8_hud_boxes[5],
        0x44,
        (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
        0x80,
        0x6C,
        z_fg);

    g_egcore_w8_hud_boxes[6].w = (s16)(s32)g_egcore_hud_overlay.pulse_value;
    EgCore_EmitDmaTexSprite(
        &g_egcore_w8_tex0_28b8,
        &g_egcore_w8_hud_boxes[6],
        0x48,
        (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
        0x80,
        0x6C,
        z_fg);

    if (((s32)g_egcore_party_status.cur_hp * 6) / 125 < (s32)g_egcore_overlay_timer) {
        EgCore_EmitDmaTexSprite(
            &g_egcore_w8_tex0_28b8,
            &g_egcore_w8_hud_boxes[7],
            (s32)g_egcore_hud_overlay.pulse_value + 0x48,
            (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
            0x80,
            0x6C,
            z_fg);
    }

    if (mode == 0) {
        s32 cur_hp = (s32)g_egcore_party_status.cur_hp;
        s32 disp_hp = (s32)g_egcore_party_status.max_disp_hp;
        s32 ghost_w;

        if (cur_hp < disp_hp) {
            disp_hp = (s32)(u16)cur_hp;
            g_egcore_party_status.max_disp_hp = (s16)disp_hp;
        }
        if ((s32)(s16)disp_hp < (s32)g_egcore_w8_hp_ghost_val) {
            g_egcore_w8_hp_ghost_val = (s16)disp_hp;
        }

        EgCore_EmitDmaTexSprite(
            &g_egcore_w8_tex0_28b8,
            &g_egcore_w8_hud_boxes[19],
            0x44,
            (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
            0x80,
            0x6C,
            0x00800000);

        if ((s32)g_egcore_overlay_timer != 0) {
            ghost_w = ((s32)g_egcore_w8_hp_ghost_val * 0x77) / (s32)g_egcore_party_status.cur_hp;
        } else {
            ghost_w = 0;
        }
        g_egcore_w8_hud_boxes[20].w = (s16)ghost_w;
        EgCore_EmitDmaTexSprite(
            &g_egcore_w8_tex0_28b8,
            &g_egcore_w8_hud_boxes[20],
            0x48,
            (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
            0x80,
            0x6C,
            0x00800000);

        if (((s32)g_egcore_party_status.cur_hp * 6) / 125 < (s32)g_egcore_overlay_timer) {
            EgCore_EmitDmaTexSprite(
                &g_egcore_w8_tex0_28b8,
                &g_egcore_w8_hud_boxes[21],
                (s32)g_egcore_w8_hud_boxes[20].w + 0x48,
                (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha,
                0x80,
                0x6C,
                0x00800000);
        }
    }

    {
        s32 y_off = 0x4A;
        for (idx = 4; idx >= 0; idx--) {
            u32 side = g_egcore_party_status.active_side & 1U;
            s32 val = EgScript_UpdateEquipDurability(idx, 0, 0);
            s32 flag_val = EgScript_GetOrSetSlotBrokenFlag(idx, (s32)g_egcore_party_status.bank_slots[side][idx], 2);
            s16 bar_w = (s16)((val * 0x4A) / 1000);

            slot_values[idx] = val;
            slot_flags[idx] = flag_val;
            slot_dirty[idx] = 0;
            g_egcore_w8_hud_boxes[8].w = bar_w;

            if (val >= 0x0E) {
                EgCore_EmitDmaTexSprite(
                    &g_egcore_w8_tex0_28b8,
                    &g_egcore_w8_hud_boxes[8],
                    0x211,
                    (s32)g_egcore_hud_overlay.pos_x + (s32)g_egcore_hud_overlay.alpha + y_off,
                    0x80,
                    0x6C,
                    z_fg);
            }

            if (mode != 0 && (s32)g_egcore_hud_overlay.active_slot_idx == idx) {
                s16 delta_w = (s16)(((val - (s32)g_egcore_hud_overlay.prev_slot_value) * 0x4A) / 1000);
                g_egcore_w8_hud_boxes[23].w = delta_w;

                if (delta_w > 0) {
                    EgCore_EmitDmaTexSprite(
                        &g_egcore_w8_tex0_28b8,
                        &g_egcore_w8_hud_boxes[23],
                        (s32)g_egcore_w8_hud_boxes[8].w - ((s32)delta_w - 0x211),
                        (s32)g_egcore_hud_overlay.pos_x + (s32)g_egcore_hud_overlay.alpha + y_off,
                        0x80,
                        0x80,
                        3);
                    slot_dirty[idx] = 1;
                }
                if (g_egcore_w8_hud_boxes[23].w < 0) {
                    g_egcore_w8_hud_boxes[23].w = (s16)(-g_egcore_w8_hud_boxes[23].w);
                    EgCore_EmitDmaTexSprite(
                        &g_egcore_w8_tex0_28b8,
                        &g_egcore_w8_hud_boxes[23],
                        (s32)g_egcore_w8_hud_boxes[8].w + 0x211,
                        (s32)g_egcore_hud_overlay.pos_x + (s32)g_egcore_hud_overlay.alpha + y_off,
                        0x80,
                        0x80,
                        3);
                    slot_dirty[idx] = 1;
                }
            }

            if (val > 0 || flag_val != 0 || slot_dirty[idx] != 0) {
                EgCore_EmitDmaTexSprite(
                    &g_egcore_w8_tex0_28a0,
                    &g_egcore_w8_hud_boxes[1],
                    0x20A,
                    (s32)g_egcore_hud_overlay.pos_x + (y_off - 2) + (s32)g_egcore_hud_overlay.alpha,
                    0x80,
                    0x80,
                    z_fg);
            }

            y_off -= 0x12;
        }
    }

    EgCore_EmitDmaTexSprite(
        &g_egcore_w8_tex0_28a0,
        &g_egcore_w8_hud_boxes[0],
        0x1E,
        (s32)g_egcore_hud_overlay.pos_y + ((s32)g_egcore_hud_overlay.alpha - 3),
        0x80,
        0x6C,
        z_fg);

    if (mode != 0 && g_egcore_hud_overlay.pos_x == 0xF4) {
        EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28a0, &g_egcore_w8_hud_boxes[10], 0x1DE, 0x15A, 0x80, 0x80, 2);
        EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28a0, &g_egcore_w8_hud_boxes[11], 0x1DE, 0x16C, 0x80, 0x80, 2);
    }

    EgCore_FlushGifPacket(0x1C);

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

    EgCore_EmitDmaTexSprite(
        &g_egcore_w8_tex0_28b0,
        &g_egcore_w8_hud_boxes[3],
        0x19,
        (s32)g_egcore_hud_overlay.pos_y + ((s32)g_egcore_hud_overlay.alpha - 0x0A),
        0x7F,
        (s32)g_egcore_hud_overlay.wave_alpha,
        z_fg);

    {
        u32 side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_hud_overlay.slot_ids[side] != 0xFFU &&
            (g_egcore_hud_overlay.secondary_timer & 0x10U) == 0U) {
            EgCore_EmitDmaTexSprite(
                &g_egcore_w8_tex0_28b0,
                &g_egcore_w8_hud_boxes[11],
                0x1A,
                (s32)g_egcore_hud_overlay.pos_y + ((s32)g_egcore_hud_overlay.alpha - 0x10),
                0x7F,
                0x80,
                z_fg);
        }
    }

    if (mode == 0) {
        u32 side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_party_status.status_a[side] != 0U) {
            EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28d8, &g_egcore_w8_hud_boxes[24], 0xA6, (s32)g_egcore_hud_overlay.alpha + 0x1A4, 0x7F, 0x00A546B9, 0x00800000);
        }
        side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_party_status.status_b[side] != 0U) {
            EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28d8, &g_egcore_w8_hud_boxes[25], 0xB7, (s32)g_egcore_hud_overlay.alpha + 0x1A4, 0x7F, 0x005ADC00, 0x00800000);
        }
        side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_party_status.status_c[side] != 0U) {
            EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28d8, &g_egcore_w8_hud_boxes[26], 0xC8, (s32)g_egcore_hud_overlay.alpha + 0x1A5, 0x7F, 0x00E6C800, 0x00800000);
        }
        side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_party_status.status_d[side] != 0U) {
            EgCore_EmitDmaTexSprite(&g_egcore_w8_tex0_28d8, &g_egcore_w8_hud_boxes[27], 0xD9, (s32)g_egcore_hud_overlay.alpha + 0x1A4, 0x7F, 0x00DC3232, 0x00800000);
        }
    }

    EgCore_FlushGifPacket(0x1C);
    EgCore_BeginGifTexPacket(&g_egcore_w8_tex0_28c0);

    {
        s32 y_off = 0x48;
        s32 z_num_a = (mode != 0) ? 5 : 0x00800002;
        s32 z_num_b = (mode != 0) ? 5 : 0x00800002;

        for (idx = 4; idx >= 0; idx--) {
            if (slot_values[idx] > 0 || slot_flags[idx] != 0 || slot_dirty[idx] != 0) {
                const EmitMeshBatchEgCoreBoxOutlineSpec *icon_box = &g_egcore_w8_hud_boxes[14 + idx];
                s32 base_y = (s32)g_egcore_hud_overlay.pos_x + y_off + (s32)g_egcore_hud_overlay.alpha;

                EgCore_EmitDmaBoxOutline(icon_box, 0x1F7, base_y + 2, 0x7F, 0x20, z_fg);
                EgCore_EmitDmaBoxOutline(icon_box, 0x1F6, base_y, 0x7F, 0xE0, z_fg);
            }

            if (mode == 0 || (s32)g_egcore_hud_overlay.active_slot_idx != idx) {
                if (slot_values[idx] > 0 || slot_flags[idx] != 0) {
                    s32 digits_flags = (slot_flags[idx] == 0) ? 5 : 0x15;
                    EgCore_DrawDigitString(
                        slot_values[idx],
                        digits_flags,
                        0x226,
                        (s32)g_egcore_hud_overlay.pos_x + y_off + (s32)g_egcore_hud_overlay.alpha,
                        0x7F,
                        z_num_a);
                }
            } else if (slot_values[idx] > 0 || slot_flags[idx] != 0 || slot_dirty[idx] != 0) {
                s32 delta = slot_values[idx] - (s32)g_egcore_hud_overlay.prev_slot_value;
                s32 digits_flags;

                if (slot_flags[idx] != 0 || delta < 0) {
                    digits_flags = 0x25;
                } else {
                    digits_flags = (delta < 1) ? 0x15 : 5;
                }
                EgCore_DrawDigitString(
                    (s32)g_egcore_hud_overlay.prev_slot_value,
                    digits_flags & 0xFF,
                    0x226,
                    (s32)g_egcore_hud_overlay.pos_x + y_off + (s32)g_egcore_hud_overlay.alpha,
                    0x7F,
                    z_num_b);
            }

            y_off -= 0x12;
        }
    }

    if (g_egcore_hud_overlay.pos_y >= 0x16F) {
        s32 max_hp = (s32)g_egcore_overlay_timer;
        s32 hp_pct = (max_hp != 0) ? (((s32)g_egcore_w8_hp_ghost_val * 100) / max_hp) : 0;
        s32 above_19 = (19 < hp_pct) ? 1 : 0;
        s32 box_color = above_19 ? 0x80 : 0x00207070;

        EgCore_EmitDmaBoxOutline(&g_egcore_w8_hud_boxes[9], 0x57, (s32)g_egcore_hud_overlay.alpha + 0x172, 0x7F, 0x20, z_fg);
        EgCore_EmitDmaBoxOutline(&g_egcore_w8_hud_boxes[9], 0x55, (s32)g_egcore_hud_overlay.alpha + 0x170, 0x7F, box_color, z_fg);
        EgCore_DrawDigitString(
            (0x62 < hp_pct) ? 100 : hp_pct,
            above_19 ? 4 : 0x44,
            0x84,
            (s32)g_egcore_hud_overlay.alpha + 0x16E,
            0x7F,
            z_fg);
    }

    {
        u32 side = g_egcore_party_status.active_side & 1U;
        if (g_egcore_hud_overlay.slot_ids[side] != 0xFFU &&
            (g_egcore_hud_overlay.secondary_timer & 0x10U) == 0U) {
            s32 val = EgAi_UpdateSlotEntryCount((s32)g_egcore_hud_overlay.slot_ids[side] * 10 + (s32)side + 0x1F40, 0, 2);
            EgCore_DrawDigitString(val, 0, 6, (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha + 0x12, 0x7F, z_hi);
        }
    }

    if ((g_egcore_hud_overlay.primary_timer & 0x10U) == 0U) {
        u32 side = g_egcore_party_status.active_side & 1U;
        EgCore_DrawDigitString(
            g_egcore_party_status.scores[side],
            4,
            0x62,
            (s32)g_egcore_hud_overlay.pos_y + (s32)g_egcore_hud_overlay.alpha + 0x14,
            0x7F,
            z_fg);
    }

    {
        s32 clamped_hp = (s32)g_egcore_overlay_timer;
        if (clamped_hp < 0) {
            clamped_hp = 0;
        } else if ((s32)g_egcore_party_status.cur_hp < clamped_hp) {
            clamped_hp = (s32)g_egcore_party_status.cur_hp;
        }

        if (mode != 0 && g_egcore_hud_overlay.pos_x == 0xF4) {
            s32 cur_hp = (s32)g_egcore_party_status.cur_hp;
            s32 prev_hp = (s32)g_egcore_hud_overlay.prev_hp_value;
            s32 hp_delta = cur_hp - prev_hp;
            s32 cur_flags = (clamped_hp * 0x14 < prev_hp) ? 0x14 : 4;
            s32 prev_flags = (hp_delta < 0) ? 0x25 : ((hp_delta < 1) ? 0x15 : 5);

            EgCore_DrawDigitString(clamped_hp, cur_flags & 0xFF, 0x52, 0x15C, 0x7F, 4);
            EgCore_DrawDigitString(prev_hp, prev_flags & 0xFF, 0x88, 0x162, 0x7F, 5);
            EgCore_EmitDmaBoxOutline(&g_egcore_w8_hud_boxes[22], 0x90, 0x163, 0x7F, 0x20, 4);
            EgCore_EmitDmaBoxOutline(&g_egcore_w8_hud_boxes[22], 0x8E, 0x161, 0x7F, 0x6C, 5);
        } else if (clamped_hp * 5 < (s32)g_egcore_party_status.cur_hp &&
                   clamped_hp != 0 &&
                   (g_egequip_default_state_id % 0x78U) == 0U) {
            (void)EgWorld_PlaySoundEffectAtTarget(g_egfield_spawn_pos, g_egfield_warp_sound_handle, 0x12, -1, 0, 0x3F, -1, -1, 0);
        }
    }

    EgCore_FlushGifPacket(0x10);

    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    {
        s32 y_hi = 0x55;
        s32 y_lo = 0x49;
        for (idx = 4; idx >= 0; idx--) {
            if (slot_values[idx] == 0 && slot_flags[idx] != 0) {
                s32 base_y = (s32)g_egcore_hud_overlay.pos_x + (s32)g_egcore_hud_overlay.alpha;
                EgCore_EmitDmaLineQuad(0x1F5, base_y + y_lo, 0x205, base_y + y_hi, 0x7F, 0x00FF1010, 0x00FF1010, z_line);
                EgCore_EmitDmaLineQuad(0x205, base_y + y_lo, 0x1F5, base_y + y_hi, 0x7F, 0x00FF1010, 0x00FF1010, z_line);
            }
            y_hi -= 0x12;
            y_lo -= 0x12;
        }
    }
    EgCore_FlushGifPacket(0x14);

    if (mode != 0 && g_egcore_hud_overlay.pos_x == 0xF4) {
        u32 side = g_egcore_party_status.active_side & 1U;
        u8 item_slot = g_egcore_party_status.bank_slots[side][7];

        if (item_slot != 0x63U) {
            u8 cat = g_egcore_hud_overlay.selected_categories[side];
            item_name_buf[0] = g_egcore_w8_hud_item_prefix_char;
            if (EgScript_GetOrSetSlotBrokenFlag((s32)cat, (s32)g_egcore_party_status.bank_slots[side][cat], 2) != 0) {
                eg_strcat_u8(item_name_buf, g_egcore_w8_hud_item_prefix_str);
            }
            side = g_egcore_party_status.active_side & 1U;
            item_slot = g_egcore_party_status.bank_slots[side][7];
            eg_strcat_u8(item_name_buf, g_egscript_inventory_blocks[((u32)item_slot + 0x2BCU) * 2U + side]->name);
            EgCore_DrawFormattedText(item_name_buf, 0x1DE, 0x163, 0x7F, 2, 0x40, 0);
        }
    }

    EgCore_DrawAttachmentOverlays(mode);
}

void EgCore_TriggerEntityAttachment(EgCoreEntityBody *entity, s32 kind) {
    s16 model_id = entity->model_id;
    u32 idx;

    if (8000.0f < g_egcore_model_specs[model_id].cull_dist) {
        return;
    }

    if (kind == 3) {
        u32 r = (u32)rand() & 0xFFFFU;
        u32 scaled = (r * 0x64U) >> 16;
        u32 thresh = (u32)entity->sub->info->chance_factor * 5U + 0x28U;
        if (thresh < scaled) {
            return;
        }
    }

    if (kind == 3 || kind == 6) {
        u32 r = (u32)rand() & 0xFFFFU;
        u32 scaled = (r * 0x64U) >> 16;
        s32 cur_model = (s32)entity->model_id;
        s32 denom = (s32)entity->stat_200;
        s32 thresh = (((s32)g_egcore_model_specs[cur_model].attach_chance * 50) / denom) + 50;
        if (scaled < (u32)thresh) {
            return;
        }
    }

    for (idx = 0U; idx < EGCORE_ATTACH_SLOT_COUNT; idx++) {
        EgCoreAttachSlot *slot = &g_egcore_attach_slots[idx];
        if (slot->status >= 3U && slot->owner == entity) {
            if ((s32)slot->status == kind) {
                return;
            }
            slot->owner = entity;
            slot->status = (u8)kind;
            slot->timer = 0;
            return;
        }
    }

    for (idx = 0U; idx < EGCORE_ATTACH_SLOT_COUNT; idx++) {
        EgCoreAttachSlot *slot = &g_egcore_attach_slots[idx];
        if (slot->status == 0U) {
            slot->owner = entity;
            slot->status = (u8)kind;
            slot->timer = 0;
            return;
        }
    }
}
