#include "field/upload_tex_clut.h"

void *EgField_UploadTexAndClut(EgFieldW8TexHeader *tex_header) {
    u64 tex0;
    u64 clut_info;
    u32 tex_w;
    u32 rem_h;
    u32 max_h = 0U;
    u32 chunk_h;
    s32 psm;
    s32 tbp;
    s32 tbw;
    u8 *pix_ptr;
    u32 *clut_ptr;
    s32 clut_max;
    s32 clut_idx;

    sceGsSyncPath(0, 0);
    tex0 = tex_header->tex0;
    clut_ptr = eg_field_w8_tex_clut_bank(tex_header, 0);
    pix_ptr = tex_header->data;
    tex_w = (1U << ((u32)(tex0 >> 26) & 0xFU)) & 0xFFFFU;
    rem_h = (1U << ((u32)(tex0 >> 30) & 0xFU)) & 0xFFFFU;
    psm = (s32)((tex0 >> 20) & 0x3FU);
    tbp = (s32)(tex0 & 0x3FFFU);

    if (psm == 0x13) {
        max_h = (0x10000U / tex_w) & 0xFFFFU;
    } else if (psm == 0x14) {
        max_h = (0x20000U / tex_w) & 0xFFFFU;
    }

    while (rem_h != 0U) {
        s32 cur_psm;

        chunk_h = (rem_h < max_h) ? rem_h : max_h;
        tbw = (s32)((tex0 >> 14) & 0x3FU);
        cur_psm = (s32)((tex0 >> 20) & 0x3FU);
        sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_a, (s16)tbp, (s16)tbw, (s16)cur_psm, 0, 0, (s16)tex_w, (s16)chunk_h);
        FlushCache(0);
        sceGsExecLoadImage(&g_egfield_w8_gs_load_image_a, eg_field_w8_u8_to_u32_ptr(pix_ptr));

        tex0 = tex_header->tex0;
        cur_psm = (s32)((tex0 >> 20) & 0x3FU);
        if (cur_psm == 0x13) {
            s32 cur_tbw = (s32)((tex0 >> 14) & 0x3FU);
            s32 vram_step = (cur_tbw << 4) * (s32)chunk_h;
            s32 byte_step = ((s32)chunk_h << 4) * (cur_tbw << 2);
            pix_ptr += byte_step;
            tbp += ((vram_step < 0) ? (vram_step + 0x3F) : vram_step) >> 6;
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        } else if (cur_psm == 0x14) {
            s32 cur_tbw = (s32)((tex0 >> 14) & 0x3FU);
            s32 vram_step = cur_tbw * ((s32)chunk_h << 3);
            s32 byte_step = (cur_tbw << 4) * ((s32)chunk_h << 1);
            pix_ptr += byte_step;
            tbp += ((vram_step < 0) ? (vram_step + 0x3F) : vram_step) >> 6;
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        } else {
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        }
    }

    clut_info = tex_header->clut_info;
    eg_field_w8_wait_gif_dma();
    clut_max = (s32)((clut_info >> 21) & 0x7FFU);

    if (clut_max >= 0) {
        clut_idx = 0;
        while (clut_idx <= clut_max) {
            s32 cur_psm = (s32)((tex0 >> 20) & 0x3FU);
            if (cur_psm == 0x13) {
                s32 i;
                u64 cur_tex0;
                s32 csm;
                s32 cbp;
                s32 cpsm;

                for (i = 0; i < 0x100; i++) {
                    u32 color = *clut_ptr;
                    if ((color & 0xFF000000U) == 0x80000000U) {
                        *clut_ptr = (color & 0x00FFFFFFU) | 0x7F000000U;
                    }
                    clut_ptr++;
                }

                cur_tex0 = tex_header->tex0;
                csm = (s32)((cur_tex0 >> 55) & 1U);
                cbp = (s32)((cur_tex0 >> 37) & 0x3FFFU);
                cpsm = (s32)((cur_tex0 >> 51) & 0xFU);

                if (csm == 0) {
                    sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_a, (s16)(cbp + (clut_idx << 2)), 1, (s16)cpsm, 0, 0, 16, 16);
                    FlushCache(0);
                    sceGsExecLoadImage(&g_egfield_w8_gs_load_image_a, eg_field_w8_tex_clut_bank(tex_header, clut_idx << 10));
                } else {
                    sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_a, (s16)(cbp + clut_idx), 4, (s16)cpsm, 0, 0, 256, 1);
                    FlushCache(0);
                    sceGsExecLoadImage(&g_egfield_w8_gs_load_image_a, eg_field_w8_tex_clut_bank(tex_header, 0));
                }
                eg_field_w8_wait_gif_dma();
            } else if (cur_psm == 0x14) {
                s32 i;
                u64 cur_tex0;
                s32 csm;
                s32 cbp;
                s32 cpsm;

                for (i = 0; i < 0x10; i++) {
                    u32 color = *clut_ptr;
                    if ((color & 0xFF000000U) == 0x80000000U) {
                        *clut_ptr = (color & 0x00FFFFFFU) | 0x7F000000U;
                    }
                    clut_ptr++;
                }

                cur_tex0 = tex_header->tex0;
                csm = (s32)((cur_tex0 >> 55) & 1U);
                cbp = (s32)((cur_tex0 >> 37) & 0x3FFFU);
                cpsm = (s32)((cur_tex0 >> 51) & 0xFU);

                if (csm == 0) {
                    sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_a, (s16)(cbp + clut_idx), 1, (s16)cpsm, 0, 0, 8, 2);
                    FlushCache(0);
                    sceGsExecLoadImage(&g_egfield_w8_gs_load_image_a, eg_field_w8_tex_clut_bank(tex_header, clut_idx << 6));
                } else {
                    sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_a, (s16)(cbp + clut_idx), 1, (s16)cpsm, 0, 0, 16, 1);
                    FlushCache(0);
                    sceGsExecLoadImage(&g_egfield_w8_gs_load_image_a, eg_field_w8_tex_clut_bank(tex_header, 0));
                }
                eg_field_w8_wait_gif_dma();
            }

            clut_idx++;
            tex0 = tex_header->tex0;
        }
    }

    return eg_field_w8_tex_end(tex_header);
}

void *EgField_UploadTexOnly(EgFieldW8TexHeader *tex_header) {
    u64 tex0;
    u32 tex_w;
    u32 rem_h;
    u32 max_h = 0U;
    u32 chunk_h;
    s32 psm;
    s32 tbp;
    s32 tbw;
    u8 *pix_ptr;

    sceGsSyncPath(0, 0);
    tex0 = tex_header->tex0;
    pix_ptr = tex_header->data;
    tex_w = (1U << ((u32)(tex0 >> 26) & 0xFU)) & 0xFFFFU;
    rem_h = (1U << ((u32)(tex0 >> 30) & 0xFU)) & 0xFFFFU;
    psm = (s32)((tex0 >> 20) & 0x3FU);
    tbp = (s32)(tex0 & 0x3FFFU);

    if (psm == 0x13) {
        max_h = (0x10000U / tex_w) & 0xFFFFU;
    } else if (psm == 0x14) {
        max_h = (0x20000U / tex_w) & 0xFFFFU;
    }

    while (rem_h != 0U) {
        s32 cur_psm;

        chunk_h = (rem_h < max_h) ? rem_h : max_h;
        tbw = (s32)((tex0 >> 14) & 0x3FU);
        cur_psm = (s32)((tex0 >> 20) & 0x3FU);
        sceGsSetDefLoadImage(&g_egfield_w8_gs_load_image_b, (s16)tbp, (s16)tbw, (s16)cur_psm, 0, 0, (s16)tex_w, (s16)chunk_h);
        FlushCache(0);
        sceGsExecLoadImage(&g_egfield_w8_gs_load_image_b, eg_field_w8_u8_to_u32_ptr(pix_ptr));

        tex0 = tex_header->tex0;
        cur_psm = (s32)((tex0 >> 20) & 0x3FU);
        if (cur_psm == 0x13) {
            s32 cur_tbw = (s32)((tex0 >> 14) & 0x3FU);
            s32 vram_step = (cur_tbw << 4) * (s32)chunk_h;
            s32 byte_step = ((s32)chunk_h << 4) * (cur_tbw << 2);
            pix_ptr += byte_step;
            tbp += ((vram_step < 0) ? (vram_step + 0x3F) : vram_step) >> 6;
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        } else if (cur_psm == 0x14) {
            s32 cur_tbw = (s32)((tex0 >> 14) & 0x3FU);
            s32 vram_step = cur_tbw * ((s32)chunk_h << 3);
            s32 byte_step = (cur_tbw << 4) * ((s32)chunk_h << 1);
            pix_ptr += byte_step;
            tbp += ((vram_step < 0) ? (vram_step + 0x3F) : vram_step) >> 6;
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        } else {
            rem_h = (rem_h - chunk_h) & 0xFFFFU;
        }
    }

    eg_field_w8_wait_gif_dma();
    return eg_field_w8_tex_end(tex_header);
}

void EgField_EvalHermiteVec4(EgFieldW8Vec4 *out_vec, const EgFieldW8Vec4 *p0, const EgFieldW8Vec4 *p1, const EgFieldW8Vec4 *m0, const EgFieldW8Vec4 *m1, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 three_t2 = t2 * 3.0f;
    f32 two_t2 = t2 + t2;
    f32 two_t3 = t3 + t3;
    f32 neg_two_t3 = t3 * -2.0f;
    f32 h00 = (two_t3 - three_t2) + 1.0f;
    f32 h01 = neg_two_t3 + three_t2;
    f32 h10 = (t3 - two_t2) + t;
    f32 h11 = t3 - t2;

    out_vec->x = p0->x * h00 + p1->x * h01 + m0->x * h10 + m1->x * h11;
    out_vec->y = p0->y * h00 + p1->y * h01 + m0->y * h10 + m1->y * h11;
    out_vec->z = p0->z * h00 + p1->z * h01 + m0->z * h10 + m1->z * h11;
    out_vec->w = p0->w * h00 + p1->w * h01 + m0->w * h10 + m1->w * h11;
}

s32 EgField_UpdateAnimAndModel(UploadTexClutEgCoreModelUnit *actor, s32 anim_id) {
    EgFieldW8Rig *rig = actor->rig;
    EgFieldW8AnimWork *anim_work = actor->anim_work;
    EgFieldW8AnimCtrl *anim_ctrl = rig->anim_ctrl;
    u32 bone_count = (u32)anim_ctrl->bone_count;
    u32 clip_count;
    EgFieldW8AnimClip *clips;
    u32 clip_idx;
    EgFieldW8AnimClip *clip;
    EgFieldW8BoneNode *bones;
    u32 any_updated = 0U;
    u8 *track_cursor;
    EgFieldW8RootMotion *root_motion;

    if (anim_work == NULL) {
        return 1;
    }

    if ((u32)anim_work->state_04 == (u32)anim_id) {
        if (anim_work->state_06 == 1U) {
            return 1;
        }
    } else if ((u32)anim_work->state_04 != 0x7FU) {
        anim_work->prev_state_05 = anim_work->state_04;
        anim_work->state_04 = 0x7FU;
        if (anim_work->root_motion != NULL) {
            eg_field_w8_write_quad_to_root(anim_work->root_motion, &g_egcore_default_quad);
        }
        anim_ctrl = actor->rig->anim_ctrl;
    }

    clip_count = (u32)anim_ctrl->clip_count;
    clips = anim_ctrl->clips;
    for (clip_idx = 0U; clip_idx < clip_count; clip_idx++) {
        if ((u32)clips[clip_idx].anim_id == (u32)anim_id) {
            break;
        }
    }

    if (clip_idx == clip_count) {
        return 1;
    }

    clip = &clips[clip_idx];
    bones = anim_work->bones;
    track_cursor = clip->track_data;

    if (bone_count != 0U) {
        EgFieldW8BoneNode *cur_bone = bones;
        u32 rem_bones = bone_count;

        while (rem_bones != 0U) {
            EgFieldW8BoneTail *tail = &cur_bone->tail;

            if ((tail->link.flags_18 & (1ULL << 56)) == 0ULL) {
                u32 mode;
                EgFieldW8AnimTrackNode *track_step = eg_field_w8_track_node(track_cursor, 0U);
                EgFieldW8AnimTrackNode *track_node = eg_field_w8_track_node(clip->track_data, track_step->bone_offset);

                tail->tail_active_1c = 0U;
                mode = (u32)(tail->link.flags_18 >> 58) & 0xFFU;

                if (mode == 2U) {
                    EgFieldW8Vec4 prev_rot = tail->rot;

                    EgUtil_StepAngleVec3Linear(
                        eg_field_w8_vec4_to_util3(&track_node->rot),
                        eg_field_w8_vec4_to_util3(&tail->rot),
                        0.25f,
                        g_egfield_w8_rot_step_min_b
                    );
                    cur_bone->delta = eg_field_w8_vec_sub_xyz(prev_rot, tail->rot);
                    if (tail->link.target_tail != NULL) {
                        EgFieldW8Vec4 *target_delta = eg_field_w8_bone_delta_vec(tail->link.target_tail);
                        tail->rot = eg_field_w8_vec_add_xyz(tail->rot, *target_delta);
                    }
                } else if (mode == 0U) {
                    EgFieldW8BoneNode *root_bone = &anim_work->bones[actor->rig->anim_ctrl->root_bone];
                    s32 step_ret;

                    if (cur_bone == root_bone && anim_work->root_motion != NULL) {
                        eg_field_w8_write_quad_to_vec4(&cur_bone->pos, &g_egcore_default_quad);
                    }
                    step_ret = EgWorld_ClampedLerpStepVec3Towards(
                        &track_node->pos,
                        &cur_bone->pos,
                        0.5f,
                        10.0f,
                        100.0f
                    );
                    if (step_ret == 0) {
                        any_updated++;
                    }
                    step_ret = EgUtil_StepAngleVec3Smooth(
                        eg_field_w8_vec4_to_util3(&track_node->rot),
                        eg_field_w8_vec4_to_util3(&tail->rot),
                        clip->step_ratio,
                        clip->step_min,
                        clip->step_max
                    );
                    if (step_ret == 0) {
                        any_updated++;
                    }
                } else if (mode == 3U) {
                    EgFieldW8Vec4 prev_rot = tail->rot;

                    EgUtil_StepAngleVec3Linear(
                        eg_field_w8_vec4_to_util3(&track_node->rot),
                        eg_field_w8_vec4_to_util3(&tail->rot),
                        0.25f,
                        g_egfield_w8_rot_step_min_a
                    );
                    cur_bone->delta = eg_field_w8_vec_sub_xyz(prev_rot, tail->rot);
                    tail->extra_angles.x = EgUtil_WrapAngle(tail->extra_angles.x);
                    tail->extra_angles.y = EgUtil_WrapAngle(tail->extra_angles.y);
                    tail->extra_angles.z = EgUtil_WrapAngle(tail->extra_angles.z);
                }
            }

            rem_bones--;
            cur_bone++;
            track_cursor += 0x30;
        }
    }

    root_motion = anim_work->root_motion;
    if (root_motion != NULL) {
        EgFieldW8BoneNode *root_bone = &anim_work->bones[actor->rig->anim_ctrl->root_bone];

        root_motion->delta = eg_field_w8_vec_sub_xyz(root_bone->pos, root_motion->pos);
        root_motion->pos = root_bone->pos;
        eg_field_w8_write_quad_to_vec4(eg_field_w8_bone_offset_vec(root_bone), &g_egcore_default_quad);
        root_bone->pos.y = root_motion->extra_y;
    }

    if (any_updated != 0U) {
        return 0;
    }

    EgCore_UpdateModelMatrixAndQuad(actor);
    return 1;
}

void EgField_FindTargetEntity(s32 mode) {
    EgFieldW8StaticNode *best_node = NULL;
    f32 best_angle = g_egfield_w8_target_angle_init;
    f32 best_abs_diff = g_egfield_w8_target_angle_init;
    f32 best_dist = g_egfield_w8_target_dist_init;
    s32 i;

    g_egfield_player_status.target_mode = 0U;

    for (i = 0; i < EGFIELD_W8_STATIC_NODE_COUNT; i++) {
        EgFieldW8StaticNode *node = &g_egboot_static_nodes_1b0[i];
        EgFieldW8EntitySub *sub = node->sub;
        EgFieldW8Vec4 delta;
        EgFieldW8Vec4 sq;
        f32 player_base_y;
        f32 dy;
        f32 dist_xz;
        f32 limit;
        f32 abs_dy;
        f32 angle;
        f32 angle_diff;

        if (sub == NULL) {
            continue;
        }
        if ((node->flags_140 & 0xFFFF0000ULL) != 0ULL) {
            continue;
        }
        if (node->inactive_1a2 != 0U) {
            continue;
        }

        delta = eg_field_w8_vec_sub_xyz(node->pos, g_egfield_spawn_pos.pos);
        sq = eg_field_w8_vec_mul_xyz(delta, delta);
        player_base_y = g_egfield_spawn_pos.pos.y - (g_egfield_spawn_pos.height * 0.5f);
        dy = (node->pos.y - 250.0f) - player_base_y;
        dist_xz = sqrtf(sq.x + sq.z);

        if (sub->info == NULL) {
            limit = 1000.0f;
        } else {
            limit = (f32)sub->info->detect_range;
        }

        if (limit < dist_xz) {
            continue;
        }

        abs_dy = (0.0f < dy) ? dy : -dy;
        if (limit < abs_dy) {
            continue;
        }

        if (mode == 0) {
            if ((sub->kind_02 / 1000) == 9) {
                EgAi_CollectDropReward(eg_field_w8_node_to_ai(node));
            }
            continue;
        }

        angle = atan2f(delta.x, delta.z);
        angle_diff = EgUtil_AngleAbsDiff(angle, g_egfield_spawn_pos.yaw);

        if (angle_diff < best_abs_diff) {
            best_abs_diff = angle_diff;
            if (dist_xz < best_dist) {
                best_angle = angle;
                best_dist = dist_xz;
                best_node = node;
            }
        }
    }

    if (best_angle == g_egfield_w8_target_angle_none) {
        return;
    }

    if (mode == 1) {
        g_egfield_player_status.target_dist = best_dist;
        g_egfield_player_status.target_mode = (u8)mode;
        g_egfield_player_status.target_angle = best_angle;
        g_egfield_player_status.target_node = best_node;
    } else if (mode == 2) {
        EgAi_CollectDropReward(eg_field_w8_node_to_ai(best_node));
        EgField_OpenEntityText(eg_field_w8_node_to_dialog(best_node));
    }
}

void EgField_ComputeBoneWorldTransform(EgFieldW8Actor *actor, EgFieldW8AnimBone *bone, EgFieldW8Vec4 *out_pos, EgFieldW8Vec4 *out_angles) {
    EgFieldW8Matrix4 mat_a;
    EgFieldW8Matrix4 mat_b;
    EgFieldW8AnimBone *parent;
    u32 actor_mode;

    sceVu0RotMatrixX(&mat_a, &g_egfield_identity_matrix, EgUtil_WrapAngle(bone->rot.x));
    sceVu0RotMatrixZ(&mat_a, &mat_a, EgUtil_WrapAngle(bone->rot.z));
    sceVu0RotMatrixY(&mat_a, &mat_a, EgUtil_WrapAngle(bone->rot.y));
    sceVu0TransMatrix(&mat_a, &mat_a, &bone->pos);

    parent = bone->parent;
    while (parent != NULL) {
        sceVu0RotMatrixX(&mat_b, &g_egfield_identity_matrix, EgUtil_WrapAngle(parent->rot.x));
        sceVu0RotMatrixZ(&mat_b, &mat_b, EgUtil_WrapAngle(parent->rot.z));
        sceVu0RotMatrixY(&mat_b, &mat_b, EgUtil_WrapAngle(parent->rot.y));
        sceVu0TransMatrix(&mat_b, &mat_b, &parent->pos);
        eg_field_w8_mat_mul(&mat_a, &mat_b, &mat_a);
        parent = parent->parent;
    }

    actor_mode = (u32)actor->mode_141;
    if (actor_mode == 2U) {
        sceVu0RotMatrixY(&mat_b, &g_egfield_identity_matrix, EgUtil_WrapAngle(actor->rot.y));
        mat_b.rows[3] = eg_field_w8_vec_add_xyz(mat_b.rows[3], actor->pos);
    } else if (actor_mode == 3U) {
        sceVu0RotMatrixY(&mat_b, &g_egfield_identity_matrix, g_egfield_w8_actor_yaw_bias_b);
        sceVu0RotMatrixZ(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.z));
        sceVu0RotMatrixX(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.x));
        sceVu0RotMatrixY(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.y));
        mat_b.rows[3] = eg_field_w8_vec_add_xyz(mat_b.rows[3], actor->pos);
        if (actor->mirror_219 != 0U) {
            mat_b.rows[0].x = -mat_b.rows[0].x;
            mat_b.rows[0].z = -mat_b.rows[0].z;
        }
    } else {
        sceVu0RotMatrixY(&mat_b, &g_egfield_identity_matrix, g_egfield_w8_actor_yaw_bias_a);
        sceVu0RotMatrixZ(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.z));
        sceVu0RotMatrixX(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.x));
        sceVu0RotMatrixY(&mat_b, &mat_b, EgUtil_WrapAngle(actor->rot.y));
        mat_b.rows[3] = eg_field_w8_vec_add_xyz(mat_b.rows[3], actor->pos);
    }

    eg_field_w8_mat_mul(&mat_a, &mat_b, &mat_a);

    if (out_pos != NULL) {
        *out_pos = mat_a.rows[3];
    }

    if (out_angles != NULL) {
        EgFieldW8Vec4 fwd = eg_field_w8_mat_mul_vec3(&mat_a, g_egfield_w8_bone_aim_axis_a);
        f32 xz_len = sqrtf(fwd.x * fwd.x + fwd.z * fwd.z);
        f32 pitch = atan2f(fwd.y, xz_len);

        out_angles->x = pitch;
        if (0.0f < pitch) {
            if (pitch == g_egfield_w8_bone_pitch_limit_pos) {
                fwd = eg_field_w8_mat_mul_vec3(&mat_a, g_egfield_w8_bone_aim_axis_b);
            }
        } else {
            f32 neg_pitch = -pitch;
            if (neg_pitch == g_egfield_w8_bone_pitch_limit_neg) {
                fwd = eg_field_w8_mat_mul_vec3(&mat_a, g_egfield_w8_bone_aim_axis_b);
            }
        }

        out_angles->y = EgUtil_WrapAngle(atan2f(fwd.x, fwd.z) + g_egfield_w8_bone_yaw_offset);
        out_angles->z = 0.0f;
        out_angles->w = 1.0f;
    }
}

void EgField_UpdateCameraRig(void) {
    u32 state = (u32)g_egfield_stage_work_b.state_01;
    u8 next_flag = 1U;
    EgFieldW8Vec4 cam_target_pos;
    EgFieldW8Vec4 target_angles;

    if (state == 1U) {
        u32 mode = (u32)g_egfield_stage_work_b.mode_00;
        if (mode == 0U) {
            g_egfield_w8_cam_pos = g_egfield_stage_work_b.pos;
            g_egmenu_fx_zero_vec = g_egfield_stage_work_b.angles;
        } else if (mode == 1U) {
            f32 pos_min = g_egfield_w8_cam_pos_step_min_a;
            f32 rot_min = g_egfield_w8_cam_rot_step_min_a;

            if (EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.pos_step_cur, g_egfield_stage_work_b.pos_ratio, g_egfield_stage_work_b.pos_step, pos_min) != -1) {
                next_flag = 0U;
            }
            if (EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.rot_step_cur, g_egfield_stage_work_b.rot_ratio, g_egfield_stage_work_b.rot_step, rot_min) != -1) {
                next_flag = 0U;
            }
            if (EgWorld_ClampedLerpStepVec3Towards(&g_egfield_stage_work_b.pos, &g_egfield_w8_cam_pos, g_egfield_stage_work_b.pos_step, pos_min, g_egfield_stage_work_b.pos_step_cur) != -1) {
                next_flag = 0U;
            }
            if (EgUtil_StepAngleVec3Smooth(eg_field_w8_vec4_to_util3(&g_egfield_stage_work_b.angles), eg_field_w8_vec4_to_util3(&g_egmenu_fx_zero_vec), g_egfield_stage_work_b.rot_step, rot_min, g_egfield_stage_work_b.rot_step_cur) != -1) {
                next_flag = 0U;
            }
        }
    } else if (state == 2U || state == 3U) {
        f32 dist = g_egfield_stage_work_b.dist;
        f32 cos_x = CRT__cosf(g_egfield_stage_work_b.angles.x);
        f32 horiz = dist * cos_x;
        EgFieldW8Vec4 base_pos;
        u32 mode;

        if (state == 2U) {
            base_pos = eg_field_w8_vec_add_xyz(*g_egfield_stage_work_b.target, g_egfield_stage_work_b.offset);
        } else {
            base_pos = eg_field_w8_vec_add_xyz(g_egfield_stage_work_b.pos, g_egfield_stage_work_b.offset);
        }

        cam_target_pos.x = base_pos.x - horiz * sinf(g_egfield_stage_work_b.angles.y);
        cam_target_pos.y = base_pos.y + dist * sinf(g_egfield_stage_work_b.angles.x);
        cam_target_pos.z = base_pos.z - horiz * CRT__cosf(g_egfield_stage_work_b.angles.y);
        cam_target_pos.w = base_pos.w;

        mode = (u32)g_egfield_stage_work_b.mode_00;
        if (mode == 0U) {
            g_egfield_w8_cam_pos = cam_target_pos;
            g_egmenu_fx_zero_vec = g_egfield_stage_work_b.angles;
        } else if (mode == 1U) {
            f32 pos_min = g_egfield_w8_cam_pos_step_min_b;
            f32 rot_min = g_egfield_w8_cam_rot_step_min_b;

            if (EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.pos_step_cur, g_egfield_stage_work_b.pos_ratio, g_egfield_stage_work_b.pos_step, pos_min) != -1) {
                next_flag = 0U;
            }
            if (EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.rot_step_cur, g_egfield_stage_work_b.rot_ratio, g_egfield_stage_work_b.rot_step, rot_min) != -1) {
                next_flag = 0U;
            }
            if (EgWorld_ClampedLerpStepVec3Towards(&cam_target_pos, &g_egfield_w8_cam_pos, g_egfield_stage_work_b.pos_step, pos_min, g_egfield_stage_work_b.pos_step_cur) != -1) {
                next_flag = 0U;
            }
            if (EgUtil_StepAngleVec3Smooth(eg_field_w8_vec4_to_util3(&g_egfield_stage_work_b.angles), eg_field_w8_vec4_to_util3(&g_egmenu_fx_zero_vec), g_egfield_stage_work_b.rot_step, rot_min, g_egfield_stage_work_b.rot_step_cur) != -1) {
                next_flag = 0U;
            }
        }
    } else if (state == 4U) {
        f32 follow_pos_step = g_egfield_w8_cam_follow_pos_step;
        EgFieldW8Vec4 delta;
        EgFieldW8Vec4 sq;
        f32 dist_xz;
        f32 follow_rot_step;

        EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.pos_step_cur, g_egfield_stage_work_b.pos_ratio, g_egfield_stage_work_b.pos_step, follow_pos_step);
        cam_target_pos = eg_field_w8_vec_add_xyz(g_egfield_w8_cam_pos, g_egfield_stage_work_b.follow_offset);
        EgWorld_ClampedLerpStepVec3Towards(&cam_target_pos, &g_egfield_w8_cam_pos, g_egfield_stage_work_b.pos_step, follow_pos_step, g_egfield_stage_work_b.pos_step_cur);

        delta = eg_field_w8_vec_sub_xyz(*g_egfield_stage_work_b.target, g_egfield_w8_cam_pos);
        sq = eg_field_w8_vec_mul_xyz(delta, delta);
        dist_xz = sqrtf(sq.x + sq.z);
        follow_rot_step = g_egfield_w8_cam_follow_rot_step;

        target_angles.x = atan2f(-delta.y, dist_xz);
        target_angles.y = atan2f(delta.x, delta.z);
        target_angles.z = 0.0f;

        EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_b.rot_step_cur, g_egfield_stage_work_b.rot_ratio, g_egfield_stage_work_b.rot_step, follow_rot_step);
        if (EgUtil_StepAngleVec3Smooth(eg_field_w8_vec4_to_util3(&target_angles), eg_field_w8_vec4_to_util3(&g_egmenu_fx_zero_vec), g_egfield_stage_work_b.rot_step, follow_rot_step, g_egfield_stage_work_b.rot_step_cur) != -1) {
            next_flag = 1U;
        }
    }

    g_egfield_stage_work_b.stream_ready_02 = next_flag;
}

void EgField_CollectSurfaceContacts(void *unused_ctx, EgFieldW8Actor *actor, EgFieldW8Vec4 *pos) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgFieldW8MeshHeader *mesh;
    EgFieldW8Vec4 *verts;
    EgFieldW8Vec4 *normals;
    EgFieldW8MeshPrim *prim;
    u32 tri_count;
    u32 quad_count;
    f32 px;
    f32 pz;

    (void)unused_ctx;

    tri_next[0] = g_egfield_w8_tri_next_idx[0];
    tri_next[1] = g_egfield_w8_tri_next_idx[1];
    tri_next[2] = g_egfield_w8_tri_next_idx[2];
    quad_next[0] = g_egfield_w8_quad_next_idx[0];
    quad_next[1] = g_egfield_w8_quad_next_idx[1];
    quad_next[2] = g_egfield_w8_quad_next_idx[2];
    quad_next[3] = g_egfield_w8_quad_next_idx[3];

    if (actor->rot.y != 0.0f) {
        EgFieldW8Matrix4 rot_mat;
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, EgUtil_WrapAngle(-actor->rot.y));
        *pos = eg_field_w8_mat_mul_vec3(&rot_mat, *pos);
    }

    EgField_ScaleMeshToScratchpad(eg_field_w8_rig_to_mesh_host(actor->rig), eg_field_w8_vec4_to_field_vec4(&actor->scale));

    verts = g_egfield_active_vertex_ptr;
    mesh = actor->rig->mesh;
    normals = eg_field_w8_mesh_normals(mesh);
    tri_count = (u32)mesh->tri_count;
    quad_count = (u32)mesh->quad_count;
    prim = mesh->prims;

    while (tri_count != 0U) {
        u16 prim_tag = (u16)prim->flag_a | ((u16)prim->flag_b << 8);
        tri_count--;

        if (prim_tag != 0U && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)) {
            EgFieldW8Vec4 *normal = &normals[prim->normal_idx];
            f32 ny = normal->y;

            if (ny != 0.0f) {
                EgFieldW8Vec4 *tri_verts[3];
                s32 edge_idx;
                s32 outside = 0;

                px = pos->x;
                pz = pos->z;
                tri_verts[0] = &verts[prim->vert_idx[0]];
                tri_verts[1] = &verts[prim->vert_idx[1]];
                tri_verts[2] = &verts[prim->vert_idx[2]];

                for (edge_idx = 2; edge_idx >= 0; edge_idx--) {
                    EgFieldW8Vec4 *v_cur = tri_verts[edge_idx];
                    EgFieldW8Vec4 *v_next = tri_verts[tri_next[edge_idx]];

                    if (0.0f < ny) {
                        f32 lhs = (v_next->x - v_cur->x) * (pz - v_cur->z);
                        f32 rhs = (v_next->z - v_cur->z) * (px - v_cur->x);
                        if (lhs < rhs) {
                            outside = 1;
                            break;
                        }
                    }
                    if (ny < 0.0f) {
                        f32 lhs = (v_next->z - v_cur->z) * (px - v_cur->x);
                        f32 rhs = (v_next->x - v_cur->x) * (pz - v_cur->z);
                        if (lhs < rhs) {
                            outside = 1;
                            break;
                        }
                    }
                }

                if (outside == 0) {
                    EgFieldW8Vec4 *v0 = tri_verts[0];
                    f32 surface_y = (normal->x * (v0->x - px) + normal->z * (v0->z - pz) + ny * v0->y) / ny + actor->pos.y;
                    u32 slot = (u32)g_egfield_push_impulses.contact_count;

                    g_egfield_push_impulses.tag_flags[slot] = prim->flag_a;
                    g_egfield_push_impulses.hit_w[slot] = ny;
                    g_egfield_push_impulses.hit_y[slot] = surface_y;
                    g_egfield_push_impulses.hit_actors[slot] = actor;
                    g_egfield_push_impulses.contact_count = (u8)(slot + 1U);
                }
            }
        }

        prim++;
    }

    while (quad_count != 0U) {
        u16 prim_tag = (u16)prim->flag_a | ((u16)prim->flag_b << 8);
        quad_count--;

        if (prim_tag != 0U && prim_tag != 0xFFFFU && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)) {
            EgFieldW8Vec4 *normal = &normals[prim->normal_idx];
            f32 ny = normal->y;

            if (ny != 0.0f) {
                EgFieldW8Vec4 *quad_verts[4];
                s32 edge_idx;
                s32 outside = 0;

                px = pos->x;
                pz = pos->z;
                quad_verts[0] = &verts[prim->vert_idx[0]];
                quad_verts[1] = &verts[prim->vert_idx[1]];
                quad_verts[2] = &verts[prim->vert_idx[2]];
                quad_verts[3] = &verts[prim->vert_idx[3]];

                for (edge_idx = 3; edge_idx >= 0; edge_idx--) {
                    EgFieldW8Vec4 *v_cur = quad_verts[edge_idx];
                    EgFieldW8Vec4 *v_next = quad_verts[quad_next[edge_idx]];

                    if (0.0f < ny) {
                        f32 lhs = (v_next->x - v_cur->x) * (pz - v_cur->z);
                        f32 rhs = (v_next->z - v_cur->z) * (px - v_cur->x);
                        if (lhs < rhs) {
                            outside = 1;
                            break;
                        }
                    }
                    if (ny < 0.0f) {
                        f32 lhs = (v_next->z - v_cur->z) * (px - v_cur->x);
                        f32 rhs = (v_next->x - v_cur->x) * (pz - v_cur->z);
                        if (lhs < rhs) {
                            outside = 1;
                            break;
                        }
                    }
                }

                if (outside == 0) {
                    EgFieldW8Vec4 *v0 = quad_verts[0];
                    f32 surface_y = (normal->x * (v0->x - px) + normal->z * (v0->z - pz) + ny * v0->y) / ny + actor->pos.y;
                    u32 slot = (u32)g_egfield_push_impulses.contact_count;

                    g_egfield_push_impulses.tag_flags[slot] = prim->flag_a;
                    g_egfield_push_impulses.hit_w[slot] = ny;
                    g_egfield_push_impulses.hit_y[slot] = surface_y;
                    g_egfield_push_impulses.hit_actors[slot] = actor;
                    g_egfield_push_impulses.contact_count = (u8)(slot + 1U);
                }
            }
        }

        prim++;
    }
}
