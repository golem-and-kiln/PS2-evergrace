#include "core/draw_entity_shadow.h"

static EgCoreW20Vec4 egcore_w20_vu0_mul_mat_col(s32 mat_base, const EgCoreW20Vec4 *col) {
    EgVu0Vec4 acc;
    EgCoreW20Vec4 out;

    acc.x = (g_eg_vu0.vf[mat_base + 0].x * col->x) +
            (g_eg_vu0.vf[mat_base + 1].x * col->y) +
            (g_eg_vu0.vf[mat_base + 2].x * col->z);
    acc.y = (g_eg_vu0.vf[mat_base + 0].y * col->x) +
            (g_eg_vu0.vf[mat_base + 1].y * col->y) +
            (g_eg_vu0.vf[mat_base + 2].y * col->z);
    acc.z = (g_eg_vu0.vf[mat_base + 0].z * col->x) +
            (g_eg_vu0.vf[mat_base + 1].z * col->y) +
            (g_eg_vu0.vf[mat_base + 2].z * col->z);
    acc.w = (g_eg_vu0.vf[mat_base + 0].w * col->x) +
            (g_eg_vu0.vf[mat_base + 1].w * col->y) +
            (g_eg_vu0.vf[mat_base + 2].w * col->z);
    g_eg_vu0.acc = acc;

    out.x = acc.x + (g_eg_vu0.vf[mat_base + 3].x * col->w);
    out.y = acc.y + (g_eg_vu0.vf[mat_base + 3].y * col->w);
    out.z = acc.z + (g_eg_vu0.vf[mat_base + 3].z * col->w);
    out.w = acc.w + (g_eg_vu0.vf[mat_base + 3].w * col->w);
    return out;
}

static EgCoreW20Vec4 egcore_w20_vu0_mul_vf_cols(s32 mat_base, s32 col_vf_idx) {
    EgCoreW20Vec4 col;

    eg_vu0_store_vec4(&col, col_vf_idx);
    return egcore_w20_vu0_mul_mat_col(mat_base, &col);
}

static void egcore_w20_vu0_mul_mat_pair(s32 dst_base, s32 left_base, s32 right_base) {
    s32 col_idx;

    for (col_idx = 0; col_idx < 4; col_idx++) {
        EgCoreW20Vec4 res = egcore_w20_vu0_mul_vf_cols(left_base, right_base + col_idx);
        eg_vu0_load_vec4(dst_base + col_idx, &res);
    }
}

static void egcore_w20_apply_adc_clip(EgCoreW20IVec4 *dst_pos) {
    if (((u32)dst_pos->z > EGCORE_W20_GS_Z_MAX) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGCORE_W20_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGCORE_W20_GS_ADC_BIT);
    }
}

static void egcore_w20_project_dual_vert(
    const EgCoreW20Vec4 *src,
    EgCoreW20IVec4 *dst_pos,
    EgCoreW20Vec4 *dst_stq,
    EgCoreW20Vec4 *dst_proj2,
    s32 vf_pos_idx,
    s32 vf_stq_idx,
    s32 vf_proj2_idx,
    s32 apply_fog) {
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgCoreW20Vec4 clip1 = egcore_w20_vu0_mul_mat_col(1, src);
    EgCoreW20Vec4 clip2 = egcore_w20_vu0_mul_mat_col(22, src);
    EgCoreW20Vec4 stq;
    EgCoreW20Vec4 proj1;
    EgCoreW20Vec4 proj2;
    EgCoreW20IVec4 out_pos;
    f32 q1;
    f32 q2;

    q1 = vf0.w / clip1.w;
    g_eg_vu0.q = q1;

    stq.x = 0.0f;
    stq.y = 0.0f;
    stq.z = q1;
    stq.w = 0.0f;
    eg_vu0_load_vec4(vf_stq_idx, &stq);
    *dst_stq = stq;

    proj1.x = clip1.x * q1;
    proj1.y = clip1.y * q1;
    proj1.z = clip1.z * q1;
    if (apply_fog != 0) {
        EgVu0Vec4 fog_params = g_eg_vu0.vf[12];
        f32 fog_val = (fog_params.w * q1) - fog_params.z;
        if (fog_val < fog_params.x) {
            fog_val = fog_params.x;
        }
        if (fog_val > fog_params.y) {
            fog_val = fog_params.y;
        }
        proj1.w = fog_val;
    } else {
        proj1.w = clip1.w * q1;
    }

    out_pos.x = (s32)(proj1.x * EGCORE_W20_FIXED4_SCALE);
    out_pos.y = (s32)(proj1.y * EGCORE_W20_FIXED4_SCALE);
    out_pos.z = (s32)(proj1.z * EGCORE_W20_FIXED4_SCALE);
    out_pos.w = (s32)(proj1.w * EGCORE_W20_FIXED4_SCALE);
    egcore_w20_store_ivec4_vf(vf_pos_idx, &out_pos);
    *dst_pos = out_pos;

    q2 = vf0.w / clip2.w;
    g_eg_vu0.q = q2;

    proj2.x = clip2.x * q2;
    proj2.y = clip2.y * q2;
    proj2.z = clip2.z * q2;
    proj2.w = clip2.w * q2;
    eg_vu0_load_vec4(vf_proj2_idx, &proj2);
    *dst_proj2 = proj2;
}

/* 0x00112368 */
void EgCore_DrawEntityMeshPass(
    const EgCoreW20Vec4 *ref_pos,
    const EgCoreW20EntityNode *source,
    u32 frame_addr,
    u32 flags,
    f32 scale) {
    EgCoreW20Quadword gif_tag_scratch;
    EgCoreW20Quadword hdr_quad_b;
    EgCoreW20Quadword hdr_quad_a;
    const EgCoreW20SkelMeta *skel_meta = source->skel_meta;
    u32 part_table_idx = (skel_meta->part_tables[1] != NULL) ? 1U : 0U;
    u32 textured = flags & EGCORE_W20_PASS_TEXTURED;
    u32 part_count;
    u32 part_idx;

    if ((flags & EGCORE_W20_PASS_CLEAR_TARGET) != 0U) {
        EgCore_ClearRenderTargetRegion(frame_addr);
    }

    EgCore_BuildEntityTransformMatrix(ref_pos, source, source->user_data->view_proj_mat, scale);

    /* Zero-init unused scratch header words to avoid uninitialized stack reads */
    hdr_quad_a.words[0] = 0U;
    hdr_quad_a.words[1] = 0U;
    hdr_quad_a.words[2] = 0U;
    hdr_quad_a.words[3] = 0U;
    egcore_w20_init_mesh_packet_quads(textured, &gif_tag_scratch, &hdr_quad_b, &hdr_quad_a);

    skel_meta = source->skel_meta;
    part_count = ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U)
                     ? (u32)skel_meta->rig_desc->part_count
                     : (u32)skel_meta->part_count;

    for (part_idx = 0U; part_idx < part_count; part_idx++) {
        const EgCoreW20PartTable *part_table;
        const EgCoreW20MeshDrawHeader *mesh;
        const EgCoreW20VertBufEntry *buf_entry;
        u32 entry_idx;

        skel_meta = source->skel_meta;
        part_table = skel_meta->part_tables[part_table_idx];

        if ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U) {
            const EgCoreW20BoneMatrixEntry *bone = &source->bone_state->matrices[part_idx];
            u32 mesh_idx = (u32)bone->mesh_idx;

            if (mesh_idx == EGCORE_W20_BATCH_SKIP_MESH) {
                continue;
            }
            if (part_table->meshes[mesh_idx].vert_count == 0U) {
                continue;
            }

            egcore_w20_load_mat2(source->user_data->view_proj_mat);
            egcore_w20_load_mat1(&bone->matrix);
            egcore_w20_vu0_mul_mat_pair(1, 22, 1);
            entry_idx = mesh_idx;
        } else {
            egcore_w20_load_mat1(source->user_data->view_proj_mat);
            entry_idx = part_idx;
        }

        mesh = &part_table->meshes[entry_idx];
        buf_entry = &part_table->vert_bufs[entry_idx];
        EgCore_TransformProjectVertsNoFog(mesh->src_verts, buf_entry->dst_verts, NULL, (s32)mesh->vert_count);

        if (textured == 0U) {
            EgCore_EmitMeshBatchPacket(
                &gif_tag_scratch,
                &hdr_quad_b,
                EGCORE_W20_MESH_DMATAG_TAG,
                mesh,
                buf_entry->dst_verts);
        } else {
            EgCore_EmitTexturedMeshBatchPacket(
                &gif_tag_scratch,
                &hdr_quad_b,
                &hdr_quad_a,
                EGCORE_W20_MESH_DMATAG_TAG,
                mesh,
                buf_entry->dst_verts);
        }
    }

    if ((flags & EGCORE_W20_PASS_DISPLAY_ENV) != 0U) {
        EgCore_SubmitDisplayEnvPacket();
    }
}

/* 0x00112A60 */
void EgCore_DrawEntityShadowVolume(
    EgCoreW20EntityNode *node,
    const EgCoreW20Vec4 *origin_pos,
    f32 scale) {
    EgCoreW20Vec4 uv_center_unused;
    EgCoreW20Quadword gif_tag_scratch;
    EgCoreW20Quadword hdr_quad;
    EgCoreW20Mat44 bone_view_proj;
    const EgCoreW20SkelMeta *skel_meta;
    u32 part_count;
    u32 part_idx;

    uv_center_unused = g_egcore_w20_shadow_uv_center;
    (void)uv_center_unused;
    (void)Timer_GetTicks();

    EgBoot_BuildNodeShadowMatrixScaled(node, origin_pos, scale);
    egcore_w20_load_mat1(node->user_data->view_proj_mat);
    if (EgCore_IsCullBoxInViewport(node->skel_meta->bounds) == 0) {
        return;
    }

    EgCore_SubmitBlendModePacket();
    egcore_w20_init_shadow_packet_quads(&gif_tag_scratch, &hdr_quad);

    skel_meta = node->skel_meta;
    part_count = ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U)
                     ? (u32)skel_meta->rig_desc->part_count
                     : (u32)skel_meta->part_count;

    for (part_idx = 0U; part_idx < part_count; part_idx++) {
        const EgCoreW20PartTable *part_table;
        const EgCoreW20MeshDrawHeader *mesh;
        const EgCoreW20VertBufEntry *buf_entry;
        u32 entry_idx;

        skel_meta = node->skel_meta;
        part_table = skel_meta->part_tables[0];

        if ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U) {
            const EgCoreW20BoneMatrixEntry *bone = &node->bone_state->matrices[part_idx];
            u32 mesh_idx = (u32)bone->mesh_idx;

            if (mesh_idx == EGCORE_W20_BATCH_SKIP_MESH) {
                continue;
            }
            if (part_table->meshes[mesh_idx].vert_count == 0U) {
                continue;
            }

            egcore_w20_load_mat2(&node->shadow_mat);
            egcore_w20_load_mat1(&bone->matrix);
            egcore_w20_vu0_mul_mat_pair(1, 22, 1);

            egcore_w20_load_mat16_19(node->user_data->view_proj_mat);
            egcore_w20_load_mat2(&bone->matrix);
            egcore_w20_vu0_mul_mat_pair(22, 16, 22);
            eg_vu0_store_vec4(&bone_view_proj.cols[0], 22);
            eg_vu0_store_vec4(&bone_view_proj.cols[1], 23);
            eg_vu0_store_vec4(&bone_view_proj.cols[2], 24);
            eg_vu0_store_vec4(&bone_view_proj.cols[3], 25);
            egcore_w20_load_mat2(&bone_view_proj);
            entry_idx = mesh_idx;
        } else {
            egcore_w20_load_mat1(&node->shadow_mat);
            egcore_w20_load_mat2(node->user_data->view_proj_mat);
            entry_idx = part_idx;
        }

        mesh = &part_table->meshes[entry_idx];
        buf_entry = &part_table->vert_bufs[entry_idx];
        EgCore_TransformProjectDualFogVerts(
            mesh->src_verts,
            buf_entry->dst_verts,
            buf_entry->dst_stq,
            buf_entry->dst_proj,
            (s32)mesh->vert_count);

        EgCore_EmitStqMeshBatchAtten(
            &gif_tag_scratch,
            &hdr_quad,
            mesh,
            buf_entry->dst_verts,
            buf_entry->aux_verts,
            buf_entry->dst_stq,
            buf_entry->dst_proj);
    }

    EgCore_SubmitZBufMaskClearPacket();
}

/* 0x00112D90 */
void EgCore_DrawEntityShadowProjective(
    const EgCoreW20EntityNode *node,
    const EgCoreW20Vec4 *origin_pos,
    f32 scale) {
    EgCoreW20Vec4 trans_uv;
    EgCoreW20Vec4 trans_y;
    EgCoreW20Vec4 scale_vec;
    EgCoreW20Mat44 shadow_proj_mat;
    EgCoreW20Quadword gif_tag_scratch;
    EgCoreW20Quadword hdr_quad;
    const EgCoreW20SkelMeta *skel_meta;
    u32 part_count;
    u32 part_idx;
    s32 col_idx;

    trans_uv = g_egcore_w20_shadow_uv_center;
    (void)Timer_GetTicks();

    sceVu0RotMatrixY(&shadow_proj_mat, &g_egfield_identity_matrix, -node->yaw);

    trans_y.x = 0.0f;
    trans_y.y = node->pos.y - origin_pos->y;
    trans_y.z = 0.0f;
    trans_y.w = 1.0f;
    sceVu0TransMatrix(&shadow_proj_mat, &shadow_proj_mat, &trans_y);
    sceVu0RotMatrixX(&shadow_proj_mat, &shadow_proj_mat, g_egcore_w20_neg_half_pi);

    scale_vec.x = scale;
    scale_vec.y = scale;
    scale_vec.z = scale;
    scale_vec.w = 1.0f;
    eg_vu0_load_vec4(16, &scale_vec);
    egcore_w20_load_mat2(&shadow_proj_mat);
    for (col_idx = 0; col_idx < 4; col_idx++) {
        g_eg_vu0.vf[22 + col_idx].x *= g_eg_vu0.vf[16].x;
        g_eg_vu0.vf[22 + col_idx].y *= g_eg_vu0.vf[16].y;
        g_eg_vu0.vf[22 + col_idx].z *= g_eg_vu0.vf[16].z;
        g_eg_vu0.vf[22 + col_idx].w *= g_eg_vu0.vf[16].w;
        eg_vu0_store_vec4(&shadow_proj_mat.cols[col_idx], 22 + col_idx);
    }

    sceVu0TransMatrix(&shadow_proj_mat, &shadow_proj_mat, &trans_uv);
    EgCore_SubmitBlendModePacket();
    egcore_w20_init_shadow_packet_quads(&gif_tag_scratch, &hdr_quad);

    skel_meta = node->skel_meta;
    part_count = ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U)
                     ? (u32)skel_meta->rig_desc->part_count
                     : (u32)skel_meta->part_count;

    for (part_idx = 0U; part_idx < part_count; part_idx++) {
        const EgCoreW20PartTable *part_table;
        const EgCoreW20MeshDrawHeader *mesh;
        const EgCoreW20VertBufEntry *buf_entry;
        u32 entry_idx;

        skel_meta = node->skel_meta;
        part_table = skel_meta->part_tables[0];

        if ((skel_meta->flags & EGCORE_W20_SKEL_SKINNED_BIT) != 0U) {
            const EgCoreW20BoneMatrixEntry *bone = &node->bone_state->matrices[part_idx];
            u32 mesh_idx = (u32)bone->mesh_idx;

            if (mesh_idx == EGCORE_W20_BATCH_SKIP_MESH) {
                continue;
            }
            if (part_table->meshes[mesh_idx].vert_count == 0U) {
                continue;
            }

            egcore_w20_load_mat2(&node->shadow_mat);
            egcore_w20_load_mat1(&bone->matrix);
            egcore_w20_vu0_mul_mat_pair(1, 22, 1);
            entry_idx = mesh_idx;
        } else {
            egcore_w20_load_mat1(&node->shadow_mat);
            entry_idx = part_idx;
        }

        egcore_w20_load_mat2(&shadow_proj_mat);
        mesh = &part_table->meshes[entry_idx];
        buf_entry = &part_table->vert_bufs[entry_idx];
        EgCore_TransformProjectDualFogVerts(
            mesh->src_verts,
            buf_entry->dst_verts,
            buf_entry->dst_stq,
            buf_entry->dst_proj,
            (s32)mesh->vert_count);

        if (node->render_mode == 0U) {
            EgCore_EmitStqMeshBatch(
                &gif_tag_scratch,
                &hdr_quad,
                mesh,
                buf_entry->dst_verts,
                buf_entry->aux_verts,
                buf_entry->dst_stq,
                buf_entry->dst_proj);
        } else {
            EgCore_EmitStqMeshBatchSubdiv(
                &gif_tag_scratch,
                &hdr_quad,
                mesh,
                buf_entry->dst_verts,
                buf_entry->aux_verts,
                buf_entry->dst_stq,
                buf_entry->dst_proj);
        }
    }

    EgCore_SubmitZBufMaskClearPacket();
}

/* 0x001130D8 */
void EgCore_TransformProjectDualVerts(
    const EgCoreW20Vec4 *src_positions,
    EgCoreW20IVec4 *dst_positions,
    EgCoreW20Vec4 *dst_stq,
    EgCoreW20Vec4 *dst_proj2,
    s32 vtx_count) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    while (remaining >= 3) {
        egcore_w20_project_dual_vert(
            &src_positions[idx + 0],
            &dst_positions[idx + 0],
            &dst_stq[idx + 0],
            &dst_proj2[idx + 0],
            26,
            19,
            16,
            0);
        egcore_w20_project_dual_vert(
            &src_positions[idx + 1],
            &dst_positions[idx + 1],
            &dst_stq[idx + 1],
            &dst_proj2[idx + 1],
            27,
            20,
            17,
            0);
        egcore_w20_project_dual_vert(
            &src_positions[idx + 2],
            &dst_positions[idx + 2],
            &dst_stq[idx + 2],
            &dst_proj2[idx + 2],
            28,
            21,
            18,
            0);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 0]);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 1]);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egcore_w20_project_dual_vert(
            &src_positions[idx],
            &dst_positions[idx],
            &dst_stq[idx],
            &dst_proj2[idx],
            26,
            19,
            16,
            0);
        egcore_w20_apply_adc_clip(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00113378 */
void EgCore_TransformProjectDualFogVerts(
    const EgCoreW20Vec4 *src_positions,
    EgCoreW20IVec4 *dst_positions,
    EgCoreW20Vec4 *dst_stq,
    EgCoreW20Vec4 *dst_proj2,
    s32 vtx_count) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    eg_vu0_load_vec4(12, &g_egboot_vif_init_block_c);

    while (remaining >= 3) {
        egcore_w20_project_dual_vert(
            &src_positions[idx + 0],
            &dst_positions[idx + 0],
            &dst_stq[idx + 0],
            &dst_proj2[idx + 0],
            26,
            19,
            16,
            1);
        egcore_w20_project_dual_vert(
            &src_positions[idx + 1],
            &dst_positions[idx + 1],
            &dst_stq[idx + 1],
            &dst_proj2[idx + 1],
            27,
            19,
            17,
            1);
        egcore_w20_project_dual_vert(
            &src_positions[idx + 2],
            &dst_positions[idx + 2],
            &dst_stq[idx + 2],
            &dst_proj2[idx + 2],
            28,
            19,
            18,
            1);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 0]);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 1]);
        egcore_w20_apply_adc_clip(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egcore_w20_project_dual_vert(
            &src_positions[idx],
            &dst_positions[idx],
            &dst_stq[idx],
            &dst_proj2[idx],
            26,
            19,
            16,
            1);
        egcore_w20_apply_adc_clip(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}
