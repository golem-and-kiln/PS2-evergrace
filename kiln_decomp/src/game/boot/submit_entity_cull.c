#include "boot/submit_entity_cull.h"

static void egboot_w9_init_frustum_cone(
    EgBootW9FrustumCone *cone,
    f32 pitch_limit,
    f32 fov_base,
    f32 back_offset) {
    f32 pitch = g_egfield_env_matrices.pitch;
    f32 abs_pitch = (0.0f < pitch) ? pitch : -pitch;
    f32 half_fov = abs_pitch + fov_base;
    f32 yaw = g_egfield_env_matrices.yaw;

    cone->enable_cone_cull = (abs_pitch <= pitch_limit) ? 1 : 0;
    cone->draw_dist = g_egboot_cull_draw_distance;
    cone->origin_x = g_egfield_env_matrices.cam_pos.x - (sinf(yaw) * back_offset);
    cone->origin_z = g_egfield_env_matrices.cam_pos.z - (CRT__cosf(yaw) * back_offset);
    cone->left_sin = sinf(yaw - half_fov);
    cone->left_cos = CRT__cosf(yaw - half_fov);
    cone->right_sin = sinf(yaw + half_fov);
    cone->right_cos = CRT__cosf(yaw + half_fov);
}

static s32 egboot_w9_passes_frustum_cull(
    const EgBootW9RenderEntity *node,
    const EgBootW9FrustumCone *cone,
    f32 y_offset) {
    EgBootW9Vec4 test_pos = node->pos;
    EgBootW9Vec4 abs_delta;

    test_pos.y += y_offset;
    abs_delta = egboot_w9_vu0_abs_xyz(egboot_w9_vu0_sub_xyz(test_pos, g_egfield_w8_cam_pos));
    if ((cone->draw_dist < abs_delta.x) ||
        (cone->draw_dist < abs_delta.y) ||
        (cone->draw_dist < abs_delta.z)) {
        return 0;
    }

    if (cone->enable_cone_cull != 0) {
        f32 rel_x = node->pos.x - cone->origin_x;
        f32 rel_z = node->pos.z - cone->origin_z;
        if ((cone->left_cos * rel_x) < (cone->left_sin * rel_z)) {
            return 0;
        }
        if ((cone->right_sin * rel_z) < (cone->right_cos * rel_x)) {
            return 0;
        }
    }

    return 1;
}

static void egboot_w9_link_ot_head(EgBootW9RenderEntity *node, void **ot_slot) {
    node->ot_next = *ot_slot;
    *ot_slot = node;
}

static void egboot_w9_write_strip_header(
    EgBootW9Qword **pkt_ptr,
    EgBootW9Qword *gif_tag_buf,
    const EgBootW9Qword *prim_gif_tag,
    const EgBootW9StripHeader *strip,
    u8 flag_13f,
    u64 tex0_override,
    u64 tex_dword_28,
    u64 tex_dword_18,
    u32 gif_prim_flag_lo,
    u32 gif_prim_flag_hi) {
    EgBootW9Qword *pkt = *pkt_ptr;
    u32 vtx_count = strip->vtx_count_02;
    u32 prim = strip->prim_00;

    gif_tag_buf->words[0] = vtx_count | 0x8000U;
    pkt[0] = *prim_gif_tag;
    pkt += 1;

    if (flag_13f == 0U) {
        pkt[0].dwords[0] = strip->dword_08;
        pkt[0].dwords[1] = 0x47ULL;
        pkt[1].dwords[0] = strip->dword_10;
        pkt[1].dwords[1] = 0x42ULL;
        gif_tag_buf->words[1] = ((prim | gif_prim_flag_lo) << 15) | 0x30004000U;
    } else {
        pkt[0].dwords[0] = 0x00073001ULL;
        pkt[0].dwords[1] = 0x47ULL;
        pkt[1].dwords[0] = tex0_override;
        pkt[1].dwords[1] = 0x42ULL;
        gif_tag_buf->words[1] = ((prim | gif_prim_flag_hi) << 15) | 0x30004000U;
    }

    pkt[2].dwords[0] = tex_dword_28;
    pkt[2].dwords[1] = 0x14ULL;
    pkt[3].dwords[0] = tex_dword_18;
    pkt[3].dwords[1] = 0x6ULL;
    pkt += 4;

    pkt[0] = *gif_tag_buf;
    *pkt_ptr = pkt + 1;
}

static EgBootW9Qword *egboot_w9_flush_gif_buffer(EgBootW9Qword *pkt) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW9Qword *base_ptr = egboot_w9_gif_buf(buf_idx);
    u32 next_idx;

    GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w9_qwc_diff(pkt, base_ptr));
    next_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    g_egcore_gif_buffer_index = next_idx;
    return egboot_w9_gif_buf(next_idx);
}

static void egboot_w9_flush_gif_if_nonempty(EgBootW9Qword *pkt) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW9Qword *base_ptr = egboot_w9_gif_buf(buf_idx);

    if (pkt != base_ptr) {
        GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w9_qwc_diff(pkt, base_ptr));
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

/* 0x001051D0 */
void EgBoot_CullAndSubmitMenuSceneNodes(void) {
    EgBootW9FrustumCone cone;
    s32 i;

    egboot_w9_init_frustum_cone(
        &cone,
        g_egboot_w9_cull_pitch_limit_a,
        g_egboot_w9_cull_fov_base_a,
        g_egboot_w9_cull_back_offset_a);

    for (i = 0; i < EGBOOT_W9_TASK_ENTITY_COUNT; i++) {
        EgBootW9RenderEntity *node = &g_egmenu_task_entities[i];
        const EgBootW9MenuTaskSlot *task = &g_egmenu_tasks[i];
        const EgBootW9EntityFlags24 *flags_24;
        s32 ot_bucket;

        node->vis_stage = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if (task->disabled_341 == 1) {
            continue;
        }
        if (egboot_w9_passes_frustum_cull(node, &cone, 0.0f) == 0) {
            continue;
        }

        node->vis_stage = 1U;
        EgBoot_UpdateNodeTransformModeC(node);

        if (node->skel_meta->cull_box != NULL) {
            if (EgField_IsCullBoxVisible(node->skel_meta->cull_box) == 0) {
                continue;
            }
        }

        node->vis_stage += 1U;
        ot_bucket = (s32)(node->model_view_matrix.cols[3].z / g_egboot_w9_ot_depth_scale_a) + 2;
        node->ot_bucket = ot_bucket;
        if ((ot_bucket < EGBOOT_W9_OT_MIN_BUCKET) || (ot_bucket >= EGBOOT_W9_OT_MAX_BUCKET)) {
            node->vis_stage = 0U;
            continue;
        }

        node->cb_124 = EgBoot_TransformProjectVerts;
        node->cb_128 = NULL;
        node->cb_12c = egboot_w9_as_cb_scale(EgBoot_ScaleVec4ByConst);
        node->cb_130 = EgBoot_SubmitEntityGifTexturedConstLitSubdiv;

        flags_24 = node->skel_meta->flags_24;
        if (flags_24->force_ot_table_a_01 != 0U) {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[ot_bucket]);
        } else if (flags_24->fallback_ot_or_dist_03 != 0U) {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_b[EGBOOT_W9_OT_FALLBACK_IDX]);
        } else {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_b[ot_bucket]);
        }
    }

    for (i = 0; i < EGBOOT_W9_MENU_ENTITY_COUNT; i++) {
        EgBootW9RenderEntity *node = &g_egmenu_entities[i];
        const EgBootW9MenuTaskSlot *slot = &g_egmenu_render_slots[i];
        const EgBootW9EntityFlags24 *flags_24;
        s32 ot_bucket;

        node->vis_stage = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if (slot->disabled_341 == 1) {
            continue;
        }
        if (egboot_w9_passes_frustum_cull(node, &cone, 0.0f) == 0) {
            continue;
        }

        node->vis_stage = 1U;
        EgBoot_UpdateNodeTransformModeC(node);

        if (node->skel_meta->cull_box != NULL) {
            if (EgField_IsCullBoxVisible(node->skel_meta->cull_box) == 0) {
                continue;
            }
        }

        node->vis_stage += 1U;
        ot_bucket = (s32)(node->model_view_matrix.cols[3].z / g_egboot_w9_ot_depth_scale_b) + 2;
        node->ot_bucket = ot_bucket;
        if (ot_bucket >= EGBOOT_W9_OT_MAX_BUCKET) {
            node->vis_stage = 0U;
            continue;
        }

        node->cb_124 = EgBoot_TransformProjectVerts;
        node->cb_128 = NULL;
        node->cb_12c = egboot_w9_as_cb_scale(EgBoot_ScaleVec4ByConst);
        node->cb_130 = EgBoot_SubmitEntityGifTexturedConstLitSubdiv;

        flags_24 = node->skel_meta->flags_24;
        if ((flags_24 != NULL) && (flags_24->force_ot_table_a_01 != 0U)) {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[ot_bucket]);
        } else if (flags_24->fallback_ot_or_dist_03 != 0U) {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_b[EGBOOT_W9_OT_FALLBACK_IDX]);
        } else {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_b[ot_bucket]);
        }
    }
}

/* 0x001040C0 */
void EgBoot_CullAndSubmitEntityAList(void) {
    EgBootW9FrustumCone cone;
    s32 i;

    egboot_w9_init_frustum_cone(
        &cone,
        g_egboot_w9_cull_pitch_limit_b,
        g_egboot_w9_cull_fov_base_b,
        g_egboot_w9_cull_back_offset_b);

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        EgBootW9RenderEntity *node = &g_egboot_entity_a_list[i].base;
        EgBootW9EntityMeta *meta;
        s32 ot_bucket;

        node->vis_stage = 0U;
        node->needs_subdiv_144 = 0U;
        node->ot_split_mode_13e = 0U;
        if (node->culled_flag_142 != 0U) {
            continue;
        }

        meta = node->skel_meta;
        if ((meta->flags_04 & 0x4U) != 0U) {
            EgBoot_UpdateNodeTransformYReflect(node);
            EgBoot_DispatchNodeRender(node, 0, NULL);
            continue;
        }

        if (meta->flags_24->skip_frustum_cull_02 == 0U) {
            f32 y_off = (meta->cull_box != NULL) ? meta->extra_1c->y_offset_14 : 0.0f;
            if (egboot_w9_passes_frustum_cull(node, &cone, y_off) == 0) {
                continue;
            }
        }

        node->vis_stage += 1U;
        EgBoot_UpdateNodeTransformFull(node);

        meta = node->skel_meta;
        if (meta->cull_box != NULL) {
            if (EgField_IsCullBoxVisible(meta->cull_box) == 0) {
                continue;
            }
            meta = node->skel_meta;
            if ((meta->flags_24->fallback_ot_or_dist_03 == 0U) && (meta->cull_box != NULL)) {
                EgBootW9Vec4 test_pos = node->pos;
                EgBootW9Vec4 diff;
                EgBootW9Vec4 sq;

                test_pos.y += meta->extra_1c->y_offset_14;
                diff = egboot_w9_vu0_sub_xyz(test_pos, g_egfield_w8_cam_pos);
                sq = egboot_w9_vu0_mul_xyz(diff, diff);
                if ((sq.x + sq.z) < g_egboot_w9_light_dist_sq_limit) {
                    if (Gs_AreScratchpadVerticesOutOfBounds(meta->cull_box) != 0) {
                        node->needs_subdiv_144 = 1U;
                    }
                }
            }
        }

        node->vis_stage += 1U;
        EgCore_SetupEntityLights(node);

        if (node->needs_subdiv_144 != 0U) {
            node->cb_130 = (node->cb_128 != NULL) ? EgBoot_SubmitEntityGifTexturedLitSpecSubdiv : EgBoot_SubmitEntityGifTexturedLitSubdiv;
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[1]);
            continue;
        }

        ot_bucket = (s32)(node->model_view_matrix.cols[3].z / g_egboot_w9_ot_depth_scale_c) + 2;
        node->ot_bucket = ot_bucket;
        if (ot_bucket >= EGBOOT_W9_OT_MAX_BUCKET) {
            node->vis_stage = 0U;
            continue;
        }

        if ((ot_bucket < EGBOOT_W9_OT_SPLIT_BUCKET) && (node->skel_meta->flags_24->split_ot_bucket_11 != 0U)) {
            node->ot_split_mode_13e = 1U;
        }

        if (node->cb_128 != NULL) {
            node->cb_130 = EgBoot_SubmitEntityGifTexturedExtraLit;
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[1]);
        } else if (node->skel_meta->flags_10 == NULL) {
            node->cb_130 = egboot_w9_as_cb_lit(EgBoot_SubmitEntityGifTexturedLit);
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[1]);
        } else {
            if ((node->user_data != NULL) &&
                (node->user_data->shadow_active_ptr_10 != NULL) &&
                (*(node->user_data->shadow_active_ptr_10) != 0U) &&
                (EgBoot_HasActiveSiblingWithChildren(node, NULL) != 0)) {
                EgBoot_BuildNodeShadowMatrixHeightOnly(
                    node,
                    node->user_data->shadow_light_dir_18,
                    node->user_data->scale_00);
                g_egboot_vif_main_packet_cursor = EgBoot_BuildActorVifChain(
                    node,
                    &g_egboot_vif_main_tags[1],
                    g_egboot_vif_main_packet_cursor,
                    0x1A40U,
                    1);
                g_egboot_vif_main_packet_cursor = EgBoot_BuildShadowGroupVifChain(
                    node,
                    &g_egboot_vif_main_tags[1],
                    g_egboot_vif_main_packet_cursor);
            }
            g_egboot_vif_main_packet_cursor = EgBoot_BuildNodeVifChainAlt(
                node,
                &g_egboot_vif_main_tags[1],
                g_egboot_vif_main_packet_cursor);
        }
    }
}

/* 0x001045F8 */
void EgBoot_CullAndSubmitEntityBList(void) {
    EgBootW9FrustumCone cone;
    s32 i;

    egboot_w9_init_frustum_cone(
        &cone,
        g_egboot_w9_cull_pitch_limit_c,
        g_egboot_w9_cull_fov_base_c,
        g_egboot_w9_cull_back_offset_c);

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgBootW9RenderEntity *node = &g_egboot_entity_b_list[i].base;
        EgBootW9EntityMeta *meta;
        const EgBootW9EntityFlags24 *flags_24;
        s32 ot_bucket;

        node->vis_stage = 0U;
        node->needs_subdiv_144 = 0U;
        node->ot_split_mode_13e = 0U;
        if (node->culled_flag_142 != 0U) {
            continue;
        }
        if (node->inactive_flag != 0U) {
            continue;
        }

        meta = node->skel_meta;
        if (meta->flags_24->skip_cone_frustum_0c == 0U) {
            f32 y_off = (meta->cull_box != NULL) ? meta->extra_1c->y_offset_14 : 0.0f;
            if (egboot_w9_passes_frustum_cull(node, &cone, y_off) == 0) {
                continue;
            }
        }

        node->vis_stage += 1U;
        EgBoot_UpdateNodeTransformWithBob(node);

        meta = node->skel_meta;
        if (meta->cull_box != NULL) {
            if (EgField_IsCullBoxVisible(meta->cull_box) == 0) {
                continue;
            }
            meta = node->skel_meta;
            if ((meta->flags_24->skip_bob_dist_cull_09 == 0U) && (meta->cull_box != NULL)) {
                EgBootW9Vec4 test_pos = node->pos;
                EgBootW9Vec4 diff;
                EgBootW9Vec4 sq;

                test_pos.y += meta->extra_1c->y_offset_14;
                diff = egboot_w9_vu0_sub_xyz(test_pos, g_egfield_w8_cam_pos);
                sq = egboot_w9_vu0_mul_xyz(diff, diff);
                if ((sq.x + sq.y + sq.z) < meta->extra_1c->dist_sq_limit_08) {
                    if (Gs_AreScratchpadVerticesOutOfBounds(meta->cull_box) != 0) {
                        node->needs_subdiv_144 = 1U;
                    }
                }
            }
        }

        node->vis_stage += 1U;
        EgCore_SetupEntityLights(node);

        meta = node->skel_meta;
        if (node->needs_subdiv_144 != 0U) {
            node->cb_130 = (node->cb_128 != NULL) ? EgBoot_SubmitEntityGifTexturedLitSpecSubdiv : EgBoot_SubmitEntityGifTexturedLitSubdiv;
        } else {
            ot_bucket = (s32)(node->model_view_matrix.cols[3].z / g_egboot_w9_ot_depth_scale_d) + 2;
            node->ot_bucket = ot_bucket;
            if (ot_bucket >= EGBOOT_W9_OT_MAX_BUCKET) {
                node->vis_stage = 0U;
                continue;
            }
            if ((ot_bucket < EGBOOT_W9_OT_SPLIT_BUCKET) && (meta->flags_24->split_ot_alt_2a != 0U)) {
                node->ot_split_mode_13e = 1U;
            }
            node->cb_130 = (node->cb_128 != NULL)
                ? EgBoot_SubmitEntityGifTexturedExtraLit
                : egboot_w9_as_cb_lit(EgBoot_SubmitEntityGifTexturedLit);
        }

        flags_24 = meta->flags_24;
        if ((flags_24->force_ot_table_b_0e != 0U) || (node->gif_render_mode_13f != 0U)) {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_b[node->ot_bucket]);
        } else if ((node->needs_subdiv_144 == 0U) && (meta->flags_10 != NULL)) {
            if (node->ot_bucket < EGBOOT_W9_OT_MAX_BUCKET) {
                g_egboot_vif_main_packet_cursor = EgBoot_BuildNodeVifChainAlt(
                    node,
                    &g_egboot_vif_main_tags[node->ot_bucket],
                    g_egboot_vif_main_packet_cursor);
            }
        } else {
            egboot_w9_link_ot_head(node, &g_egboot_slot_id_table_a[node->ot_bucket]);
        }
    }
}

/* 0x00109620 */
void EgBoot_UpdateNodeTransformWithBob(EgBootW9RenderEntity *node) {
    const EgBootW9EntityMeta *meta = node->skel_meta;
    const EgBootW9EntityFlags24 *flags_24 = meta->flags_24;
    EgBootW9Mat44 scaled_mat;
    EgBootW9Vec4 rel_pos;
    f32 angle;

    if (flags_24->alt_rot_wrap_07 == 0U) {
        angle = EgUtil_WrapAngle(node->rot.y);
    } else {
        angle = EgUtil_WrapAngle(g_egfield_env_matrices.yaw + g_egboot_w9_rot_yaw_offset);
    }
    sceVu0RotMatrixY(&node->local_matrix, &g_egfield_identity_matrix, angle);

    rel_pos = egboot_w9_vu0_sub_xyz(node->pos, g_egfield_w8_cam_pos);
    node->local_matrix.cols[3] = rel_pos;

    meta = node->skel_meta;
    if (meta->flags_24->apply_bob_offset_0f != 0U) {
        s32 bob_slot = (s32)(s16)(node->bob_index_13c % 4);
        f32 bob_val = g_egscript_combat_effect_slots[bob_slot].val_10;
        f32 bob_y;
        f32 bob_xz;

        if (0.0f < bob_val) {
            bob_y = g_egboot_w9_bob_scale_a * bob_val;
        } else {
            bob_y = (-bob_val) * g_egboot_w9_bob_scale_b;
        }
        node->local_matrix.cols[1].y -= bob_y;

        bob_slot = (s32)(s16)(((s32)(u16)node->bob_index_13c) % 4);
        bob_xz = g_egscript_combat_effect_slots[bob_slot].val_10;
        node->local_matrix.cols[1].x += bob_xz;
        node->local_matrix.cols[1].z += bob_xz;
    }

    scaled_mat.cols[0] = egboot_w9_vu0_mul_xyz(node->local_matrix.cols[0], node->scale);
    scaled_mat.cols[1] = egboot_w9_vu0_mul_xyz(node->local_matrix.cols[1], node->scale);
    scaled_mat.cols[2] = egboot_w9_vu0_mul_xyz(node->local_matrix.cols[2], node->scale);
    scaled_mat.cols[3] = node->local_matrix.cols[3];

    node->model_view_matrix = egboot_w9_vu0_mul_mat44(&g_egfield_env_matrices.mat_40, &scaled_mat);
    node->world_view_matrix = egboot_w9_vu0_mul_mat44(&g_egfield_env_matrices.mat_80, &scaled_mat);

    if ((meta->has_skeleton_01 & 0x1U) != 0U) {
        EgBoot_UpdateNodeSkeleton(node);
    }
}

/* 0x0010C170 */
void EgBoot_SubmitEntityGifTexturedLitAlt(
    const EgBootW9RenderEntity *entity,
    EgBootW9Qword *gif_tag_buf,
    const EgBootW9Qword *prim_gif_tag,
    const EgBootW9MeshDesc *mesh_desc,
    const EgBootW9Qword *vtx_positions,
    const EgBootW9Vec4 *vtx_colors,
    const EgBootW9Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | 0x68ULL;
    s32 frame_idx = (s32)(s16)(entity->bob_index_13c % 4);
    const EgBootW9TexFrameEntry *frame = &entity->tex_table_160->frames[frame_idx];
    const EgBootW9TexHeader *tex_hdr = frame->tex_hdr;
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW9StripHeader *strip = mesh_desc->strips_34;
    EgBootW9Qword *pkt = egboot_w9_gif_buf(g_egcore_gif_buffer_index);

    while (remaining_strips > 0) {
        const EgBootW9StripVertex *vtx = egboot_w9_strip_vertices(strip);
        const EgBootW9StripVertex *vtx_end = vtx + strip->vtx_count_02;
        s32 tri_vtx_idx = 0;
        u32 adc_history = 0U;
        const EgBootW9StripHeader *next_strip;
        EgBootW9Qword *base_ptr;
        s32 needed_qwc;

        remaining_strips -= 1;
        egboot_w9_write_strip_header(
            &pkt,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            tex_hdr->dwords[5],
            tex_hdr->dwords[3],
            0x10U,
            0x50U);

        do {
            const EgBootW9Vec4 *uv = frame->uv_ptrs[tri_vtx_idx];
            EgBootW9Vec4 proj = vtx_proj[vtx->pos_idx_0c];
            u32 xyzf2_w;

            pkt[0] = egboot_w9_vu0_pack_stq(uv->x, uv->y, proj.z);
            pkt[1] = egboot_w9_vu0_pack_lit_rgbaq(vtx_colors[vtx->color_idx_0e], vtx->color_10);
            pkt[2] = vtx_positions[vtx->pos_idx_0c];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & 0x8000U) >> 15));
            if (adc_history != 0U) {
                pkt[2].words[3] = xyzf2_w | 0x8000U;
            }

            tri_vtx_idx = (tri_vtx_idx + 1) % 3;
            pkt += 3;
            vtx += 1;
        } while (vtx != vtx_end);

        next_strip = egboot_w9_next_strip(vtx_end);
        strip = next_strip;

        base_ptr = egboot_w9_gif_buf(g_egcore_gif_buffer_index);
        needed_qwc = ((s32)next_strip->vtx_count_02 * 3) + 6;
        if (needed_qwc >= egboot_w9_remaining_qwc(base_ptr, pkt)) {
            pkt = egboot_w9_flush_gif_buffer(pkt);
        }
    }

    egboot_w9_flush_gif_if_nonempty(pkt);
}

/* 0x0010CA80 */
void EgBoot_SubmitEntityGifTexturedLit(
    const EgBootW9RenderEntity *entity,
    EgBootW9Qword *gif_tag_buf,
    const EgBootW9Qword *prim_gif_tag,
    const EgBootW9MeshDesc *mesh_desc,
    const EgBootW9Qword *vtx_positions,
    const EgBootW9Vec4 *vtx_colors,
    const EgBootW9Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | 0x68ULL;
    u32 cull_enabled = g_egboot_w9_cull_mode_table[entity->cull_render_mode_141];
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW9StripHeader *strip = mesh_desc->strips_34;
    EgBootW9Qword *pkt = egboot_w9_gif_buf(g_egcore_gif_buffer_index);

    while (remaining_strips > 0) {
        const EgBootW9StripVertex *vtx = egboot_w9_strip_vertices(strip);
        u32 vtx_count = strip->vtx_count_02;
        const EgBootW9StripVertex *vtx_end = vtx + vtx_count;
        u32 adc_history = 0U;
        const EgBootW9StripHeader *next_strip;

        remaining_strips -= 1;

        if (cull_enabled != 0U) {
            const EgBootW9StripVertex *scan = vtx;
            u32 culled_count = 0U;

            do {
                if ((vtx_positions[scan->pos_idx_0c].words[3] & 0x8000U) != 0U) {
                    culled_count += 1U;
                }
                scan += 1;
            } while (scan != vtx_end);

            if (culled_count == vtx_count) {
                strip = egboot_w9_next_strip(vtx_end);
                continue;
            }
        }

        egboot_w9_write_strip_header(
            &pkt,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            strip->dword_28,
            strip->dword_18,
            0x0U,
            0x40U);

        do {
            EgBootW9Vec4 proj = vtx_proj[vtx->pos_idx_0c];
            u32 xyzf2_w;

            pkt[0] = egboot_w9_vu0_pack_stq(vtx->u_00, vtx->v_04, proj.z);
            pkt[1] = egboot_w9_vu0_pack_lit_rgbaq(vtx_colors[vtx->color_idx_0e], vtx->color_10);
            pkt[2] = vtx_positions[vtx->pos_idx_0c];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & 0x8000U) >> 15));
            if (adc_history != 0U) {
                pkt[2].words[3] = xyzf2_w | 0x8000U;
            }

            pkt += 3;
            vtx += 1;
        } while (vtx != vtx_end);

        next_strip = egboot_w9_next_strip(vtx_end);
        strip = next_strip;

        if (cull_enabled != 0U) {
            pkt = egboot_w9_flush_gif_buffer(pkt);
        } else {
            EgBootW9Qword *base_ptr = egboot_w9_gif_buf(g_egcore_gif_buffer_index);
            s32 needed_qwc = ((s32)next_strip->vtx_count_02 * 3) + 6;
            if (needed_qwc >= egboot_w9_remaining_qwc(base_ptr, pkt)) {
                pkt = egboot_w9_flush_gif_buffer(pkt);
            }
        }
    }

    egboot_w9_flush_gif_if_nonempty(pkt);
}
