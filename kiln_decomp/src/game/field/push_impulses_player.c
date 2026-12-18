#include "common.h"
#include "field/push_impulses_player.h"

static void EgField_MulMatrix4x4(EgFieldMatrix4 *dst, const EgFieldMatrix4 *lhs, const EgFieldMatrix4 *rhs) {
    EgFieldMatrix4 rhs_copy = *rhs;
    u32 col;
    u32 row;

    for (col = 0; col < 4U; col++) {
        for (row = 0; row < 4U; row++) {
            dst->cols[col][row] =
                (lhs->cols[0][row] * rhs_copy.cols[col][0]) +
                (lhs->cols[1][row] * rhs_copy.cols[col][1]) +
                (lhs->cols[2][row] * rhs_copy.cols[col][2]) +
                (lhs->cols[3][row] * rhs_copy.cols[col][3]);
        }
    }
}

void EgField_UpdateSkyMatrices(void) {
    g_egfield_env_matrices.rot_x = EgUtil_WrapAngle(g_egfield_env_matrices.rot_x);
    g_egfield_env_matrices.rot_y = EgUtil_WrapAngle(g_egfield_env_matrices.rot_y);
    g_egfield_env_matrices.rot_z = EgUtil_WrapAngle(g_egfield_env_matrices.rot_z);

    sceVu0RotMatrixZ(&g_egfield_env_matrices.mat_a, &g_egfield_identity_matrix, g_egfield_env_matrices.rot_z);
    sceVu0RotMatrixX(&g_egfield_env_matrices.mat_a, &g_egfield_env_matrices.mat_a, g_egfield_env_matrices.rot_x);
    sceVu0RotMatrixY(&g_egfield_env_matrices.mat_a, &g_egfield_env_matrices.mat_a, g_egfield_env_matrices.rot_y);

    sceVu0RotMatrixY(&g_egfield_env_matrices.mat_b, &g_egfield_identity_matrix, -g_egfield_env_matrices.rot_y);
    sceVu0RotMatrixX(&g_egfield_env_matrices.mat_b, &g_egfield_env_matrices.mat_b, -g_egfield_env_matrices.rot_x);
    sceVu0RotMatrixZ(&g_egfield_env_matrices.mat_b, &g_egfield_env_matrices.mat_b, -g_egfield_env_matrices.rot_z);

    sceVu0RotMatrixY(&g_egfield_env_matrices.mat_c, &g_egfield_identity_matrix, -g_egfield_env_matrices.rot_y);
    sceVu0RotMatrixX(&g_egfield_env_matrices.mat_c, &g_egfield_env_matrices.mat_c, -g_egfield_env_matrices.rot_x);
    sceVu0RotMatrixZ(&g_egfield_env_matrices.mat_c, &g_egfield_env_matrices.mat_c, -g_egfield_env_matrices.rot_z);

    EgField_MulMatrix4x4(&g_egfield_env_matrices.mat_b, &g_egfield_proj_basis_a, &g_egfield_env_matrices.mat_b);
    EgField_MulMatrix4x4(&g_egfield_env_matrices.mat_c, &g_egfield_proj_basis_b, &g_egfield_env_matrices.mat_c);
}

void EgField_ApplyPushImpulses(EgFieldMoveEntity *entity, s32 skip_facing_update) {
    f32 max_pos_x = 0.0f;
    f32 min_neg_x = 0.0f;
    f32 max_pos_z = 0.0f;
    f32 min_neg_z = 0.0f;
    f32 net_x;
    f32 net_z;
    s32 i;

    if (skip_facing_update == 0) {
        if (g_egfield_push_impulses.count == 0) {
            entity->turn_delta = g_egfield_zero_turn_a;
            return;
        }
    } else if (g_egfield_push_impulses.count == 0) {
        return;
    }

    for (i = 0; i < (s32)g_egfield_push_impulses.count; i++) {
        f32 angle = g_egfield_push_impulses.angles[i];
        f32 magnitude = g_egfield_push_impulses.magnitudes[i];

        g_egfield_push_impulses.disp_x[i] = magnitude * sinf(angle);
        g_egfield_push_impulses.disp_z[i] = -(magnitude * CRT__cosf(angle));
    }

    for (i = 0; i < (s32)g_egfield_push_impulses.count; i++) {
        f32 dx = g_egfield_push_impulses.disp_x[i];
        f32 dz = g_egfield_push_impulses.disp_z[i];

        if (0.0f < dx) {
            if (max_pos_x < dx) {
                max_pos_x = dx;
            }
        } else if (dx < min_neg_x) {
            min_neg_x = dx;
        }

        if (0.0f < dz) {
            if (max_pos_z < dz) {
                max_pos_z = dz;
            }
        } else if (dz < min_neg_z) {
            min_neg_z = dz;
        }
    }

    net_x = max_pos_x + min_neg_x;
    net_z = max_pos_z + min_neg_z;
    entity->x += net_x;
    entity->z -= net_z;
    entity->prev_x += net_x;
    entity->prev_z -= net_z;

    if (skip_facing_update == 0) {
        f32 target_angle = atan2f(net_x, -net_z);

        entity->turn_delta = EgUtil_AngleSignedDiff(target_angle, entity->facing_angle + g_egfield_facing_offset_a);
    }
}

void EgField_ApplyPushImpulsesWithState(EgFieldMoveEntity *entity, EgFieldPushResult *result, s32 skip_facing_update) {
    f32 max_pos_x = 0.0f;
    f32 min_neg_x = 0.0f;
    f32 max_pos_z = 0.0f;
    f32 min_neg_z = 0.0f;
    f32 net_x;
    f32 net_z;
    s32 i;

    if (skip_facing_update == 0) {
        result->hit_type = 0;
        if (g_egfield_push_impulses.count == 0) {
            result->turn_delta = g_egfield_zero_turn_b;
            return;
        }
    } else if (g_egfield_push_impulses.count == 0) {
        return;
    }

    for (i = 0; i < (s32)g_egfield_push_impulses.count; i++) {
        f32 angle = g_egfield_push_impulses.angles[i];
        f32 magnitude = g_egfield_push_impulses.magnitudes[i];

        g_egfield_push_impulses.disp_x[i] = magnitude * sinf(angle);
        g_egfield_push_impulses.disp_z[i] = -(magnitude * CRT__cosf(angle));
        if (result->hit_type != 0xFF) {
            result->hit_type = g_egfield_push_impulses.hit_flags[i];
        }
    }

    for (i = 0; i < (s32)g_egfield_push_impulses.count; i++) {
        f32 dx = g_egfield_push_impulses.disp_x[i];
        f32 dz = g_egfield_push_impulses.disp_z[i];

        if (0.0f < dx) {
            if (max_pos_x < dx) {
                max_pos_x = dx;
            }
        } else if (dx < min_neg_x) {
            min_neg_x = dx;
        }

        if (0.0f < dz) {
            if (max_pos_z < dz) {
                max_pos_z = dz;
            }
        } else if (dz < min_neg_z) {
            min_neg_z = dz;
        }
    }

    net_x = max_pos_x + min_neg_x;
    net_z = max_pos_z + min_neg_z;
    entity->x += net_x;
    entity->z -= net_z;
    entity->prev_x += net_x;
    entity->prev_z -= net_z;

    if (skip_facing_update == 0) {
        f32 target_angle = atan2f(net_x, -net_z);

        result->turn_delta = EgUtil_AngleSignedDiff(target_angle, entity->facing_angle + g_egfield_facing_offset_b);
    }
}

void EgField_OpenEntityText(EgFieldDialogEntity *entity) {
    EgFieldDialogOverlay *dialog_state = (EgFieldDialogOverlay *)&g_egfield_player_status;
    const char *text;
    u32 glyph_count;
    s32 i;

    if (entity->dialog_mode == 2) {
        s32 text_index = (s32)entity->text_index;

        dialog_state->active_a = 1;
        dialog_state->target_entity = entity;
        if (text_index == -1) {
            text = entity->custom_text;
        } else {
            text = (const char *)entity->rig_part->text_bank->entries[text_index / 2];
        }
        glyph_count = (u32)(strlen(text) >> 1) & 0xFFU;
        dialog_state->count_a = (u8)glyph_count;
        if (glyph_count == 0U) {
            return;
        }
        dialog_state->count_a = 0;
        i = 0;
        while (*text != '\0') {
            dialog_state->count_a += 1;
            text = EgAnim_DecodeNextGlyph(text, &dialog_state->glyphs_a[i]);
            dialog_state->flags_a[i] = 0;
            i++;
        }
    } else if (entity->dialog_mode == 4) {
        dialog_state->active_b = 1;
        dialog_state->timer_b = 0x3C;
        text = entity->rig_part->text_bank->subtitle;
        glyph_count = (u32)(strlen(text) >> 1) & 0xFFU;
        dialog_state->count_b = (u8)glyph_count;
        if (glyph_count == 0U) {
            return;
        }
        dialog_state->count_b = 0;
        i = 0;
        while (*text != '\0') {
            dialog_state->count_b += 1;
            text = EgAnim_DecodeNextGlyph(text, &dialog_state->glyphs_b[i]);
            dialog_state->flags_b[i] = 0;
            i++;
        }
    }
}

void EgField_FollowMovingPlatform(void) {
    EgFieldMoveEntity *player = (EgFieldMoveEntity *)&g_egfield_spawn_pos;
    EgFieldPlatformBody *platform = player->platform_body;
    f32 delta_y;

    if (platform == NULL || platform->state_141 != 2) {
        return;
    }
    if ((platform->flags_1f0 & 0xC00000000ULL) != 0x400000000ULL) {
        return;
    }

    player->x += platform->x - player->platform_prev_x;
    player->z += platform->z - player->platform_prev_z;

    if (platform->facing_angle != player->platform_prev_yaw) {
        EgFieldMatrix4 rot_matrix;
        f32 yaw_delta = EgUtil_AngleSignedDiff(platform->facing_angle, player->platform_prev_yaw);
        f32 rel_x;
        f32 rel_z;
        f32 rotated_x;
        f32 rotated_z;

        player->facing_angle = EgUtil_WrapAngle(player->facing_angle + yaw_delta);
        g_egfield_player_status.heading_base = EgUtil_WrapAngle(g_egfield_player_status.heading_base + yaw_delta);
        g_egfield_player_status.heading_offset = EgUtil_WrapAngle(g_egfield_player_status.heading_offset + yaw_delta);

        sceVu0RotMatrixY(&rot_matrix, &g_egfield_identity_matrix, yaw_delta);
        rel_x = player->prev_x - platform->x;
        rel_z = player->prev_z - platform->z;
        rotated_x = (rot_matrix.cols[0][0] * rel_x) + (rot_matrix.cols[2][0] * rel_z);
        rotated_z = (rot_matrix.cols[0][2] * rel_x) + (rot_matrix.cols[2][2] * rel_z);
        player->x += rotated_x - rel_x;
        player->z += rotated_z - rel_z;
    }

    if (player->y == player->ground_y) {
        delta_y = platform->y - player->platform_prev_y;
        if (delta_y < 0.0f) {
            player->y += delta_y;
        }
    }
}

void EgField_SnapPlayerToGround(s32 area_id) {
    EgFieldMoveEntity *player = (EgFieldMoveEntity *)&g_egfield_spawn_pos;
    EgFieldGroundStatusOverlay *status_overlay = (EgFieldGroundStatusOverlay *)&g_egfield_player_status;
    EgFieldPlatformBody *platform;
    f32 motion_dy;

    if (player->jump_clamp_flag != 0U) {
        if ((player->y - player->base_y) < player->min_y_offset) {
            player->y = player->min_y_offset + player->base_y;
        }
    }

    motion_dy = player->anim_ctrl->root_motion->dy;
    if (0.0f < motion_dy) {
        if (motion_dy > g_egfield_step_up_max) {
            if (player->ground_y < player->y) {
                player->y = player->ground_y;
            }
            status_overlay->fall_state = 0;
            return;
        }
    } else if (-motion_dy > g_egfield_step_down_max) {
        if (player->ground_y < player->y) {
            player->y = player->ground_y;
        }
        status_overlay->fall_state = 0;
        return;
    }

    platform = player->platform_body;
    if (platform != NULL &&
        platform == player->prev_platform &&
        platform->state_141 == 2 &&
        (platform->flags_1f0 & 0xC00000000ULL) == 0x400000000ULL &&
        (player->ground_y - 30.0f) <= player->y) {
        player->y = player->ground_y;
        status_overlay->fall_state = 0;
    }

    if (status_overlay->fall_state == 0) {
        return;
    }

    if (g_egfield_spawn_slots_b[area_id] == 0) {
        f32 delta_x = player->x - player->prev_x;
        f32 delta_z = player->z - player->prev_z;
        f32 horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z)) * g_egfield_fall_slope_scale;
        f32 drop_height = player->ground_y - player->y;

        if (horiz_dist < 200.0f) {
            if (200.0f < drop_height) {
                status_overlay->fall_lock = 1;
                status_overlay->move_mode = 3;
                status_overlay->fall_state = 0;
                status_overlay->fall_substate = 0;
                status_overlay->fall_timer = 0;
                return;
            }
        } else if (horiz_dist < drop_height) {
            status_overlay->fall_lock = 1;
            status_overlay->move_mode = 3;
            status_overlay->fall_state = 0;
            status_overlay->fall_substate = 0;
            status_overlay->fall_timer = 0;
            return;
        }
    }

    if (status_overlay->fall_state == 1) {
        status_overlay->fall_state = 0;
        player->y = player->ground_y;
    } else if (status_overlay->fall_state == 2) {
        EgWorld_LerpStepFloatTowards(&player->y, player->ground_y, 0.5f, 10.0f);
        status_overlay->fall_state = 0;
    }
}

s32 EgField_AllocTrackLink(EgFieldModelRig *model_rig, s32 target_id) {
    EgFieldTrackChain *chain = (EgFieldTrackChain *)model_rig->track_stream;
    s32 saved_value = -1;
    s32 link_value = -1;
    s32 old_count;
    s32 base_offset;
    EgFieldTrackLink *new_link;
    s32 i;

    if (chain == NULL) {
        return -1;
    }

    old_count = (s32)chain->node_count;
    for (i = 0; i < (s32)chain->node_count; i++) {
        EgFieldTrackLink *entry = &chain->links[i];

        if ((s32)entry->node_id == target_id) {
            saved_value = entry->saved_value;
            link_value = target_id;
            entry->saved_value = old_count;
            entry->node_id = (u16)old_count;
        }
        if (entry->link_value == target_id) {
            s32 next_idx = entry->next_index;

            entry->link_value = old_count;
            while (next_idx != -1) {
                chain->links[next_idx].link_value = old_count;
                next_idx = chain->links[next_idx].next_index;
            }
        }
    }

    base_offset = (s32)(*chain->base_info);
    new_link = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10);
    g_egcore_draw_slice_cursor = new_link;
    chain = (EgFieldTrackChain *)model_rig->track_stream;
    chain->link_ptrs[old_count - base_offset] = new_link;
    Memory_ZeroWords((u8 *)new_link + 0x10, 4);
    g_egcore_draw_slice_cursor = (u8 *)new_link + 0x10;

    new_link->flag = 0xFF;
    new_link->node_id = (u16)target_id;
    new_link->next_index = -1;
    new_link->link_value = link_value;
    new_link->saved_value = saved_value;
    chain->node_count += 1;
    return old_count;
}

void EgField_RenderPlayerParts(void) {
    EgFieldMoveEntity *player = (EgFieldMoveEntity *)&g_egfield_spawn_pos;
    s32 i;

    for (i = 0; i < 11; i++) {
        EgFieldRigPart *rig_part;

        if (i == 5) {
            continue;
        }
        if (i == 9) {
            rig_part = player->rig_part;
        } else {
            rig_part = g_egfield_equip_slots[i].rig_part;
        }
        if (rig_part != NULL && rig_part->mesh_part != NULL) {
            player->rig_part = &g_egfield_player_rigs[i];
            EgCombat_DispatchUnitEvent(player, player->anim_ctrl->anim_id, player->anim_ctrl->current_frame,
                                  player->equip_slots[i]);
        }
    }
    player->rig_part = &g_egfield_player_rigs[9];
}
