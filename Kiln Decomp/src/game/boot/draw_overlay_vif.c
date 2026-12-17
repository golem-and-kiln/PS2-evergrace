#include "boot/draw_overlay_vif.h"

/* 0x001019D0 */
void EgBoot_DrawFullscreenTextureQuad(s32 tbp_offset, void *tex_data, u32 alpha) {
    EgBootSpriteQword rgba_qword;
    EgBootSpriteQword uv_pair[2];
    EgBootW7Qword *base_ptr;
    EgBootW7Qword *pkt;
    EgBootW7Qword *end_ptr;
    EgBootSpriteQword *end_sprite;
    u64 tex0_val;
    u32 buf_idx;

    rgba_qword.words[0] = 0x80U;
    rgba_qword.words[1] = 0x80U;
    rgba_qword.words[2] = 0x80U;
    rgba_qword.words[3] = alpha;
    uv_pair[0] = g_egboot_w7_fullscreen_uv_pair[0];
    uv_pair[1] = g_egboot_w7_fullscreen_uv_pair[1];

    EgField_UploadTexAndClut(tex_data);

    buf_idx = g_egcore_gif_buffer_index;
    pkt = egboot_w7_gif_buf(buf_idx);

    pkt[0].words[0] = 5U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0xEU;
    pkt[0].words[3] = 0U;

    pkt[1].dwords[0] = 0x00000000FFFFFFFFULL;
    pkt[1].dwords[1] = 0x3FULL;

    pkt[2].dwords[0] = 0x0000000000033001ULL;
    pkt[2].dwords[1] = 0x47ULL;

    pkt[3].dwords[0] = 0x44ULL;
    pkt[3].dwords[1] = 0x42ULL;

    pkt[4].dwords[0] = 0x60ULL;
    pkt[4].dwords[1] = 0x14ULL;

    tex0_val = ((u64)(u32)(((u32)tbp_offset << 2) + 0x3B80U) << 37) | 0x8000000665322340ULL;
    pkt[5].dwords[0] = tex0_val;
    pkt[5].dwords[1] = 0x6ULL;

    pkt[6].words[0] = 0x8002U;
    pkt[6].words[1] = 0x30AB4000U;
    pkt[6].words[2] = 0x513U;
    pkt[6].words[3] = 0U;

    end_sprite = EgBoot_AppendSpriteGifQuad(
        egboot_w7_qword_to_sprite(&pkt[7]),
        uv_pair,
        &rgba_qword,
        0,
        0,
        640,
        224);
    end_ptr = egboot_w7_sprite_to_qword(end_sprite);

    buf_idx = g_egcore_gif_buffer_index;
    base_ptr = egboot_w7_gif_buf(buf_idx);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w7_qwc_diff(end_ptr, base_ptr));

    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

/* 0x00103368 */
void EgBoot_DrawCenterFadeOverlay(u32 r, u32 g, u32 b) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW7Qword *pkt = egboot_w7_gif_buf(buf_idx);
    EgBootW7Qword *base_ptr;
    u64 frame_val;

    pkt[0].words[0] = 2U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0xEU;
    pkt[0].words[3] = 0U;

    frame_val = (g_egcore_display_env.dispfb2 & 0x1FFULL) | 0x0000000131000000ULL;
    pkt[1].dwords[0] = frame_val;
    pkt[1].dwords[1] = 0x4EULL;

    pkt[2].dwords[0] = 0x00033001ULL;
    pkt[2].dwords[1] = 0x47ULL;

    pkt[3].words[0] = 0x8002U;
    pkt[3].words[1] = 0x20034000U;
    pkt[3].words[2] = 0x51U;
    pkt[3].words[3] = 0U;

    pkt[4].words[0] = r;
    pkt[4].words[1] = g;
    pkt[4].words[2] = b;
    pkt[4].words[3] = 0x80U;

    pkt[5].words[0] = 0x6C00U;
    pkt[5].words[1] = 0x7900U;
    pkt[5].words[2] = 0U;
    pkt[5].words[3] = 0U;

    pkt[6].words[0] = r;
    pkt[6].words[1] = g;
    pkt[6].words[2] = b;
    pkt[6].words[3] = 0x80U;

    pkt[7].words[0] = 0x9400U;
    pkt[7].words[1] = 0x8700U;
    pkt[7].words[2] = 0U;
    pkt[7].words[3] = 0U;

    base_ptr = egboot_w7_gif_buf(g_egcore_gif_buffer_index);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w7_qwc_diff(&pkt[8], base_ptr));

    buf_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    g_egcore_gif_buffer_index = buf_idx;
    pkt = egboot_w7_gif_buf(buf_idx);

    pkt[0].words[0] = 0x8001U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0xEU;
    pkt[0].words[3] = 0U;

    if (g_egcore_display_env_flag != 0) {
        pkt[1].dwords[0] = g_egcore_display_env.dispfb_alt;
        pkt[1].dwords[1] = g_egcore_display_env.display_alt;
    } else {
        pkt[1].dwords[0] = g_egcore_display_env.dispfb2;
        pkt[1].dwords[1] = g_egcore_display_env.display2;
    }

    base_ptr = egboot_w7_gif_buf(g_egcore_gif_buffer_index);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w7_qwc_diff(&pkt[2], base_ptr));

    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

/* 0x00103C90 */
void EgBoot_UpdatePlayerOverlayNodes(void) {
    s32 slot_order[4];
    s32 flag_bits[4];
    u8 render_flags;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot_order[i] = g_egboot_w7_overlay_slot_order[i];
        flag_bits[i] = g_egboot_w7_overlay_flag_bits[i];
    }

    EgBoot_UpdateNodeTransformPiZXY(&g_egfield_spawn_pos);

    g_egfield_spawn_pos.ot_index = (s32)(g_egfield_spawn_pos.matrix_40[3].floats[2] / g_egboot_w7_spawn_depth_step) + 2;
    EgCore_CollectTaskSlotContacts(&g_egfield_spawn_pos, g_egfield_spawn_pos.probe_volume);

    render_flags = g_egfield_spawn_pos.render_flags;
    for (i = 0; i < 4; i++) {
        s32 slot_idx = slot_order[i];
        EgBootW7SceneNode *node = &g_egboot_w7_overlay_nodes[slot_idx];
        s32 bit_idx = flag_bits[slot_idx];

        if (((g_egscript_overlay_config.active_mask >> (u32)bit_idx) & 1U) != 0U) {
            u32 party_parity;
            u8 bank_slot;
            s32 ot_idx;

            node->render_flags = render_flags;
            node->tex_override_qword_100 = g_egfield_spawn_pos.tex_override_qword_100;
            node->pos_block[0] = g_egfield_spawn_pos.pos_block[0];
            egboot_w7_copy_qwords(node->matrix_40, g_egfield_spawn_pos.matrix_40, 4U);
            egboot_w7_copy_qwords(node->rot_matrix, g_egfield_spawn_pos.rot_matrix, 4U);

            party_parity = g_egcore_party_status.flags & 1U;
            bank_slot = g_eganim_overlay_bank_slots[party_parity][slot_idx];
            if (EgScript_GetOrSetSlotBrokenFlag(slot_idx, bank_slot, 2) != 0) {
                node->render_fn = EgBoot_SubmitMeshGifAlpha;
            } else {
                node->render_fn = EgBoot_SubmitMeshGifTextured;
            }

            ot_idx = g_egfield_spawn_pos.ot_index;
            render_flags = g_egfield_spawn_pos.render_flags;
            node->next_node = g_egboot_w7_ot_heads[ot_idx];
            g_egboot_w7_ot_heads[ot_idx] = node;
        }
    }
}

static EgBootW7Qword *egboot_w7_append_mesh_vif_packets(
    EgBootW7SceneNode *node,
    EgBootW7Qword *out_pkt) {
    EgBootW7ModelHeader *model = node->model;

    if ((model->flags_01 & 1U) == 0U) {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_fallback, 3U);
        out_pkt += 3;
    } else {
        u32 mesh_slot = 0U;
        for (s32 group_idx = 0; group_idx < (s32)model->group_count; group_idx++) {
            s32 part_count = (s32)model->sub_group->part_count;
            if (part_count > 0) {
                EgBootW7MeshPart *parts_base = *node->mesh_parts;
                for (s32 part_idx = 0; part_idx < (s32)model->sub_group->part_count; part_idx++) {
                    EgBootW7MeshPart *part = &parts_base[part_idx];
                    if ((s32)part->group_id == group_idx && (group_idx & 0xFF) != 0xFF) {
                        EgBootW7MaterialEntry *mats_base = *model->materials;
                        if (mats_base[group_idx].active_flag != 0U) {
                            g_egboot_w7_vif_tmpl_mesh[1].words[3] = 0x6C040000U | ((mesh_slot << 2) + 0x44U);
                            g_egboot_w7_vif_tmpl_mesh[2].words[1] = (u32)(uintptr_t)part;
                            egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_mesh, 3U);
                            out_pkt += 3;
                            mesh_slot++;
                        }
                    }
                }
            }
        }
    }

    g_egboot_w7_vif_tmpl_node_tail[2].words[1] = (u32)(uintptr_t)(&node->pos_block[0]);
    egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_node_tail, 3U);
    return out_pkt + 3;
}

/* 0x001079D0 */
EgBootW7Qword *EgBoot_BuildActorVifChain(
    EgBootW7SceneNode *node,
    EgBootW7OtBucket *ot_bucket,
    EgBootW7Qword *out_pkt,
    u32 tag_flags,
    s32 mode) {
    EgBootW7TransformHolder *holder;
    u32 prev_head;

    prev_head = ot_bucket->head;
    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = g_egcore_w7_tex_env_targets_b[g_egcore_display_env_flag];
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;
    out_pkt += 2;

    prev_head = ot_bucket->head;
    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    if (mode == 1) {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_mode1, 3U);
    } else if (mode == 5) {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_mode5, 3U);
    }
    out_pkt += 3;

    egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_common, 3U);
    out_pkt += 3;

    holder = node->transform_holder;
    out_pkt[0].words[0] = 0x10000005U;
    out_pkt[0].words[1] = 0U;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;
    out_pkt[1].words[0] = 0U;
    out_pkt[1].words[1] = 0U;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0x6C040011U;
    out_pkt += 2;

    egboot_w7_copy_qwords(out_pkt, holder->matrix, 4U);
    out_pkt += 4;

    out_pkt[0].words[0] = 0x10000002U;
    out_pkt[0].words[1] = 0U;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0U;
    out_pkt[1].words[1] = 0U;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0x6C010018U;

    out_pkt[2].words[0] = 0U;
    out_pkt[2].words[1] = 0x313A4000U;
    out_pkt[2].words[2] = 0x00000412U;
    out_pkt[2].words[3] = 0U;

    out_pkt[3].words[0] = 0x10000004U;
    out_pkt[3].words[1] = 0U;
    out_pkt[3].words[2] = 0U;
    out_pkt[3].words[3] = 0U;

    out_pkt[4].words[0] = 0U;
    out_pkt[4].words[1] = 0U;
    out_pkt[4].words[2] = 0U;
    out_pkt[4].words[3] = 0x6C030019U;

    out_pkt[5].words[0] = 0x00008002U;
    out_pkt[5].words[1] = 0x10000000U;
    out_pkt[5].words[2] = 0x0000000EU;
    out_pkt[5].words[3] = 0U;

    out_pkt[6].dwords[0] = 0x60ULL;
    out_pkt[6].dwords[1] = 0x15ULL;
    out_pkt[7].dwords[0] = 0x0000000600000000ULL | (u64)(0x20010000U | tag_flags);
    out_pkt[7].dwords[1] = 0x7ULL;
    out_pkt += 8;

    g_egboot_w7_vif_tmpl_node_head[2].words[1] = (u32)(uintptr_t)(&node->rot_matrix[0]);
    egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_node_head, 3U);
    out_pkt += 3;

    out_pkt = egboot_w7_append_mesh_vif_packets(node, out_pkt);

    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = node->model->ref_10->vif_addr;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;
    out_pkt += 2;

    prev_head = ot_bucket->head;
    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = g_egcore_w7_tex_env_targets_a[g_egcore_display_env_flag];
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;

    return out_pkt + 2;
}

/* 0x00108168 */
EgBootW7Qword *EgBoot_BuildActorVifChainAlt(
    EgBootW7SceneNode *node,
    EgBootW7OtBucket *ot_bucket,
    EgBootW7Qword *out_pkt,
    s32 alt_mode) {
    EgBootW7TransformHolder *holder;
    EgBootW7ModelRef *ref;
    u32 prev_head;

    prev_head = ot_bucket->head;
    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    if (alt_mode == 0) {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_alt_a, 3U);
    } else {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_alt_b, 3U);
    }
    out_pkt += 3;

    if (alt_mode == 0) {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_setup_a, 4U);
    } else {
        egboot_w7_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_setup_b, 4U);
    }
    out_pkt += 4;

    holder = node->transform_holder;
    out_pkt[0].words[0] = 0x10000005U;
    out_pkt[0].words[1] = 0U;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;
    out_pkt[1].words[0] = 0U;
    out_pkt[1].words[1] = 0U;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0x6C04001CU;
    out_pkt += 2;

    egboot_w7_copy_qwords(out_pkt, holder->matrix, 4U);
    out_pkt += 4;

    out_pkt = egboot_w7_append_mesh_vif_packets(node, out_pkt);

    ref = (node->model->ref_14 != NULL) ? node->model->ref_14 : node->model->ref_10;
    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = ref->vif_addr;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;

    return out_pkt + 2;
}

static void egboot_w7_submit_mesh_gif_common(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array,
    s32 use_alpha_override) {
    u8 render_flags = entity->render_flags;
    f32 tex_id_f = entity->tex_override_qword_100.floats[3];
    u64 tex_id_u64 = (tex_id_f >= 0.0f) ? (u64)tex_id_f : 0ULL;
    u64 tex0_override = ((tex_id_u64 & 0xFFFFFFFFULL) << 32) | 0x68ULL;
    u32 buf_idx = g_egcore_gif_buffer_index;
    s32 strips_left = (s32)mesh->strip_count;
    EgBootW7Qword *pkt = egboot_w7_gif_buf(buf_idx);
    const EgBootW7StripHeader *strip = mesh->first_strip;
    EgBootW7Qword *base_ptr;

    while (strips_left > 0) {
        u16 vert_count = strip->vertex_count;
        const EgBootW7StripVertex *vtx = strip->vertices;
        const EgBootW7StripVertex *vtx_end = vtx + vert_count;
        u32 adc_history = 0U;
        u16 next_count;
        s32 needed_qwc;
        s32 remain_qwc;

        strips_left--;
        gif_tag_buf->words[0] = (u32)vert_count | 0x8000U;
        pkt[0] = *header_qword;
        pkt++;

        if (render_flags == 0U) {
            pkt[0].dwords[0] = strip->tex1_val;
            pkt[0].dwords[1] = 0x47ULL;
            gif_tag_buf->words[1] = ((u32)strip->prim_flags << 15) | 0x30004000U;
            pkt[1].dwords[0] = use_alpha_override ? strip->tex0_alpha_val : strip->tex0_tex_val;
            pkt[1].dwords[1] = 0x42ULL;
        } else {
            pkt[0].dwords[0] = 0x00073001ULL;
            pkt[0].dwords[1] = 0x47ULL;
            gif_tag_buf->words[1] = (((u32)strip->prim_flags | 0x40U) << 15) | 0x30004000U;
            pkt[1].dwords[0] = tex0_override;
            pkt[1].dwords[1] = 0x42ULL;
        }

        pkt[2].dwords[0] = strip->clamp_val;
        pkt[2].dwords[1] = 0x14ULL;
        if (use_alpha_override) {
            pkt[3].dwords[0] = 0x80076F859D30BEC0ULL;
        } else {
            pkt[3].dwords[0] = strip->tex0_tex_val;
        }
        pkt[3].dwords[1] = 0x6ULL;
        pkt += 4;

        pkt[0] = *gif_tag_buf;
        pkt++;

        do {
            u32 z_word;
            u32 hist_bit;

            pkt[2] = pos_array[vtx->pos_idx];
            pkt[1] = nrm_array[vtx->nrm_idx];
            egboot_w7_copy_vertex_stq(&pkt[0], vtx);

            z_word = pkt[2].words[3];
            hist_bit = (z_word & 0x8000U) >> 15;
            adc_history = ((adc_history << 1) & 7U) | hist_bit;
            if (adc_history != 0U) {
                pkt[2].words[3] = z_word | 0x8000U;
            }

            vtx++;
            pkt += 3;
        } while (vtx != vtx_end);

        strip = egboot_w7_next_strip(vtx);
        buf_idx = g_egcore_gif_buffer_index;
        base_ptr = egboot_w7_gif_buf(buf_idx);
        next_count = strip->vertex_count;
        needed_qwc = (s32)next_count * 3 + 6;
        remain_qwc = egboot_w7_remaining_qwc(pkt, base_ptr);

        if (needed_qwc >= remain_qwc) {
            GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w7_qwc_diff(pkt, base_ptr));
            buf_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
            g_egcore_gif_buffer_index = buf_idx;
            pkt = egboot_w7_gif_buf(buf_idx);
        }
    }

    base_ptr = egboot_w7_gif_buf(buf_idx);
    if (pkt != base_ptr) {
        GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w7_qwc_diff(pkt, base_ptr));
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

/* 0x0010BC38 */
void EgBoot_SubmitMeshGifTextured(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array) {
    egboot_w7_submit_mesh_gif_common(entity, gif_tag_buf, header_qword, mesh, pos_array, nrm_array, 0);
}

/* 0x0010BEC8 */
void EgBoot_SubmitMeshGifAlpha(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array) {
    egboot_w7_submit_mesh_gif_common(entity, gif_tag_buf, header_qword, mesh, pos_array, nrm_array, 1);
}
