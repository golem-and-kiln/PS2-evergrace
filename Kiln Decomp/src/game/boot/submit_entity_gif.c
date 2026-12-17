#include "boot/submit_entity_gif.h"

static EgBootW15Qword *egboot_w15_begin_strip(
    EgBootW15Qword *pkt_base,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15StripHeader *strip,
    u8 flag_13f,
    u64 tex0_override,
    EgBootW15Qword **out_pkt_end) {
    u32 vtx_count = (u32)strip->vtx_count_02;
    EgBootW15Qword *pkt = pkt_base;

    gif_tag_buf->words[0] = vtx_count | EGBOOT_W15_ADC_BIT;
    *out_pkt_end = pkt_base + 6 + (vtx_count * 3U);
    pkt[0] = *prim_gif_tag;
    pkt += 1;

    if (flag_13f == 0U) {
        pkt[0].dwords[0] = strip->dword_08;
        pkt[0].dwords[1] = EGBOOT_W15_GS_REG_TEST_1;
        pkt[1].dwords[0] = strip->dword_10;
        pkt[1].dwords[1] = EGBOOT_W15_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = ((u32)strip->prim_00 << 15) | EGBOOT_W15_GIF_PRIM_BASE;
    } else {
        pkt[0].dwords[0] = EGBOOT_W15_TEST_OVERRIDE_VAL;
        pkt[0].dwords[1] = EGBOOT_W15_GS_REG_TEST_1;
        pkt[1].dwords[0] = tex0_override;
        pkt[1].dwords[1] = EGBOOT_W15_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = (((u32)strip->prim_00 | 0x40U) << 15) | EGBOOT_W15_GIF_PRIM_BASE;
    }

    pkt[2].dwords[0] = strip->dword_28;
    pkt[2].dwords[1] = EGBOOT_W15_GS_REG_TEX1_1;
    pkt[3].dwords[0] = strip->dword_18;
    pkt[3].dwords[1] = EGBOOT_W15_GS_REG_TEX0_1;
    pkt += 4;

    pkt[0] = *gif_tag_buf;
    return pkt + 1;
}

static EgBootW15Qword *egboot_w15_subdiv_step(
    EgBootW15Qword *pkt_end,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15StripVertex *vtx,
    EgBootW15Qword *pkt,
    u32 prim_flags,
    s32 tri_idx,
    u32 *adc_history_io) {
    u32 xyzf2_w = pkt[2].words[3];
    u32 adc_history = ((*adc_history_io << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGBOOT_W15_ADC_BIT) >> 15));

    *adc_history_io = adc_history;
    if (adc_history == 0U) {
        return pkt_end;
    }

    if ((adc_history != 7U)
        && (tri_idx >= 2)
        && (egboot_w15_has_subdiv_space(g_egcore_gif_buffer_index, pkt_end) != 0)) {
        const EgBootW15Vec4 *obj_verts = mesh_desc->vtx_positions_3c;
        const EgBootW15StripVertex *s0;
        const EgBootW15StripVertex *s1;
        const EgBootW15StripVertex *s2;
        const EgBootW15Qword *p0;
        const EgBootW15Qword *p1;
        const EgBootW15Qword *p2;

        if ((adc_history & 1U) != 0U) {
            s0 = vtx - 2;
            s1 = vtx - 1;
            s2 = vtx;
            p0 = pkt - 6;
            p1 = pkt - 3;
            p2 = pkt;
        } else if ((adc_history & 2U) != 0U) {
            s0 = vtx;
            s1 = vtx - 2;
            s2 = vtx - 1;
            p0 = pkt;
            p1 = pkt - 6;
            p2 = pkt - 3;
        } else {
            s0 = vtx - 1;
            s1 = vtx;
            s2 = vtx - 2;
            p0 = pkt - 3;
            p1 = pkt;
            p2 = pkt - 6;
        }

        pkt_end = EgBoot_SubdivideTexturedTri(
            pkt_end,
            &obj_verts[s0->pos_idx_0c],
            &obj_verts[s1->pos_idx_0c],
            &obj_verts[s2->pos_idx_0c],
            &vtx_positions[s0->pos_idx_0c],
            &vtx_positions[s1->pos_idx_0c],
            &vtx_positions[s2->pos_idx_0c],
            s0,
            s1,
            s2,
            p0,
            p1,
            p2,
            prim_flags,
            EGBOOT_W15_SUBDIV_DEPTH);
    }

    pkt[2].words[3] |= EGBOOT_W15_ADC_BIT;
    return pkt_end;
}

static void egboot_w15_flush_strip(
    EgBootW15Qword *pkt_base,
    const EgBootW15Qword *pkt,
    const EgBootW15Qword *pkt_end,
    u32 vtx_count) {
    if (pkt != pkt_end) {
        s32 extra_verts = egboot_w15_added_verts(pkt_end, pkt);
        EgBootW15Qword *cur_base = egboot_w15_gif_buf(g_egcore_gif_buffer_index);
        cur_base[5].words[0] = (u32)((s32)vtx_count + extra_verts) | EGBOOT_W15_ADC_BIT;
    }

    GifDma_SendScratchpadChain(
        (u32)(uintptr_t)pkt_base,
        egboot_w15_qwc_diff(pkt_end, pkt_base));
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

/* 0x00109210 */
void EgBoot_UpdateNodeTransformPiZXY(EgBootW15SceneNode *node) {
    sceVu0RotMatrixY(&node->local_matrix, &g_egfield_identity_matrix, g_egboot_w15_pi);
    sceVu0RotMatrixZ(&node->local_matrix, &node->local_matrix, EgUtil_WrapAngle(node->rot.z));
    sceVu0RotMatrixX(&node->local_matrix, &node->local_matrix, EgUtil_WrapAngle(node->rot.x));
    sceVu0RotMatrixY(&node->local_matrix, &node->local_matrix, EgUtil_WrapAngle(node->rot.y));

    node->local_matrix.cols[3] = egboot_w15_vu0_sub_xyz(node->pos, g_egfield_w8_cam_pos);
    node->model_view_matrix = egboot_w15_vu0_mul_mat44(&g_egfield_env_matrices.mat_40, &node->local_matrix);

    if ((node->skel_meta->flags_01 & EGBOOT_W15_MODEL_FLAG_SKINNED) != 0U) {
        EgBoot_UpdateNodeSkeleton(node);
    }
}

/* 0x00109E90 */
void EgBoot_UpdateParticleTransformScaled(EgBootW15ParticleSlot *slot) {
    EgBootW15Mat44 scaled_mat;

    sceVu0RotMatrixX(&slot->local_matrix, &g_egfield_identity_matrix, slot->rot.x);
    sceVu0RotMatrixY(&slot->local_matrix, &slot->local_matrix, slot->rot.y);

    slot->local_matrix.cols[3] = egboot_w15_vu0_sub_xyz(slot->pos, g_egfield_w8_cam_pos);

    scaled_mat.cols[0] = egboot_w15_vu0_mul_xyz(slot->local_matrix.cols[0], slot->scale);
    scaled_mat.cols[1] = egboot_w15_vu0_mul_xyz(slot->local_matrix.cols[1], slot->scale);
    scaled_mat.cols[2] = egboot_w15_vu0_mul_xyz(slot->local_matrix.cols[2], slot->scale);
    scaled_mat.cols[3] = slot->local_matrix.cols[3];

    slot->model_view_matrix = egboot_w15_vu0_mul_mat44(&g_egfield_env_matrices.mat_40, &scaled_mat);
}

/* 0x0010D138 */
void EgBoot_SubmitEntityGifTexturedPreLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Qword *vtx_colors,
    const EgBootW15Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | EGBOOT_W15_TEX0_OVERRIDE_LO;
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW15StripHeader *strip = mesh_desc->strips_34;

    while (remaining_strips > 0) {
        EgBootW15Qword *pkt_base = egboot_w15_gif_buf(g_egcore_gif_buffer_index);
        u32 vtx_count = (u32)strip->vtx_count_02;
        const EgBootW15StripVertex *vtx = egboot_w15_strip_vertices(strip);
        const EgBootW15StripVertex *vtx_end = vtx + vtx_count;
        EgBootW15Qword *pkt_end;
        EgBootW15Qword *pkt;
        u32 adc_history = 0U;
        s32 tri_idx = 0;

        remaining_strips -= 1;
        pkt = egboot_w15_begin_strip(
            pkt_base,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            &pkt_end);

        do {
            s16 pos_idx = vtx->pos_idx_0c;
            s16 color_idx = vtx->color_idx_0e;

            pkt[0] = egboot_w15_vu0_pack_stq(vtx->u_00, vtx->v_04, vtx_proj[pos_idx].z);
            pkt[1] = vtx_colors[color_idx];
            pkt[2] = vtx_positions[pos_idx];

            pkt_end = egboot_w15_subdiv_step(
                pkt_end,
                mesh_desc,
                vtx_positions,
                vtx,
                pkt,
                (u32)strip->prim_00,
                tri_idx,
                &adc_history);

            pkt += 3;
            vtx += 1;
            tri_idx += 1;
        } while (vtx != vtx_end);

        egboot_w15_flush_strip(pkt_base, pkt, pkt_end, vtx_count);
        strip = egboot_w15_next_strip(vtx_end);
    }
}

/* 0x0010D570 */
void EgBoot_SubmitEntityGifTexturedLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Vec4 *vtx_colors,
    const EgBootW15Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | EGBOOT_W15_TEX0_OVERRIDE_LO;
    u32 cull_enabled = g_egboot_w9_cull_mode_table[entity->cull_render_mode_141];
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW15StripHeader *strip = mesh_desc->strips_34;

    while (remaining_strips > 0) {
        EgBootW15Qword *pkt_base = egboot_w15_gif_buf(g_egcore_gif_buffer_index);
        u32 vtx_count = (u32)strip->vtx_count_02;
        const EgBootW15StripVertex *vtx = egboot_w15_strip_vertices(strip);
        const EgBootW15StripVertex *vtx_end = vtx + vtx_count;
        EgBootW15Qword *pkt_end;
        EgBootW15Qword *pkt;
        u32 adc_history = 0U;
        s32 tri_idx = 0;

        remaining_strips -= 1;

        if (cull_enabled != 0U) {
            const EgBootW15StripVertex *scan = vtx;
            u32 culled_count = 0U;

            do {
                if ((vtx_positions[scan->pos_idx_0c].words[3] & EGBOOT_W15_ADC_BIT) != 0U) {
                    culled_count += 1U;
                }
                scan += 1;
            } while (scan != vtx_end);

            if (culled_count == vtx_count) {
                strip = egboot_w15_next_strip(vtx_end);
                continue;
            }
        }

        pkt = egboot_w15_begin_strip(
            pkt_base,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            &pkt_end);

        do {
            s16 pos_idx = vtx->pos_idx_0c;
            s16 color_idx = vtx->color_idx_0e;

            pkt[0] = egboot_w15_vu0_pack_stq(vtx->u_00, vtx->v_04, vtx_proj[pos_idx].z);
            pkt[1] = egboot_w15_vu0_pack_lit_rgbaq(vtx_colors[color_idx], vtx->color_10);
            pkt[2] = vtx_positions[pos_idx];

            pkt_end = egboot_w15_subdiv_step(
                pkt_end,
                mesh_desc,
                vtx_positions,
                vtx,
                pkt,
                (u32)strip->prim_00,
                tri_idx,
                &adc_history);

            pkt += 3;
            vtx += 1;
            tri_idx += 1;
        } while (vtx != vtx_end);

        egboot_w15_flush_strip(pkt_base, pkt, pkt_end, vtx_count);
        strip = egboot_w15_next_strip(vtx_end);
    }
}

/* 0x0010DF28 */
void EgBoot_SubmitEntityGifTexturedConstLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Vec4 *color_scale,
    const EgBootW15Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | EGBOOT_W15_TEX0_OVERRIDE_LO;
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW15StripHeader *strip = mesh_desc->strips_34;

    while (remaining_strips > 0) {
        EgBootW15Qword *pkt_base = egboot_w15_gif_buf(g_egcore_gif_buffer_index);
        u32 vtx_count = (u32)strip->vtx_count_02;
        const EgBootW15StripVertex *vtx = egboot_w15_strip_vertices(strip);
        const EgBootW15StripVertex *vtx_end = vtx + vtx_count;
        EgBootW15Qword *pkt_end;
        EgBootW15Qword *pkt;
        u32 adc_history = 0U;
        s32 tri_idx = 0;

        remaining_strips -= 1;
        pkt = egboot_w15_begin_strip(
            pkt_base,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            &pkt_end);

        do {
            s16 pos_idx = vtx->pos_idx_0c;

            pkt[0] = egboot_w15_vu0_pack_stq(vtx->u_00, vtx->v_04, vtx_proj[pos_idx].z);
            pkt[1] = egboot_w15_vu0_pack_scaled_rgbaq(*color_scale, vtx->color_10);
            pkt[2] = vtx_positions[pos_idx];

            pkt_end = egboot_w15_subdiv_step(
                pkt_end,
                mesh_desc,
                vtx_positions,
                vtx,
                pkt,
                (u32)strip->prim_00,
                tri_idx,
                &adc_history);

            pkt += 3;
            vtx += 1;
            tri_idx += 1;
        } while (vtx != vtx_end);

        egboot_w15_flush_strip(pkt_base, pkt, pkt_end, vtx_count);
        strip = egboot_w15_next_strip(vtx_end);
    }
}
