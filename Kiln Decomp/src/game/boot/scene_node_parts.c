#include "boot/scene_node_parts.h"

static const EgBootW13Mat44 *egboot_w13_prepare_node_lighting(
    const EgBootW13SceneNode *node,
    EgBootW13Vec4 *out_color,
    EgBootW13Vu0State *vu0) {
    const EgBootW13Mat44 *light_dir_src;

    switch (node->vis_stage) {
        case 0U:
        case 3U:
        case 4U:
        case 6U:
        case 9U:
            if (node->user_data != NULL) {
                f32 scale = node->user_data->color_scale_10;

                out_color->x = node->color_100.x * scale;
                out_color->y = node->color_100.y * scale;
                out_color->z = node->color_100.z * scale;
                out_color->w = node->color_100.w;
            } else {
                *out_color = node->color_100;
            }
            light_dir_src = &node->light_block->normal_light_mat;
            vu0->light_col_mat = node->light_block->color_light_mat;
            break;

        case 1U:
        case 2U:
        case 5U:
        case 7U:
        case 8U:
        default:
            *out_color = node->color_100;
            light_dir_src = &g_egboot_vif_init_block_a;
            vu0->light_col_mat = g_egboot_vif_init_block_b;
            break;
    }

    return light_dir_src;
}

static void egboot_w13_init_gif_tags(
    EgBootW13Qword *gif_tag_buf,
    EgBootW13Qword *prim_gif_tag) {
    gif_tag_buf->words[0] = 0U;
    gif_tag_buf->words[1] = 0U;
    gif_tag_buf->words[2] = EGBOOT_W13_GIF_TAG_LO_TAG;
    gif_tag_buf->words[3] = 0U;

    prim_gif_tag->words[0] = EGBOOT_W13_GIF_NLOOP_ONE;
    prim_gif_tag->words[1] = EGBOOT_W13_GIF_FLAG_PRIM;
    prim_gif_tag->words[2] = EGBOOT_W13_GIF_REGS_AD;
    prim_gif_tag->words[3] = 0U;
}

static void egboot_w13_dispatch_part_callbacks(
    EgBootW13SceneNode *node,
    EgBootW13MaterialEntry *mat_entry,
    const EgBootW13ScratchSlot *slot,
    const EgBootW13Vec4 *color_vec,
    EgBootW13Qword *gif_tag_buf,
    const EgBootW13Qword *prim_gif_tag,
    s32 hook_idx,
    EgBootW13Vu0State *vu0) {
    node->cb_124(
        mat_entry->vtx_positions_3c,
        slot->pos_out_00,
        slot->proj_out_04,
        (u32)mat_entry->vtx_count_38);

    if (node->cb_128 != NULL) {
        node->cb_128(node, mat_entry, hook_idx, slot->extra_out_0c);
        vu0->light_col_tmp_a = node->light_block->color_light_mat.cols[1];
        vu0->light_col_tmp_b = node->light_block->color_light_mat.cols[2];
    }

    if (node->cb_12c != NULL) {
        node->cb_12c(
            color_vec,
            mat_entry->normals_44,
            slot->color_out_08,
            (u32)mat_entry->normal_count_40);
    }

    node->cb_130(
        node,
        gif_tag_buf,
        prim_gif_tag,
        mat_entry,
        slot->pos_out_00,
        slot->color_out_08,
        slot->proj_out_04,
        slot->extra_out_0c);
    (void)vu0;
}

/* 0x00106810 */
void EgBoot_RenderSceneNodeParts(EgBootW13SceneNode *node, s32 ref_idx) {
    EgBootW13Vu0State vu0;
    EgBootW13Vec4 color_vec;
    EgBootW13Qword gif_tag_buf;
    EgBootW13Qword prim_gif_tag;
    const EgBootW13Mat44 *light_dir_src;
    EgBootW13ModelHeader *skel_meta;
    u32 count;
    u32 i;

    light_dir_src = egboot_w13_prepare_node_lighting(node, &color_vec, &vu0);
    egboot_w13_init_gif_tags(&gif_tag_buf, &prim_gif_tag);

    skel_meta = node->skel_meta;
    if ((skel_meta->flags_01 & EGBOOT_W13_MODEL_FLAG_SKINNED) != 0U) {
        count = (u32)skel_meta->sub_group->part_count;
    } else {
        count = (u32)skel_meta->group_count;
    }

    vu0.light_dir_mat = egboot_w13_vu0_mul_mat33(light_dir_src, &node->local_matrix);
    vu0.mvp_mat = node->model_view_matrix;

    if (count == 0U) {
        return;
    }

    for (i = 0U; i < count; i++) {
        EgBootW13ModelRef *model_ref;
        EgBootW13MaterialEntry *mat_entry;
        EgBootW13ScratchSlot *slot;
        u32 slot_idx;

        skel_meta = node->skel_meta;
        if ((skel_meta->flags_01 & EGBOOT_W13_MODEL_FLAG_SKINNED) != 0U) {
            const EgBootW13Bone *bone = &node->bone_table->bones[i];
            EgBootW13Mat44 base_light_mat;

            slot_idx = (u32)bone->group_id;
            if (slot_idx == EGBOOT_W13_SKIP_GROUP_ID) {
                continue;
            }

            model_ref = skel_meta->refs_08[ref_idx];
            mat_entry = &model_ref->materials[slot_idx];
            if (mat_entry->vtx_count_38 == 0U) {
                continue;
            }

            base_light_mat = egboot_w13_vu0_mul_mat33(light_dir_src, &node->local_matrix);
            vu0.light_dir_mat = egboot_w13_vu0_mul_mat33(&base_light_mat, &bone->local_matrix);
            vu0.mvp_mat = egboot_w13_vu0_mul_mat44(&node->model_view_matrix, &bone->local_matrix);
        } else {
            slot_idx = i;
            model_ref = skel_meta->refs_08[ref_idx];
            mat_entry = &model_ref->materials[slot_idx];
            if (mat_entry->vtx_count_38 == 0U) {
                continue;
            }
        }

        slot = &model_ref->scratch_slots[slot_idx];
        egboot_w13_dispatch_part_callbacks(
            node,
            mat_entry,
            slot,
            &color_vec,
            &gif_tag_buf,
            &prim_gif_tag,
            (s32)i,
            &vu0);
    }
}

/* 0x00106C60 */
void EgBoot_RenderSkinnedSceneNodeParts(EgBootW13SceneNode *node, s32 ref_idx) {
    EgBootW13Vu0State vu0;
    EgBootW13Vec4 color_vec;
    EgBootW13Qword gif_tag_buf;
    EgBootW13Qword prim_gif_tag;
    const EgBootW13Mat44 *light_dir_src;
    u32 part_count;
    u32 i;

    part_count = (u32)node->skel_meta->sub_group->part_count;
    light_dir_src = egboot_w13_prepare_node_lighting(node, &color_vec, &vu0);
    egboot_w13_init_gif_tags(&gif_tag_buf, &prim_gif_tag);

    if (part_count == 0U) {
        return;
    }

    for (i = 0U; i < part_count; i++) {
        const EgBootW13Bone *bones = node->bone_table->bones;
        const EgBootW13Bone *bone = &bones[i];
        const EgBootW13Bone *target_bone;
        EgBootW13ModelRef *model_ref;
        EgBootW13MaterialEntry *mat_entry;
        EgBootW13ScratchSlot *slot;
        EgBootW13Mat44 base_light_mat;
        u32 slot_idx;
        u32 bone_matrix_idx;

        slot_idx = (u32)bone->group_id;
        if (slot_idx == EGBOOT_W13_SKIP_GROUP_ID) {
            continue;
        }

        model_ref = node->skel_meta->refs_08[ref_idx];
        mat_entry = &model_ref->materials[slot_idx];
        if (mat_entry->vtx_count_38 == 0U) {
            continue;
        }

        bone_matrix_idx = (u32)bone->chain_next_index;
        target_bone = &bones[bone_matrix_idx];

        base_light_mat = egboot_w13_vu0_mul_mat33(light_dir_src, &node->local_matrix);
        vu0.light_dir_mat = egboot_w13_vu0_mul_mat33(&base_light_mat, &target_bone->local_matrix);
        vu0.mvp_mat = egboot_w13_vu0_mul_mat44(&node->model_view_matrix, &target_bone->local_matrix);

        slot = &model_ref->scratch_slots[slot_idx];
        egboot_w13_dispatch_part_callbacks(
            node,
            mat_entry,
            slot,
            &color_vec,
            &gif_tag_buf,
            &prim_gif_tag,
            (s32)bone_matrix_idx,
            &vu0);
    }
}
