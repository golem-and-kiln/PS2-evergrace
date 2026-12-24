#include "common.h"
#include "field/setup_spawn_slots.h"

void EgField_ScaleMeshToScratchpad(SetupSpawnSlotsEgFieldMeshHost *mesh_host, const SetupSpawnSlotsEgFieldVec4 *scale) {
    EgFieldScaledMesh *scaled_mesh = mesh_host->scaled_mesh;
    SetupSpawnSlotsEgFieldVec4 *src_vecs = (SetupSpawnSlotsEgFieldVec4 *)((u8 *)scaled_mesh + ((u32)scaled_mesh->vec_offset_words << 2));
    SetupSpawnSlotsEgFieldVec4 *dst_vecs;
    u32 vec_count;
    u32 i;

    if (scale->x == 1.0f && scale->y == 1.0f && scale->z == 1.0f) {
        g_egfield_active_vertex_ptr = src_vecs;
        return;
    }
    dst_vecs = EG_FIELD_SCRATCHPAD_VECS;
    g_egfield_active_vertex_ptr = dst_vecs;
    vec_count = scaled_mesh->vec_count;
    for (i = 0; i < vec_count; i++) {
        dst_vecs[i].x = src_vecs[i].x * scale->x;
        dst_vecs[i].y = src_vecs[i].y * scale->y;
        dst_vecs[i].z = src_vecs[i].z * scale->z;
        dst_vecs[i].w = src_vecs[i].w;
    }
}

void EgField_UpdateFallDamage(void) {
    EgFieldActorEntity *player;
    f32 curr_y;
    f32 delta_y;
    f32 fall_scale;
    f32 factor;

    if (g_egfield_player_status.fall_lock != 0) {
        return;
    }
    player = (EgFieldActorEntity *)&g_egfield_spawn_pos;
    curr_y = player->y;
    delta_y = curr_y - g_egfield_player_status.prev_y;
    g_egfield_player_status.prev_y = curr_y;
    fall_scale = (player->ground_flag != 0U) ? player->fall_scale : -1.0f;
    if (delta_y >= 0.0f) {
        g_egfield_player_status.fall_state = 1;
        return;
    }
    if (delta_y < -2000.0f) {
        factor = fall_scale + 1.0f;
        g_egfield_player_status.stat_a -= (g_egfield_player_status.stat_a * factor) * 3.0f;
        g_egfield_player_status.stat_b -= (g_egfield_player_status.stat_b * factor) * 3.0f;
        if (g_egfield_player_status.stat_a < 0.0f) {
            g_egfield_player_status.stat_a = 0.0f;
        }
        if (g_egfield_player_status.stat_b < 0.0f) {
            g_egfield_player_status.stat_b = 0.0f;
        }
    }
    g_egfield_player_status.fall_state = 2;
}

void EgField_ApplyRootMotion(EgFieldActorEntity *actor) {
    EgFieldRootAnimCtrl *anim_ctrl;
    EgFieldRootMotion *motion;
    f32 angle;
    f32 sin_angle;
    f32 cos_angle;

    if (actor == (EgFieldActorEntity *)&g_egfield_spawn_pos) {
        if (g_egfield_player_status.move_mode == 13) {
            return;
        }
        angle = EgUtil_WrapAngle(
            (actor->facing_angle - g_egfield_player_status.heading_base) +
            g_egfield_player_status.heading_offset);
    } else {
        angle = EgUtil_WrapAngle(actor->facing_angle);
    }
    anim_ctrl = actor->anim_ctrl;
    if ((s32)actor->cached_anim_id == (s32)anim_ctrl->anim_id &&
        (s32)actor->cached_anim_frame == (s32)anim_ctrl->current_frame) {
        actor->cached_anim_id = (s16)anim_ctrl->anim_id;
        actor->cached_anim_frame = (s16)anim_ctrl->current_frame;
        return;
    }
    motion = anim_ctrl->root_motion;
    sin_angle = sinf(angle);
    cos_angle = CRT__cosf(angle);
    actor->x -= (motion->dz * sin_angle) - (motion->dx * cos_angle);
    actor->y += motion->dy;
    actor->z -= (motion->dz * cos_angle) - (motion->dx * sin_angle);
    actor->cached_anim_id = (s16)anim_ctrl->anim_id;
    actor->cached_anim_frame = (s16)anim_ctrl->current_frame;
}

s32 EgField_CheckGaugeThreshold(EgFieldGaugeTarget *target, f32 next_value, f32 delta_limit) {
    f32 old_value = target->curr_value;
    s32 in_warning_band = 0;

    if (next_value < old_value) {
        if ((old_value - delta_limit) <= next_value) {
            if ((((u32)(rand() & 0xFFFF) * 60U) >> 16) == 0U) {
                target->curr_value = next_value;
                EgRender_DispatchEffectSlot(0, g_egfield_gauge_cfg.msg_low, 0xFB,
                                         &g_egfield_gauge_cfg.param_low, target);
                target->curr_value = old_value;
            }
            in_warning_band = 1;
        }
        old_value = target->curr_value;
    }
    if (next_value < old_value && target->max_value <= next_value) {
        target->curr_value = next_value;
        if ((target->max_value - 100.0f) <= next_value) {
            EgRender_DispatchEffectSlot(0, g_egfield_gauge_cfg.msg_full, 0xFB,
                                     &g_egfield_gauge_cfg.param_full, target);
        } else {
            EgRender_DispatchEffectSlot(0, g_egfield_gauge_cfg.msg_low, 0xFB,
                                     &g_egfield_gauge_cfg.param_low, target);
        }
        target->curr_value = old_value;
    }
    return in_warning_band;
}

void EgField_ResetStageVisualState(void) {
    s32 pair_offset;

    Memory_ZeroWords((u8 *)&g_egfield_stage_work_a, 0x2C);
    Memory_ZeroWords((u8 *)&g_egfield_stage_work_b, 0x1C);
    pair_offset = (s32)((g_egcore_party_status & 1U) * 3U);
    g_egfield_clip_distances[0] = 2000.0f;
    g_egfield_clip_distances[1] = g_egfield_clip_dist_far_a;
    g_egfield_clip_distances[2] = g_egfield_clip_dist_far_b;
    g_egfield_clip_distances[3] = g_egfield_clip_dist_far_c;
    g_egfield_clip_distances[4] = 4000.0f;
    g_egfield_clip_distances[5] = g_egfield_clip_dist_far_d;
    g_egfield_render_settings.fog_scale = g_egfield_fog_scale_table[g_egfield_draw_dist_index];
    g_egfield_render_settings.draw_dist = g_egfield_clip_distances[g_egfield_draw_dist_index + pair_offset];
    g_egfield_stage_work_a.active_flag = 0;
    g_egfield_stage_work_a.slot_a = 0;
    g_egfield_stage_work_a.slot_b = 0;
    g_egfield_stage_work_a.slot_c = 0;
    g_egfield_render_settings.mode_flags = 0;
    EgField_UpdateCameraAndSky(1);
    g_egfield_stage_work_b.state_a = 0;
    g_egfield_stage_work_b.value_b = 0;
    g_egfield_stage_work_b.state_b = 0;
    g_egfield_stage_work_b.value_a = 0;
}

void EgField_SetupSpawnSlotsC(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_c, 10);
    g_egfield_spawn_slots_c[10] = 1;
    g_egfield_spawn_slots_c[0] = 1;
    g_egfield_spawn_slots_c[14] = 1;
    g_egfield_spawn_slots_c[15] = 1;
    g_egfield_spawn_slots_c[1] = 1;
}

void EgField_SetupSpawnSlotsD(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_d, 10);
    g_egfield_spawn_slots_d[15] = 1;
    g_egfield_spawn_slots_d[0] = 1;
    g_egfield_spawn_slots_d[1] = 1;
    g_egfield_spawn_slots_d[2] = 1;
    g_egfield_spawn_slots_d[14] = 1;
}

void EgField_SetupSpawnSlotsE(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_e, 10);
    g_egfield_spawn_slots_e[15] = 1;
    g_egfield_spawn_slots_e[0] = 1;
    g_egfield_spawn_slots_e[1] = 1;
    g_egfield_spawn_slots_e[2] = 1;
    g_egfield_spawn_slots_e[14] = 1;
}

void EgField_SetupSpawnSlotsF(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_f, 10);
    g_egfield_spawn_slots_f[13] = 1;
    g_egfield_spawn_slots_f[6] = 2;
    g_egfield_spawn_slots_f[11] = 3;
    g_egfield_spawn_slots_f[12] = 1;
    g_egfield_spawn_slots_f[9] = 2;
    g_egfield_spawn_slots_f[5] = 2;
}

void EgField_SetupSpawnSlotsG(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_g, 10);
    g_egfield_spawn_slots_g[15] = 1;
    g_egfield_spawn_slots_g[10] = 1;
    g_egfield_spawn_slots_g[3] = 1;
    g_egfield_spawn_slots_g[4] = 1;
    g_egfield_spawn_slots_g[11] = 1;
    g_egfield_spawn_slots_g[12] = 1;
    g_egfield_spawn_slots_g[17] = 1;
    g_egfield_spawn_slots_g[13] = 1;
    g_egfield_spawn_slots_g[14] = 1;
}

void EgField_SetupSpawnSlotsH(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_h, 10);
    g_egfield_spawn_slots_h[13] = 2;
    g_egfield_spawn_slots_h[6] = 3;
    g_egfield_spawn_slots_h[1] = 3;
    g_egfield_spawn_slots_h[2] = 2;
    g_egfield_spawn_slots_h[11] = 2;
    g_egfield_spawn_slots_h[12] = 2;
    g_egfield_spawn_slots_h[9] = 3;
    g_egfield_spawn_slots_h[5] = 3;
}

void EgField_SetupSpawnSlotsI(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_i, 10);
    g_egfield_spawn_slots_i[15] = 1;
    g_egfield_spawn_slots_i[16] = 1;
    g_egfield_spawn_slots_i[4] = 1;
    g_egfield_spawn_slots_i[3] = 1;
    g_egfield_spawn_slots_i[11] = 1;
    g_egfield_spawn_slots_i[12] = 1;
    g_egfield_spawn_slots_i[17] = 1;
    g_egfield_spawn_slots_i[8] = 1;
    g_egfield_spawn_slots_i[13] = 1;
    g_egfield_spawn_slots_i[10] = 1;
    g_egfield_spawn_slots_i[14] = 1;
}
