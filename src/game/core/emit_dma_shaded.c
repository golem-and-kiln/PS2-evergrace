#include "core/emit_dma_shaded.h"

static u32 *egcore_w16_begin_untex_prim(u32 nloop, u32 prim_word) {
    u32 *cur = g_egcore_gif_cursor;

    cur[0] = nloop;
    cur[1] = prim_word;
    cur[2] = EGCORE_W16_GIF_REGS_RGBAQ_XYZ2;
    cur[3] = 0U;

    cur += 4;
    g_egcore_gif_cursor = cur;
    return cur;
}

static u32 *egcore_w16_begin_tex0_prim(u64 tex0_val, u32 nloop, u32 prim_word) {
    u32 *cur = g_egcore_gif_cursor;

    cur[0] = 1U;
    cur[1] = 0x10000000U;
    cur[2] = 0xEU;
    cur[3] = 0U;
    egcore_w16_write_u64_words(&cur[4], tex0_val);
    egcore_w16_write_u64_words(&cur[6], 6ULL);

    cur[8] = nloop;
    cur[9] = prim_word;
    cur[10] = EGCORE_W16_GIF_REGS_ST_RGBAQ_XYZ2;
    cur[11] = 0U;

    cur += 12;
    g_egcore_gif_cursor = cur;
    return cur;
}

static void egcore_w16_write_rgb(u32 *dst, s32 color) {
    if (color < 0x100) {
        dst[0] = (u32)color;
        dst[1] = (u32)color;
        dst[2] = (u32)color;
    } else {
        dst[0] = (u32)color >> 16;
        dst[1] = ((u32)color >> 8) & 0xFFU;
        dst[2] = (u32)color & 0xFFU;
    }
}

static u32 *egcore_w16_write_untex_vertex(
    u32 *cur,
    s32 color,
    s32 alpha,
    s32 x,
    s32 y,
    s32 z_val) {
    egcore_w16_write_rgb(&cur[0], color);
    cur[3] = (u32)alpha;

    cur[4] = (u32)(x + EGCORE_W16_SCREEN_X_BASE) << 4;
    cur[5] = (u32)(y + EGCORE_W16_SCREEN_Y_BASE) << 3;
    cur[6] = (u32)z_val;
    cur[7] = 0U;

    cur += 8;
    g_egcore_gif_cursor = cur;
    return cur;
}

static u32 *egcore_w16_write_tex_vertex(
    u32 *cur,
    f32 s,
    f32 t,
    s32 color,
    s32 alpha,
    s32 x,
    s32 y,
    s32 z_val) {
    cur[0] = egcore_w16_f32_to_bits(s);
    cur[1] = egcore_w16_f32_to_bits(t);
    cur[2] = egcore_w16_f32_to_bits(1.0f);
    cur[3] = 0U;

    egcore_w16_write_rgb(&cur[4], color);
    cur[7] = (u32)alpha;

    cur[8] = (u32)(x + EGCORE_W16_SCREEN_X_BASE) << 4;
    cur[9] = (u32)(y + EGCORE_W16_SCREEN_Y_BASE) << 3;
    cur[10] = (u32)z_val;
    cur[11] = 0U;

    cur += 12;
    g_egcore_gif_cursor = cur;
    return cur;
}

void EgCore_EmitDmaShadedAlphaQuad(
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 alpha0,
    s32 alpha1,
    s32 alpha2,
    s32 alpha3,
    s32 color,
    s32 z_val) {
    s32 xs[4];
    s32 ys[4];
    s32 alphas[4];
    u32 *cur = egcore_w16_begin_untex_prim(4U, EGCORE_W16_GIF_PRIM_QUAD);
    s32 idx;

    xs[0] = x0;
    xs[1] = x1;
    xs[2] = x2;
    xs[3] = x3;
    ys[0] = y0;
    ys[1] = y1;
    ys[2] = y2;
    ys[3] = y3;
    alphas[0] = alpha0;
    alphas[1] = alpha1;
    alphas[2] = alpha2;
    alphas[3] = alpha3;

    for (idx = 0; idx < 4; idx++) {
        cur = egcore_w16_write_untex_vertex(
            cur,
            color,
            alphas[idx],
            xs[idx],
            ys[idx],
            z_val);
    }
}

void EgCore_EmitDmaShadedColorRect(
    s32 x,
    s32 y,
    s32 w,
    s32 h,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 c3,
    s32 z_val) {
    s32 colors[4];
    u32 prim_word = ((u32)alpha == 0x10000000U)
        ? EGCORE_W16_GIF_PRIM_RECT
        : EGCORE_W16_GIF_PRIM_RECT_ALT;
    u32 *cur = egcore_w16_begin_untex_prim(4U, prim_word);
    s32 idx;

    colors[0] = c0;
    colors[1] = c1;
    colors[2] = c2;
    colors[3] = c3;

    for (idx = 0; idx < 4; idx++) {
        s32 col = idx / 2;
        s32 row = idx & 1;

        cur = egcore_w16_write_untex_vertex(
            cur,
            colors[idx],
            alpha,
            x + col * w,
            y + row * h,
            z_val);
    }
}

void EgCore_EmitDmaTexSpriteBounds(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x0,
    s32 x1,
    s32 y0,
    s32 y1,
    s32 alpha,
    s32 color,
    s32 z_val) {
    u32 prim_word = (alpha == EGCORE_W16_ALPHA_OPAQUE)
        ? EGCORE_W16_GIF_PRIM_SPRITE
        : EGCORE_W16_GIF_PRIM_SPRITE_ABE;
    u32 *cur = egcore_w16_begin_tex0_prim(*tex0_data, 2U, prim_word);
    s32 idx;

    for (idx = 0; idx < 2; idx++) {
        f32 s = (idx == 0) ? box->u0 : box->u1;
        f32 t = (idx == 0) ? box->v0 : box->v1;
        s32 vx = (idx == 0) ? x0 : x1;
        s32 vy = (idx == 0) ? y0 : y1;

        cur = egcore_w16_write_tex_vertex(cur, s, t, color, alpha, vx, vy, z_val);
    }
}

void EgCore_EmitDmaShadedTexAlphaQuad(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 alpha0,
    s32 alpha1,
    s32 alpha2,
    s32 alpha3,
    s32 color,
    s32 z_val) {
    s32 xs[4];
    s32 ys[4];
    s32 alphas[4];
    u32 *cur = egcore_w16_begin_tex0_prim(
        *tex0_data,
        4U,
        EGCORE_W16_GIF_PRIM_TEX_STRIP_ABE);
    s32 idx;

    xs[0] = x0;
    xs[1] = x1;
    xs[2] = x2;
    xs[3] = x3;
    ys[0] = y0;
    ys[1] = y1;
    ys[2] = y2;
    ys[3] = y3;
    alphas[0] = alpha0;
    alphas[1] = alpha1;
    alphas[2] = alpha2;
    alphas[3] = alpha3;

    for (idx = 0; idx < 4; idx++) {
        s32 col = idx / 2;
        s32 row = idx & 1;
        f32 s = (col == 0) ? box->u0 : box->u1;
        f32 t = (row == 0) ? box->v0 : box->v1;

        cur = egcore_w16_write_tex_vertex(
            cur,
            s,
            t,
            color,
            alphas[idx],
            xs[idx],
            ys[idx],
            z_val);
    }
}

void EgCore_EmitDmaShadedTexRect(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 c3,
    s32 z_val) {
    s32 colors[4];
    u32 prim_word = (alpha == EGCORE_W16_ALPHA_OPAQUE)
        ? EGCORE_W16_GIF_PRIM_TEX_STRIP
        : EGCORE_W16_GIF_PRIM_TEX_STRIP_ABE;
    u32 *cur = egcore_w16_begin_tex0_prim(*tex0_data, 4U, prim_word);
    s32 width = (s32)box->width;
    s32 height = (s32)box->height;
    s32 idx;

    colors[0] = c0;
    colors[1] = c1;
    colors[2] = c2;
    colors[3] = c3;

    for (idx = 0; idx < 4; idx++) {
        s32 col = idx / 2;
        s32 row = idx & 1;
        f32 s = (col == 0) ? box->u0 : box->u1;
        f32 t = (row == 0) ? box->v0 : box->v1;

        cur = egcore_w16_write_tex_vertex(
            cur,
            s,
            t,
            colors[idx],
            alpha,
            x + col * width,
            y + row * height,
            z_val);
    }
}

void EgCore_EmitDmaShadedTriangle(
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 z_val) {
    s32 xs[3];
    s32 ys[3];
    s32 colors[3];
    u32 prim_word = (alpha == EGCORE_W16_ALPHA_OPAQUE)
        ? EGCORE_W16_GIF_PRIM_TRI
        : EGCORE_W16_GIF_PRIM_TRI_ABE;
    u32 *cur = egcore_w16_begin_untex_prim(3U, prim_word);
    s32 idx;

    xs[0] = x0;
    xs[1] = x1;
    xs[2] = x2;
    ys[0] = y0;
    ys[1] = y1;
    ys[2] = y2;
    colors[0] = c0;
    colors[1] = c1;
    colors[2] = c2;

    for (idx = 0; idx < 3; idx++) {
        cur = egcore_w16_write_untex_vertex(
            cur,
            colors[idx],
            alpha,
            xs[idx],
            ys[idx],
            z_val);
    }
}

s32 EgField_CancelActiveEntityAction(EgCoreW16Entity *entity, s32 mode) {
    EgCoreW16AnimWork *anim_work = entity->anim_work;
    EgCoreW16AnimCtrl *anim_ctrl;
    EgCoreW16AnimClip *clips;
    EgCoreW16AnimClip *clip;
    EgCoreW16BoneNode *bones;
    EgCoreW16TrackDesc *track_desc;
    EgCoreW16RootMotion *root_motion;
    u32 target_frame;
    u32 cur_frame;
    u32 clip_count;
    u32 bone_count;
    u32 clip_idx;
    u32 bone_idx;
    f32 cur_time;
    f32 new_time;
    /* Guard against a mode 2/3 bone executing before any mode 0 bone initializes $f20. */
    f32 hermite_t = 0.0f;
    s32 ret_val = 0;

    if (anim_work == NULL) {
        return 1;
    }

    if ((entity->rig->flags & 1U) == 0U) {
        return 1;
    }

    if (anim_work->anim_id == 0x7FU) {
        if (ActorModel_HasPartTag(entity, (s32)anim_work->prev_anim_id) == -1) {
            anim_work->prev_anim_id = entity->rig->anim_ctrl->clips[0].anim_id;
        }
        EgCore_SelectModelAnimClip(entity, (s32)anim_work->prev_anim_id);
    }

    target_frame = (u32)anim_work->target_frame;
    cur_time = anim_work->cur_time;
    if ((f32)target_frame < cur_time && mode == 0) {
        return 1;
    }

    if (cur_time < 1.0f) {
        anim_work->cur_frame = 0U;
    }

    cur_frame = (u32)anim_work->cur_frame;
    new_time = cur_time + anim_work->step_speed;
    anim_work->cur_time = new_time;
    if ((f32)(cur_frame + 1U) <= new_time) {
        anim_work->cur_frame = (u16)(cur_frame + 1U);
    } else {
        anim_work->cur_frame = (u16)cur_frame;
    }
    if (new_time < 1.0f) {
        anim_work->cur_frame = 1U;
    }

    if ((f32)target_frame < anim_work->cur_time) {
        if (mode == 0) {
            return 1;
        }
        ret_val = 1;
        EgCore_UpdateModelMatrixAndQuad(entity);
    }

    anim_ctrl = entity->rig->anim_ctrl;
    clip_count = (u32)anim_ctrl->clip_count;
    bone_count = (u32)anim_ctrl->bone_count;
    clips = anim_ctrl->clips;
    for (clip_idx = 0U; clip_idx < clip_count; clip_idx++) {
        if (clips[clip_idx].anim_id == anim_work->anim_id) {
            break;
        }
    }

    if (clip_idx == clip_count) {
        return 1;
    }

    clip = &clips[clip_idx];
    if (mode == 2 && anim_work->cur_frame >= anim_work->loop_frame) {
        ret_val = 1;
    }

    bones = anim_work->bones;
    track_desc = clip->tracks;
    for (bone_idx = 0U; bone_idx < bone_count; bone_idx++, track_desc++) {
        EgCoreW16BoneNode *cur_bone = &bones[bone_idx];
        EgCoreW16BoneTail *tail = &cur_bone->tail;
        u64 flags = tail->link.flags_18;
        u32 keyframe_count;
        u32 key_idx;
        const EgCoreW16Keyframe *key0;
        const EgCoreW16Keyframe *key1;
        u32 bone_mode;

        if ((flags & (1ULL << 56)) != 0ULL) {
            continue;
        }

        keyframe_count = (u32)track_desc->keyframe_count;
        if (keyframe_count < 2U) {
            continue;
        }

        key_idx = (u32)tail->link.fields.key_idx;
        key0 = egcore_w16_keyframe_at(clip, track_desc->key_offset, key_idx);
        if ((u32)anim_work->cur_frame < (u32)key0->frame) {
            continue;
        }

        key1 = key0 + 1;
        if ((f32)key1->frame < anim_work->cur_time) {
            u32 next_idx = key_idx + 1U;

            if (next_idx == keyframe_count - 1U) {
                continue;
            }
            tail->link.fields.key_idx = (u8)next_idx;
            key0 = key1;
            key1 = key1 + 1;
            flags = tail->link.flags_18;
        }

        bone_mode = (u32)(flags >> 58) & 0xFFU;
        if (bone_mode == 0U) {
            if (key0->duration == 0U) {
                continue;
            }
            hermite_t = (anim_work->cur_time - (f32)key0->frame) / (f32)key0->duration;
            EgField_EvalHermiteVec4(
                &tail->rot,
                &key0->rot,
                &key1->rot,
                &key0->rot_out_tan,
                &key1->rot_in_tan,
                hermite_t);
            EgField_EvalHermiteVec4(
                &cur_bone->pos,
                &key0->pos,
                &key1->pos,
                &key0->pos_out_tan,
                &key1->pos_in_tan,
                hermite_t);
        } else if (bone_mode == 3U) {
            EgCoreW16Vec4 hermite_out;
            EgCoreW16Vec4 prev_rot;

            EgField_EvalHermiteVec4(
                &hermite_out,
                &key0->rot,
                &key1->rot,
                &key0->rot_out_tan,
                &key1->rot_in_tan,
                hermite_t);
            prev_rot = tail->rot;
            EgUtil_StepAngleVec3Linear(
                &hermite_out,
                &tail->rot,
                0.25f,
                g_egcore_w16_rot_step_min_a);
            tail->extra_angles = egcore_w16_vec_sub_xyz(prev_rot, tail->rot);
            tail->extra_angles.x = EgUtil_WrapAngle(tail->extra_angles.x);
            tail->extra_angles.y = EgUtil_WrapAngle(tail->extra_angles.y);
            tail->extra_angles.z = EgUtil_WrapAngle(tail->extra_angles.z);
        } else if (bone_mode == 2U) {
            EgCoreW16Vec4 hermite_out;
            EgCoreW16Vec4 prev_rot;

            EgField_EvalHermiteVec4(
                &hermite_out,
                &key0->rot,
                &key1->rot,
                &key0->rot_out_tan,
                &key1->rot_in_tan,
                hermite_t);
            prev_rot = tail->rot;
            EgUtil_StepAngleVec3Linear(
                &hermite_out,
                &tail->rot,
                0.25f,
                g_egcore_w16_rot_step_min_b);
            tail->extra_angles = egcore_w16_vec_sub_xyz(prev_rot, tail->rot);
            tail->rot = egcore_w16_vec_add_xyz(
                tail->rot,
                *egcore_w16_bone_delta_vec(tail->link.target_tail));
        }
    }

    root_motion = anim_work->root_motion;
    if (root_motion != NULL) {
        EgCoreW16BoneNode *root_bone = &anim_work->bones[entity->rig->anim_ctrl->root_bone];

        root_motion->delta = egcore_w16_vec_sub_xyz(root_bone->pos, root_motion->pos);
        root_motion->pos = root_bone->pos;
        root_bone->pos = root_motion->saved_pos;
    }

    return ret_val;
}
