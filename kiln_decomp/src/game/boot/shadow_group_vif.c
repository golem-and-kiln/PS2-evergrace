#include "boot/shadow_group_vif.h"

static void egboot_w16_render_equip_shadow_slots(
    EgBootW16SceneNode220 *node,
    u32 tbp_addr,
    f32 shadow_scale,
    const EgBootW16SceneNode *equip_slots,
    EgBootW16RigPart *fallback_rig) {
    s32 slot_idx;

    EgCore_RenderEntityModel(node, tbp_addr, 9U, shadow_scale);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        u32 slot_bit = EGBOOT_W16_OVERLAY_SLOT_MASK_BASE << (u32)slot_idx;

        if ((g_egscript_overlay_config.active_mask & slot_bit) != 0U) {
            node->base.skel_meta = equip_slots[slot_idx].skel_meta;
            EgCore_RenderEntityModel(node, tbp_addr, 0U, shadow_scale);
        }
    }
    EgCore_RenderEntityModel(node, tbp_addr, 0xAU, shadow_scale);
    node->base.skel_meta = fallback_rig;
}

static void egboot_w16_submit_receiver_shadows(
    EgBootW16SceneNode220 *node,
    u32 tbp_addr,
    f32 shadow_scale,
    f32 dist_bias,
    f32 y_cutoff,
    s32 run_list_a,
    s32 run_list_b) {
    s32 idx;

    if (run_list_a != 0) {
        for (idx = 0; idx < g_egboot_entity_a_count; idx++) {
            EgBootW16SceneNode220 *ent = &g_egboot_entity_a_list[idx];
            EgBootW16RigPart *ent_skel;
            EgBootW16Vec4 abs_diff;
            f32 max_dist;

            if (ent->base.culled_flag_142 != 0U || ent->base.dirty_state_145 != 2U) {
                continue;
            }
            if (ent->base.pos.y < y_cutoff) {
                continue;
            }
            ent_skel = ent->base.skel_meta;
            if (ent_skel->extra_18 == NULL || (ent_skel->flags_24->skip_receiver_shadow_10 & 0x2U) != 0U) {
                continue;
            }

            abs_diff = egboot_w16_abs_diff_xyz(&ent->base.pos, &node->base.pos);
            max_dist = dist_bias + ent_skel->extra_1c->radius_00;
            if (max_dist <= abs_diff.x || max_dist <= abs_diff.z) {
                continue;
            }

            EgBoot_BuildNodeShadowMatrixRelative(&ent->base, &node->base.pos, shadow_scale);
            g_egboot_vif_packet_cursor = EgBoot_BuildActorVifChain(
                &ent->base,
                &g_egboot_vif_chain_tags[g_egboot_vif_buffer_index][0].bucket,
                g_egboot_vif_packet_cursor,
                tbp_addr,
                5);
        }
    }

    if (run_list_b != 0) {
        for (idx = 0; idx < g_egboot_entity_b_count; idx++) {
            EgBootW16SceneNode200 *ent = &g_egboot_entity_b_list[idx];
            EgBootW16RigPart *ent_skel;
            EgBootW16Vec4 abs_diff;
            f32 max_dist;

            if (ent->base.culled_flag_142 != 0U || ent->base.shadow_culled_143 != 0U || ent->base.dirty_state_145 != 2U) {
                continue;
            }
            if (ent->base.pos.y < y_cutoff) {
                continue;
            }
            ent_skel = ent->base.skel_meta;
            if (ent_skel->extra_18 == NULL || (ent_skel->flags_24->shadow_group_mask_11 & 0x2U) != 0U) {
                continue;
            }

            abs_diff = egboot_w16_abs_diff_xyz(&ent->base.pos, &node->base.pos);
            max_dist = dist_bias + (ent_skel->extra_1c->radius_00 * ent->base.scale.x);
            if (max_dist <= abs_diff.x || max_dist <= abs_diff.z) {
                continue;
            }

            if (ent_skel->ref_10 != NULL) {
                EgBoot_BuildNodeShadowMatrixRelative(&ent->base, &node->base.pos, shadow_scale);
                g_egboot_vif_packet_cursor = EgBoot_BuildActorVifChain(
                    &ent->base,
                    &g_egboot_vif_chain_tags[g_egboot_vif_buffer_index][0].bucket,
                    g_egboot_vif_packet_cursor,
                    tbp_addr,
                    5);
            } else {
                EgCore_DrawEntityShadowVolume(ent, node, shadow_scale);
            }
        }
    }
}

static void egboot_w16_emit_glyph_rect(
    EgBootW16Qword *out,
    const EgBootW16Qword *color,
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1) {
    out[0].words[0] = 0x40U;
    out[0].words[1] = 0U;
    out[0].words[2] = 0U;
    out[0].words[3] = 0U;
    out[1] = *color;
    out[2].words[0] = (u32)x0 << 4;
    out[2].words[1] = (u32)y0 << 4;
    out[2].words[2] = 0U;
    out[2].words[3] = 0U;
    out[3].words[0] = 0x1C0U;
    out[3].words[1] = 0x200U;
    out[3].words[2] = 0U;
    out[3].words[3] = 0U;
    out[4] = *color;
    out[5].words[0] = (u32)x1 << 4;
    out[5].words[1] = (u32)y1 << 4;
    out[5].words[2] = 0U;
    out[5].words[3] = 0U;
}

/* 0x00107F80 */
EgBootW16Qword *EgBoot_BuildShadowGroupVifChain(
    EgBootW16SceneNode *node,
    EgBootW16OtBucket *ot_bucket,
    EgBootW16Qword *out_pkt) {
    u32 prev_head = ot_bucket->head;
    void *gs_offset_target = (g_egcore_display_env_flag != 0)
        ? g_egboot_gs_offset_target_a
        : g_egboot_gs_offset_target_b;
    EgBootW16SceneNode *const *children;
    EgBootW16SceneNode *const *cursor;
    /* Original MIPS tested uninitialized $s1 against children[0] before the loop; initialize to NULL. */
    EgBootW16SceneNode *child = NULL;
    EgBootW16Qword *cursor_pkt;
    s32 shadow_count = 0;

    ot_bucket->head = (u32)(uintptr_t)out_pkt;
    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = (u32)(uintptr_t)gs_offset_target;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;
    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;
    cursor_pkt = out_pkt + 2;

    children = node->user_data->children_10;
    cursor = children;
    while (*cursor != NULL) {
        cursor++;
    }

    if (child != children[0]) {
        cursor--;
        do {
            child = *cursor;
            if (child->shadow_culled_143 == 0U && child->skel_meta->ref_10 != NULL) {
                shadow_count++;
                EgBoot_UpdateNodeTransformWithBob(child);
                EgCore_BuildEntityTransformMatrix(
                    node,
                    child,
                    child->user_data->matrix_14,
                    node->user_data->scale_00);
                cursor_pkt = EgBoot_BuildActorVifChainAlt(
                    child,
                    ot_bucket,
                    cursor_pkt,
                    (s32)(child->skel_meta->flags_24->shadow_group_mask_11 & 0x8U));
            }
            cursor--;
        } while (child != node->user_data->children_10[0]);
    }

    if (shadow_count != 0) {
        u32 tail_prev_head = ot_bucket->head;

        ot_bucket->head = (u32)(uintptr_t)cursor_pkt;
        cursor_pkt[0].words[0] = 0x50000000U;
        cursor_pkt[0].words[1] = (u32)(uintptr_t)g_egcore_w7_env_pkt_head;
        cursor_pkt[0].words[2] = 0U;
        cursor_pkt[0].words[3] = 0U;
        cursor_pkt[1].words[0] = 0x20000000U;
        cursor_pkt[1].words[1] = tail_prev_head;
        cursor_pkt[1].words[2] = 0U;
        cursor_pkt[1].words[3] = 0U;
        cursor_pkt += 2;
    }

    return cursor_pkt;
}

/* 0x001084A0 */
void EgBoot_RenderNodeShadowPass(EgBootW16SceneNode220 *node, u32 flags) {
    u8 node_mode;
    u32 tbp_addr;
    /* Original MIPS left $s1, $f20, and $f22 uninitialized on fallback switch cases (5..8, default); initialize to 0/0.0f. */
    u32 uninit_mode_mask = 0U;
    f32 shadow_scale = 0.0f;
    f32 dist_bias = 0.0f;
    s32 run_list_a = 0;
    s32 run_list_b = 0;
    f32 y_cutoff;

    if (node->base.skel_meta == NULL) {
        return;
    }

    node_mode = node->base.cull_render_mode_141;
    if (node_mode == 0U || (node_mode >= 3U && node_mode < 5U)) {
        if (node->base.ot_bucket_134 < EGBOOT_W16_OT_MIN_BUCKET) {
            return;
        }
    }

    GifDma_SendDefaultChain();
    node_mode = node->base.cull_render_mode_141;
    tbp_addr = (g_egboot_vif_buffer_index == 0U)
        ? EGBOOT_W16_SHADOW_PASS_TAG_A
        : EGBOOT_W16_SHADOW_PASS_TAG_B;

    switch (node_mode) {
        case 1: {
            EgBootW16SceneNode *const *cursor;
            EgBootW16SceneNode *child;

            EgCore_ClearRenderTargetRegion(EGBOOT_W16_SHADOW_PASS_TAG_A);
            cursor = node->base.user_data->children_10;
            child = *cursor;
            while (child != NULL) {
                if (child->dirty_state_145 != 0U && child->shadow_culled_143 == 0U) {
                    u32 alt_flag;

                    EgBoot_UpdateNodeTransformWithBob(child);
                    alt_flag = ((child->skel_meta->flags_24->shadow_group_mask_11 & 0x8U) != 0U) ? 4U : 0U;
                    EgCore_DrawEntityMeshPass(
                        node,
                        child,
                        EGBOOT_W16_SHADOW_PASS_TAG_A,
                        alt_flag,
                        node->base.user_data->scale_00);
                }
                cursor++;
                child = *cursor;
            }
            EgCore_SubmitDisplayEnvPacket();
            EgCore_DrawEntityShadowProjective(
                node,
                node->base.user_data->target_pos_18,
                node->base.user_data->scale_00);
            return;
        }

        case 0:
            shadow_scale = g_egboot_w16_shadow_scale_case0;
            dist_bias = g_egfield_spawn_pos.body_radius_2ac;
            if ((flags & 1U) != 0U) {
                if (egboot_w16_is_spawn_player(node) != 0) {
                    egboot_w16_render_equip_shadow_slots(
                        node,
                        tbp_addr,
                        shadow_scale,
                        g_egfield_equip_slots,
                        &g_egfield_player_rigs[9]);
                } else {
                    egboot_w16_render_equip_shadow_slots(
                        node,
                        tbp_addr,
                        shadow_scale,
                        g_egmenu_alt_sub_entities,
                        &g_egrender_secondary_templates[9]);
                }
            }
            run_list_a = 1;
            run_list_b = 2;
            break;

        case 2: {
            const EgBootW16EntityExtra1C *extra = node->base.skel_meta->extra_1c;
            f32 height_span = (extra->max_y_10 * node->base.scale.y)
                - (extra->min_y_0c * node->base.scale.y);

            dist_bias = (extra->radius_00 * node->base.scale.x) + EGBOOT_W16_DEFAULT_DIST_BIAS;
            shadow_scale = (EGBOOT_W16_CASE2_SCALE_NUM / height_span) * g_egboot_w16_shadow_scale_case2;
            if ((flags & 1U) != 0U) {
                EgCore_RenderEntityModel(node, tbp_addr, 3U, shadow_scale);
            }
            run_list_a = 1;
            run_list_b = 0;
            break;
        }

        case 3:
            shadow_scale = g_egboot_w16_shadow_scale_case3_init;
            dist_bias = node->radius_208;
            if ((flags & 1U) != 0U) {
                u8 sub_mode = node->sub_mode_219;

                if (sub_mode == 0U) {
                    EgCore_RenderEntityModel(node, tbp_addr, 3U, shadow_scale);
                } else if (sub_mode == 1U) {
                    EgBootW16RigPart *saved_skel = node->base.skel_meta;
                    void *saved_anim = node->base.anim_118;
                    s32 rig_idx;

                    node->base.anim_118 = g_egmenu_fx_player_state;
                    EgCore_RenderEntityModel(node, tbp_addr, 9U, shadow_scale);
                    for (rig_idx = 0; rig_idx < 4; rig_idx++) {
                        node->base.skel_meta = &g_egfield_player_rigs[rig_idx];
                        EgCore_RenderEntityModel(node, tbp_addr, 0U, g_egboot_w16_shadow_scale_case3_part);
                    }
                    EgCore_RenderEntityModel(node, tbp_addr, 0xAU, g_egboot_w16_shadow_scale_case3_end);
                    node->base.skel_meta = saved_skel;
                    node->base.anim_118 = saved_anim;
                } else if (sub_mode == 2U) {
                    return;
                }
            }
            run_list_a = 1;
            run_list_b = 2;
            shadow_scale /= node->base.scale.x;
            break;

        case 4:
            shadow_scale = g_egboot_w16_shadow_scale_case4;
            dist_bias = EGBOOT_W16_DEFAULT_DIST_BIAS;
            if ((flags & 1U) != 0U) {
                EgCore_RenderEntityModel(node, tbp_addr, 3U, shadow_scale);
            }
            run_list_a = 1;
            run_list_b = 2;
            break;

        case 9:
            shadow_scale = g_egboot_w16_shadow_scale_case9;
            dist_bias = EGBOOT_W16_DEFAULT_DIST_BIAS;
            if ((flags & 1U) != 0U) {
                EgCore_RenderEntityModel(node, tbp_addr, 3U, shadow_scale);
            }
            shadow_scale /= node->base.scale.x;
            run_list_a = 1;
            run_list_b = 2;
            break;

        case 5:
        case 6:
        case 7:
        case 8:
        default:
            run_list_b = (s32)(uninit_mode_mask & 0x2U);
            run_list_a = (s32)(uninit_mode_mask & 0x1U);
            break;
    }

    y_cutoff = node->base.pos.y - EGBOOT_W16_SHADOW_Y_RANGE;
    EgBoot_InitVif1BufferChain();
    egboot_w16_submit_receiver_shadows(
        node,
        tbp_addr,
        shadow_scale,
        dist_bias,
        y_cutoff,
        run_list_a,
        run_list_b);
    EgBoot_KickVif1BufferChain();
}

/* 0x0010ABF0 */
void EgBoot_DrawGlyphGrid(
    const u16 *text_ids,
    const EgBootW16Qword *color,
    s32 cell_w,
    s32 cell_h,
    s32 origin_x,
    s32 origin_y,
    s32 cols,
    s32 rows,
    s32 max_glyphs) {
    EgBootW16Qword shadow_color;
    EgBootW16Qword *pkt = egboot_w16_gif_buf(g_egcore_gif_buffer_index);
    s32 hdr_copied = 0;
    s32 row;

    shadow_color.words[0] = 0x20U;
    shadow_color.words[1] = 0x20U;
    shadow_color.words[2] = 0x20U;
    shadow_color.words[3] = 0x80U;

    pkt[0].words[0] = 0x8005U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0xEU;
    pkt[0].words[3] = 0U;

    pkt[1].dwords[0] = (g_egcore_zbuf_base_page & 0x1FFULL) | 0x0000000131000000ULL;
    pkt[1].dwords[1] = 0x4EULL;

    pkt[2].dwords[0] = 0x00033001ULL;
    pkt[2].dwords[1] = 0x47ULL;

    pkt[3].dwords[0] = 0x44ULL;
    pkt[3].dwords[1] = 0x42ULL;

    pkt[4].dwords[0] = 0x60ULL;
    pkt[4].dwords[1] = 0x14ULL;

    pkt[5].dwords[0] = 0x8007FC6555407FE0ULL;
    pkt[5].dwords[1] = 0x6ULL;

    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt, 6U);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;

    if (rows <= 0 || max_glyphs <= 0) {
        return;
    }

    for (row = 0; row < rows && (row * cols) < max_glyphs; row++) {
        s32 col;

        if (cols <= 0) {
            continue;
        }

        for (col = 0; col < cols && ((row * cols) + col) < max_glyphs; col++) {
            s32 x0 = origin_x + (col * cell_w) + EGBOOT_W16_SCREEN_OFFSET_X;
            s32 y0 = origin_y + (row * cell_h) + EGBOOT_W16_SCREEN_OFFSET_Y;
            s32 x1 = x0 + cell_w;
            s32 y1 = y0 + cell_h;
            EgBootW16Qword *glyph_pkt;
            EgBootW16Qword *out;

            EgAnim_InitGridSpritesB(*text_ids, egboot_w16_scratchpad_ptr());
            text_ids++;

            EgBoot_UploadGsTexture(
                egboot_w16_scratchpad_ptr(),
                EGBOOT_W16_GLYPH_UPLOAD_TBP,
                0,
                0,
                EGBOOT_W16_GLYPH_UPLOAD_DIM,
                EGBOOT_W16_GLYPH_UPLOAD_DIM,
                EGBOOT_W16_GLYPH_UPLOAD_PSM);

            glyph_pkt = egboot_w16_gif_buf(g_egcore_gif_buffer_index);
            if (hdr_copied < 2) {
                glyph_pkt[0] = g_eganim_w9_glyph_gif_header[0];
                glyph_pkt[1] = g_eganim_w9_glyph_gif_header[1];
                glyph_pkt[2] = g_eganim_w9_glyph_gif_header[2];
                hdr_copied++;
            }
            out = glyph_pkt + 3;

            egboot_w16_emit_glyph_rect(out, &shadow_color, x0 + 1, y0 + 1, x1 + 1, y1 + 1);
            egboot_w16_emit_glyph_rect(out + 6, color, x0, y0, x1, y1);

            GifDma_SendScratchpadChain(
                (u32)(uintptr_t)glyph_pkt,
                egboot_w16_qwc_diff(out + 12, glyph_pkt));
            g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
        }
    }
}
