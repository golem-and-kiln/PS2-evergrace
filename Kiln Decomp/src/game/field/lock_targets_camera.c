#include "field/lock_targets_camera.h"

static f32 eg_field_w9_abs_f32(f32 x) {
    return (x < 0.0f) ? -x : x;
}

static f32 eg_field_w9_dist2d_sq(f32 dx, f32 dz) {
    return dx * dx + dz * dz;
}

static f32 eg_field_w9_dist2d(f32 dx, f32 dz) {
    return sqrtf(dx * dx + dz * dz);
}

static void eg_field_w9_compute_grid_bounds(f32 pos_x, f32 pos_z, f32 radius, s32 *x_min_out, s32 *x_max_out, s32 *z_min_out, s32 *z_max_out) {
    f32 shifted_x = pos_x + 256000.0f;
    s32 cells_x = (s32)(shifted_x / 16000.0f);
    f32 mod_x = shifted_x - (f32)cells_x * 16000.0f;
    f32 shifted_z;
    s32 cells_z;
    f32 mod_z;
    f32 edge_dist_x;
    f32 edge_dist_z;
    s32 expand_x;
    s32 expand_z;
    s32 base_x;
    s32 base_z;

    if (shifted_x < 0.0f) {
        mod_x += 16000.0f;
    }

    shifted_z = pos_z + 256000.0f;
    cells_z = (s32)(shifted_z / 16000.0f);
    mod_z = shifted_z - (f32)cells_z * 16000.0f;
    if (shifted_z < 0.0f) {
        mod_z += 16000.0f;
    }

    edge_dist_x = (mod_x < 8000.0f) ? mod_x : (16000.0f - mod_x);
    edge_dist_z = (mod_z < 8000.0f) ? mod_z : (16000.0f - mod_z);

    expand_x = (radius < edge_dist_x) ? 0 : 1;
    expand_z = (radius < edge_dist_z) ? 0 : 1;

    base_x = (s32)(pos_x / 16000.0f) + 15;
    if (mod_x < 8000.0f) {
        base_x -= expand_x;
    }
    base_x += (0.0f <= pos_x) ? 1 : 0;

    base_z = (s32)(pos_z / 16000.0f) + 15;
    if (mod_z < 8000.0f) {
        base_z -= expand_z;
    }
    base_z += (0.0f <= pos_z) ? 1 : 0;

    *x_min_out = base_x;
    *x_max_out = base_x + expand_x;
    *z_min_out = base_z;
    *z_max_out = base_z + expand_z;
}

static s32 eg_field_w9_calc_step_count(const EgFieldW9Vec4 *pos, const EgFieldW9Vec4 *prev_pos, f32 step_size, EgFieldW9Vec4 *delta_out) {
    EgFieldW9Vec4 delta = eg_field_w9_vec_sub_xyz(*pos, *prev_pos);
    EgFieldW9Vec4 delta_sq = eg_field_w9_vec_mul_xyz(delta, delta);
    f32 total_dist = sqrtf(delta_sq.x + delta_sq.y + delta_sq.z);
    s32 div_count = (s32)(total_dist / step_size);
    f32 rem = total_dist - (f32)div_count * step_size;
    s32 step_count;

    *delta_out = delta;
    if (total_dist < 0.0f) {
        rem += step_size;
    }
    step_count = div_count + ((rem == 0.0f) ? 0 : 1);
    if (step_count == 0) {
        step_count = 1;
    }
    return step_count;
}

static void eg_field_w9_push_contact_from_delta(const EgFieldW9Vec4 *actor_pos, const EgFieldW9Vec4 *other_pos, f32 push_radius, f32 dist) {
    u8 idx = g_egfield_push_impulses.count;
    EgFieldW9Vec4 diff = eg_field_w9_vec_sub_xyz(*actor_pos, *other_pos);

    g_egfield_push_impulses.magnitudes[idx] = push_radius - dist;
    g_egfield_push_impulses.angles[idx] = atan2f(diff.x, diff.z);
    g_egfield_push_impulses.count = (u8)(idx + 1U);
}

static void eg_field_w9_push_wall_impulse(const EgFieldW9MoveEntity *actor, const EgFieldW9StaticNode *collider, const EgFieldW9Vec4 *local_hit, s32 use_inv_rot, const EgFieldW9Matrix4 *inv_rot, f32 dist) {
    EgFieldW9Vec4 world_hit = *local_hit;
    u8 idx = g_egfield_push_impulses.count;
    f32 dx;
    f32 dz;

    g_egfield_push_impulses.magnitudes[idx] = g_egfield_w9_wall_probe_radius_x - dist;
    if (use_inv_rot != 0) {
        world_hit = eg_field_w9_mat_mul_vec3(inv_rot, world_hit);
        FlushCache(0);
    }

    dx = actor->pos.x - (world_hit.x + collider->pos.x);
    dz = actor->pos.z - (world_hit.z + collider->pos.z);
    g_egfield_push_impulses.angles[idx] = atan2f(dx, dz);
    g_egfield_push_impulses.count = (u8)(idx + 1U);
}

static s32 eg_field_w9_test_face_inside(const EgFieldW9Vec4 *verts, const u8 *vert_idx, const s32 *next_idx, s32 edge_count, f32 pos_y, const EgFieldW9Vec4 *hit_pos, const EgFieldW9Vec4 *normal) {
    f32 nx_abs = eg_field_w9_abs_f32(normal->x);
    s32 i;

    if (nx_abs < eg_field_w9_abs_f32(normal->z)) {
        for (i = edge_count - 1; i >= 0; i--) {
            const EgFieldW9Vec4 *v_curr = &verts[vert_idx[i]];
            const EgFieldW9Vec4 *v_next = &verts[vert_idx[next_idx[i]]];
            f32 cross = (hit_pos->x - v_curr->x) * (v_next->y - v_curr->y) - (pos_y - v_curr->y) * (v_next->x - v_curr->x);
            if (0.0f < cross) {
                if (0.0f < normal->z) {
                    return 0;
                }
            } else if (cross < 0.0f) {
                if (normal->z < 0.0f) {
                    return 0;
                }
            }
        }
    } else {
        for (i = edge_count - 1; i >= 0; i--) {
            const EgFieldW9Vec4 *v_curr = &verts[vert_idx[i]];
            const EgFieldW9Vec4 *v_next = &verts[vert_idx[next_idx[i]]];
            f32 cross = (hit_pos->z - v_curr->z) * (v_next->y - v_curr->y) - (pos_y - v_curr->y) * (v_next->z - v_curr->z);
            if (0.0f < cross) {
                if (0.0f < normal->x) {
                    return 0;
                }
            } else if (cross < 0.0f) {
                if (normal->x < 0.0f) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

static s32 eg_field_w9_apply_wall_damage(EgFieldW9StaticNode *collider, s32 pass) {
    EgFieldW9Vec4 hit_pos;

    if (pass != 0) {
        return 1;
    }
    hit_pos = collider->pos;
    hit_pos.y += collider->rig->bounds->hit_y_offset * collider->scale.y;
    EgEquip_ApplyDamageAndEffects(eg_field_w9_static_to_equip_actor(collider), -1, eg_field_w9_vec4_to_equip_vec3(&hit_pos));
    return 1;
}

static s32 eg_field_w9_probe_wall_edges(EgFieldW9MoveEntity *actor, EgFieldW9StaticNode *collider, EgFieldW9Vec4 *rel_pos, const EgFieldW9Vec4 *verts, const u8 *vert_idx, const s32 *next_idx, s32 edge_count, const EgFieldW9Vec4 *normal, s32 use_inv_rot, const EgFieldW9Matrix4 *inv_rot, EgFieldW9Vec4 *hit_pos) {
    s32 i;

    for (i = edge_count - 1; i >= 0; i--) {
        const EgFieldW9Vec4 *v_curr = &verts[vert_idx[i]];
        const EgFieldW9Vec4 *v_next = &verts[vert_idx[next_idx[i]]];
        f32 y0 = v_curr->y;
        f32 y1 = v_next->y;
        f32 py = rel_pos->y;
        f32 ex;
        f32 ez;
        f32 dist_sq;

        if (y1 == y0) {
            continue;
        }
        if (py < y0) {
            if (py < y1) {
                continue;
            }
        } else if (y1 < py) {
            continue;
        }

        ex = ((v_next->x - v_curr->x) * (py - y0)) / (y1 - y0) + v_curr->x;
        ez = ((v_next->z - v_curr->z) * (py - y0)) / (y1 - y0) + v_curr->z;
        hit_pos->x = ex;
        hit_pos->z = ez;
        dist_sq = eg_field_w9_dist2d_sq(rel_pos->x - ex, rel_pos->z - ez);
        if (g_egfield_w9_wall_probe_radius_sq < dist_sq) {
            continue;
        }
        if (g_egfield_push_impulses.count >= EGFIELD_W9_PUSH_CAP) {
            return 1;
        }
        eg_field_w9_push_wall_impulse(actor, collider, hit_pos, use_inv_rot, inv_rot, sqrtf(dist_sq));
        if (normal->y == 0.0f) {
            return 1;
        }
    }

    return 0;
}

static void eg_field_w9_update_sky_points(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        f32 c = CRT__cosf(g_egfield_env_matrices.cam_rot.y);
        f32 s;
        f32 x;
        f32 z;

        x = g_egfield_env_matrices.cam_pos.x + g_egfield_w9_sky_offsets[i].x * c;
        s = sinf(g_egfield_env_matrices.cam_rot.y);
        x += g_egfield_w9_sky_offsets[i].z * s;
        g_egfield_stage_work_a.sky_pts[i].x = x;

        s = sinf(g_egfield_env_matrices.cam_rot.y);
        z = g_egfield_env_matrices.cam_pos.z - g_egfield_w9_sky_offsets[i].x * s;
        c = CRT__cosf(g_egfield_env_matrices.cam_rot.y);
        g_egfield_stage_work_a.sky_pts[i].y = g_egfield_env_matrices.cam_pos.y;
        g_egfield_stage_work_a.sky_pts[i].z = z + g_egfield_w9_sky_offsets[i].z * c;
    }
}

static void eg_field_w9_apply_cam_orbit_offset(f32 dist, const EgFieldW9Vec4 *base_pos, const EgFieldW9Vec4 *offset) {
    f32 pitch = g_egfield_env_matrices.cam_rot.x;
    f32 yaw = g_egfield_env_matrices.cam_rot.y;
    f32 horiz = dist * CRT__cosf(pitch);
    f32 sy = sinf(yaw);
    f32 sp = sinf(pitch);
    f32 cy = CRT__cosf(yaw);
    f32 ox;
    f32 oz;

    g_egfield_env_matrices.cam_pos.x = base_pos->x - horiz * sy;
    g_egfield_env_matrices.cam_pos.y = base_pos->y + dist * sp;
    g_egfield_env_matrices.cam_pos.z = base_pos->z - horiz * cy;

    ox = g_egfield_env_matrices.cam_pos.x + offset->x * cy;
    ox += offset->z * sinf(yaw);
    g_egfield_env_matrices.cam_pos.x = ox;

    oz = g_egfield_env_matrices.cam_pos.z - offset->x * sinf(yaw);
    oz += offset->z * CRT__cosf(yaw);
    g_egfield_env_matrices.cam_pos.y += offset->y;
    g_egfield_env_matrices.cam_pos.z = oz;
}

static void eg_field_w9_probe_push_body(const EgFieldW9MoveEntity *actor, const EgFieldW9MoveEntity *body, f32 actor_y, f32 actor_bottom_y, f32 scale_factor, f32 base_radius) {
    EgFieldW9Vec4 diff_abs;
    f32 push_radius;
    f32 body_top;
    f32 body_bottom;
    f32 dist_xz;

    diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(body->pos, actor->pos));
    push_radius = (base_radius + body->radius_208) * scale_factor;
    if (push_radius < diff_abs.x || push_radius < diff_abs.z) {
        return;
    }

    body_top = body->pos.y;
    body_bottom = body_top - body->half_height_204;
    if (body->half_height_204 < 0.0f) {
        if (actor_y < body_top || body_bottom < actor_bottom_y) {
            return;
        }
    } else {
        if (actor_y < body_bottom || body_top < actor_bottom_y) {
            return;
        }
    }

    dist_xz = eg_field_w9_dist2d(diff_abs.x, diff_abs.z);
    if (dist_xz < push_radius && g_egfield_push_impulses.count < EGFIELD_W9_PUSH_CAP) {
        eg_field_w9_push_contact_from_delta(&actor->pos, &body->pos, push_radius, dist_xz);
    }
}

void EgField_UpdateLockOnTargets(void) {
    f32 best_cam_diff = g_egfield_w9_target_sentinel_init;
    f32 best_yaw_diff = g_egfield_w9_target_best_dist_init;
    f32 best_dist = g_egfield_w9_target_sentinel_init;
    f32 best_yaw = g_egfield_w9_target_sentinel_init;
    f32 best_pitch = 0.0f;
    f32 best_cam_pitch = 0.0f;
    EgFieldW9MoveEntity *best_target = NULL;
    EgFieldW9MoveEntity *best_cam_target = NULL;
    EgFieldW9MoveEntity *player = &g_egfield_spawn_pos;
    f32 cmp_sentinel;
    s32 i;

    g_egfield_player_status.cam_target_100 = NULL;
    g_egfield_player_status.lock_flag_e0 = 0U;
    g_egfield_player_status.lock_flag_e1 = 0U;
    g_egfield_player_status.cam_target_flag_e2 = 0U;
    g_egfield_player_status.target_f8 = NULL;
    g_egfield_player_status.target_fc = NULL;

    for (i = 0; i < EGFIELD_W9_STATIC_NODE_COUNT; i++) {
        EgFieldW9MoveEntity *node = eg_field_w9_static_as_entity(&g_egboot_static_nodes_220[i]);
        EgFieldW9ModelSpec *spec;
        EgFieldW9Vec4 diff;
        EgFieldW9Vec4 sq;
        f32 dy;
        f32 dist_xz;
        f32 pitch;
        f32 yaw;
        f32 cam_yaw_diff;
        f32 dist_xz_b;
        f32 max_dy;
        f32 yaw_diff;
        f32 yaw_limit;

        if (node->rig == NULL) {
            continue;
        }
        if ((node->state_140.flags_140 & 0xFFFF0000ULL) != 0ULL) {
            continue;
        }
        spec = &g_egcore_model_specs[node->model_spec_id];
        if (spec->kind_08 == 0xDU || spec->hp_64 <= 0) {
            continue;
        }
        if (node->skip_target_21a != 0U) {
            continue;
        }

        diff = eg_field_w9_vec_sub_xyz(node->pos, player->pos);
        dy = (node->pos.y - node->y_offset_20c) - (player->pos.y - player->y_offset_2b4);
        diff.y = dy;
        sq = eg_field_w9_vec_mul_xyz(diff, diff);

        dist_xz = sqrtf(sq.x + sq.z);
        pitch = atan2f(-dy, dist_xz);
        yaw = atan2f(diff.x, diff.z);

        dist_xz_b = sqrtf(sq.x + sq.z);
        if (dist_xz_b <= node->radius_208 + g_egfield_w9_target_detect_extra_a) {
            max_dy = node->half_height_204 + player->base_y_2a8;
            if (dy <= max_dy && -max_dy <= dy) {
                cam_yaw_diff = EgUtil_AngleAbsDiff(yaw, g_egmenu_fx_zero_vec.y);
                if (cam_yaw_diff < best_cam_diff) {
                    best_cam_diff = cam_yaw_diff;
                    best_cam_pitch = pitch;
                    best_cam_target = node;
                }
            }
        }

        if (node->rig->info->range_mode_134 == 0U) {
            f32 dist_chk = sqrtf(sq.x + sq.z);
            f32 cam_range = (f32)g_egfield_camera_ptr->info->target_range_4a;
            if (cam_range + node->radius_208 < dist_chk) {
                continue;
            }
            max_dy = node->half_height_204 + player->base_y_2a8;
        } else {
            f32 dist_chk = sqrtf(sq.x + sq.z);
            if (player->body_radius_2ac + node->radius_208 + 500.0f < dist_chk) {
                continue;
            }
            max_dy = node->half_height_204 + player->base_y_2a8;
        }

        if (max_dy < dy || dy < -max_dy) {
            continue;
        }

        yaw_diff = EgUtil_AngleAbsDiff(yaw, player->rot.y);
        if (node->rig->info->range_mode_134 == 0U) {
            yaw_limit = (f32)g_egfield_camera_ptr->info->target_fov_4e * g_egfield_w9_target_fov_scale;
        } else {
            yaw_limit = g_egfield_w9_target_fov_limit_b;
        }
        if (yaw_limit < yaw_diff) {
            continue;
        }
        if (best_yaw_diff <= yaw_diff) {
            continue;
        }
        best_yaw_diff = yaw_diff;
        if (dist_xz_b < best_dist) {
            best_pitch = pitch;
            best_yaw = yaw;
            best_dist = dist_xz_b;
            best_target = node;
        }
    }

    {
        EgFieldW9MoveEntity *root = &g_egboot_root_scene_node;
        if (root->rig != NULL && (root->state_140.flags_140 & 0xFFFF0000ULL) == 0ULL) {
            EgFieldW9Vec4 diff = eg_field_w9_vec_sub_xyz(root->pos, player->pos);
            f32 dy = (root->pos.y - root->y_offset_2b4) - (player->pos.y - player->y_offset_2b4);
            EgFieldW9Vec4 sq;
            f32 dist_xz;
            f32 pitch;
            f32 yaw;
            f32 dist_a;
            f32 dist_b;
            f32 max_dy;
            f32 cam_yaw_diff;
            f32 yaw_diff;

            diff.y = dy;
            sq = eg_field_w9_vec_mul_xyz(diff, diff);
            dist_xz = sqrtf(sq.x + sq.z);
            pitch = atan2f(-dy, dist_xz);
            yaw = atan2f(diff.x, diff.z);

            dist_a = sqrtf(sq.x + sq.z);
            if (dist_a <= root->body_radius_2ac + g_egfield_w9_target_detect_extra_b) {
                max_dy = root->base_y_2a8 + player->base_y_2a8;
                if (dy <= max_dy && -max_dy <= dy) {
                    cam_yaw_diff = EgUtil_AngleAbsDiff(yaw, g_egfield_env_matrices.cam_rot.y);
                    if (cam_yaw_diff < best_cam_diff) {
                        best_cam_diff = cam_yaw_diff;
                        best_cam_pitch = pitch;
                        best_cam_target = root;
                    }
                }
            }

            dist_b = sqrtf(sq.x + sq.z);
            if (dist_b <= player->body_radius_2ac + root->body_radius_2ac + 500.0f) {
                max_dy = root->base_y_2a8 + player->base_y_2a8;
                if (dy <= max_dy && -max_dy <= dy) {
                    yaw_diff = EgUtil_AngleAbsDiff(yaw, player->rot.y);
                    if (yaw_diff <= g_egfield_w9_target_root_fov_limit && yaw_diff < best_yaw_diff) {
                        best_yaw_diff = yaw_diff;
                        if (dist_b < best_dist) {
                            best_pitch = pitch;
                            best_yaw = yaw;
                            best_dist = dist_b;
                            best_target = root;
                        }
                    }
                }
            }
        }
    }

    cmp_sentinel = g_egfield_w9_target_sentinel_e4;
    if (best_yaw != cmp_sentinel) {
        g_egfield_player_status.target_pitch_e8 = best_pitch;
        g_egfield_player_status.target_yaw_ec = best_yaw;
        g_egfield_player_status.target_dist_e4 = best_dist;
        if (best_target->state_140.fields.mode_141 == 3U) {
            g_egfield_player_status.target_f8 = best_target;
            g_egfield_player_status.lock_flag_e0 = 1U;
        } else {
            g_egfield_player_status.target_fc = best_target;
            g_egfield_player_status.lock_flag_e1 = 1U;
        }
        cmp_sentinel = g_egfield_w9_target_sentinel_e8;
    }

    if (best_cam_diff != cmp_sentinel) {
        u8 cam_flag = (best_cam_target->state_140.fields.mode_141 == 3U) ? 1U : 2U;
        g_egfield_player_status.cam_target_100 = best_cam_target;
        g_egfield_player_status.cam_target_flag_e2 = cam_flag;
        g_egfield_player_status.cam_pitch_f0 = best_cam_pitch;
        g_egfield_player_status.cam_yaw_diff_f4 = best_cam_diff;
    }
}

void EgField_UpdateCameraAndSky(s32 reset_mode) {
    f32 stick_x = g_egfield_w9_pad_axis_18;
    f32 stick_y = g_egfield_w9_pad_axis_14;
    f32 stick_rx = g_egfield_w9_pad_axis_10;
    s32 cam_pad_active = ((u32)(g_egfield_pad_mode - 1U) < 2U) ? 1 : 0;
    s32 slot_12 = g_egworld_slot_value_12;
    s32 slot_13 = g_egworld_slot_value_13;

    if (g_egfield_stage_work_b.state_b != 0U) {
        EgField_UpdateCameraRig();
        EgField_UpdateSkyMatrices();
        eg_field_w9_update_sky_points();
        return;
    }

    if (reset_mode != 0) {
        f32 dist;

        g_egfield_env_matrices.prev_cam_pos = g_egfield_env_matrices.cam_pos;
        g_egfield_env_matrices.prev_cam_rot = g_egfield_env_matrices.cam_rot;
        g_egfield_stage_work_a.target_pos = g_egfield_spawn_pos.pos;
        g_egfield_stage_work_a.target_pos.y += -1600.0f;
        eg_field_w9_copy_quad_to_vec4(&g_egfield_stage_work_a.follow_target, &g_egcore_default_quad);
        g_egfield_stage_work_a.pos = g_egfield_stage_work_a.target_pos;
        g_egfield_stage_work_a.rot = g_egfield_stage_work_a.follow_target;
        g_egfield_stage_work_a.rot.x = 0.0f;
        g_egfield_stage_work_a.rot.y = g_egcore_hud_default_scale;

        dist = g_egfield_render_settings.draw_dist;
        g_egfield_stage_work_a.cam_dist_target = dist;
        g_egfield_stage_work_a.cam_dist_cur = dist;
        eg_field_w9_apply_cam_orbit_offset(dist, &g_egfield_stage_work_a.pos, &g_egfield_stage_work_a.follow_offset);
        EgField_UpdateSkyMatrices();
        eg_field_w9_update_sky_points();
        return;
    }

    if (g_egcore_overlay_locked == 0U) {
        u8 talk_mode = g_egfield_spawn_pos.talk_mode_1b3;
        s32 talk_active = 0;

        if (talk_mode == 1U || talk_mode == 3U) {
            talk_active = 1;
        } else {
            g_egfield_stage_work_a.active_flag = 0U;
        }

        if (talk_active != 0 && g_egfield_stage_work_a.active_flag != 1U) {
            f32 yaw = atan2f(g_egfield_spawn_pos.pos.x - g_egfield_spawn_pos.prev_pos.x,
                             g_egfield_spawn_pos.pos.z - g_egfield_spawn_pos.prev_pos.z);
            g_egfield_stage_work_a.active_flag = 1U;
            g_egfield_stage_work_a.talk_rot.x = g_egfield_w9_cam_talk_yaw_bias;
            g_egfield_stage_work_a.talk_rot.y = EgUtil_WrapAngle(yaw + g_egfield_w9_cam_talk_yaw_offset);
            g_egfield_stage_work_a.talk_rot.z = 0.0f;
            g_egfield_stage_work_a.talk_origin = g_egfield_spawn_pos.prev_pos;
            g_egfield_stage_work_a.height_offset = g_egfield_spawn_pos.pos.y - g_egfield_spawn_pos.base_y_2a8;
        }

        if (g_egfield_stage_work_a.active_flag == 0U && slot_13 == 1 && g_egfield_render_settings.mode_flags == 0U) {
            s32 next_idx = (g_egfield_draw_dist_index + 1) % 3;
            u32 party_idx = g_egcore_party_status.parity & 1U;
            g_egfield_draw_dist_index = next_idx;
            g_egfield_render_settings.fog_scale = g_egfield_fog_scale_table[next_idx];
            g_egfield_render_settings.draw_dist = g_egfield_clip_distances[party_idx * 3U + (u32)next_idx];
        }

        g_egfield_env_matrices.prev_cam_pos = g_egfield_env_matrices.cam_pos;
        g_egfield_env_matrices.prev_cam_rot = g_egfield_env_matrices.cam_rot;
        eg_field_w9_copy_quad_to_vec4(&g_egfield_stage_work_a.follow_target, &g_egcore_default_quad);

        {
            EgFieldW9Vec4 step_diff = eg_field_w9_vec_sub_xyz(g_egfield_spawn_pos.pos, g_egfield_spawn_pos.prev_pos);
            EgFieldW9Vec4 step_sq = eg_field_w9_vec_mul_xyz(step_diff, step_diff);
            f32 player_move_dist = sqrtf(step_sq.x + step_sq.y + step_sq.z);

            if (g_egfield_stage_work_a.active_flag == 0U) {
                f32 yaw_diff_x;
                f32 yaw_diff_y;

                g_egfield_stage_work_a.target_pos = g_egfield_spawn_pos.pos;
                g_egfield_stage_work_a.target_pos.y += -1600.0f;
                if (slot_12 == 0) {
                    g_egfield_stage_work_a.follow_target.y = 0.0f;
                    if (g_egfield_player_status.cam_target_flag_e2 == 1U) {
                        EgFieldW9MoveEntity *cam_target = g_egfield_player_status.cam_target_100;
                        if (cam_target->pos.y - cam_target->half_height_204 < g_egfield_spawn_pos.pos.y - g_egfield_spawn_pos.base_y_2a8) {
                            /* Matches dead branch in binary */
                        }
                    }
                } else {
                    g_egfield_stage_work_a.follow_target.y = -300.0f;
                }

                if (g_egfield_player_status.action_mode_40 == 7U) {
                    g_egfield_stage_work_a.transition_flag = 1U;
                    if (g_egfield_stage_work_a.prev_action_mode != 7U) {
                        g_egfield_stage_work_a.aim_flag = 1U;
                    }
                } else if (g_egfield_stage_work_a.transition_flag != 0U) {
                    if (EgWorld_LerpStepVec3Towards(
                            eg_field_w9_vec4_to_const_world3(&g_egfield_stage_work_a.target_pos),
                            eg_field_w9_vec4_to_world3(&g_egfield_stage_work_a.pos),
                            g_egfield_w9_cam_chase_ratio,
                            player_move_dist * 1.5f) != 0) {
                        g_egfield_stage_work_a.transition_flag = 0U;
                    }
                    g_egfield_stage_work_a.aim_flag = 0U;
                } else {
                    g_egfield_stage_work_a.pos = g_egfield_stage_work_a.target_pos;
                    g_egfield_stage_work_a.aim_flag = 0U;
                }

                g_egfield_stage_work_a.prev_action_mode = g_egfield_player_status.action_mode_40;
                if (slot_12 == 0) {
                    EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.follow_offset.y,
                                                 g_egfield_stage_work_a.follow_target.y,
                                                 g_egfield_w9_cam_pitch_reset_ratio,
                                                 g_egfield_w9_cam_pitch_reset_min,
                                                 10.0f);
                }

                yaw_diff_x = EgUtil_AngleSignedDiff(g_egfield_spawn_pos.rot.x, g_egfield_env_matrices.cam_rot.x);
                yaw_diff_y = EgUtil_AngleSignedDiff(g_egfield_spawn_pos.rot.y, g_egfield_env_matrices.cam_rot.y);

                if (slot_12 == 0) {
                    if (g_egfield_spawn_pos.state_2a0 > 0) {
                        if (g_egfield_spawn_pos.pos.y == g_egfield_spawn_pos.ground_y) {
                            if (g_egfield_stage_work_a.aim_flag != 0U &&
                                g_egfield_push_impulses.look_target.z == 0.0f &&
                                g_egfield_push_impulses.look_target.w == 0.0f) {
                                EgFieldW9Vec4 cam_vec = eg_field_w9_vec_sub_xyz(g_egfield_spawn_pos.pos, g_egfield_env_matrices.cam_pos);
                                EgFieldW9Vec4 cam_sq = eg_field_w9_vec_mul_xyz(cam_vec, cam_vec);
                                f32 horiz = sqrtf(cam_sq.x + cam_sq.z);
                                f32 pitch = atan2f(-cam_vec.y, horiz);
                                if (0.0f < pitch) {
                                    pitch = atan2f(-cam_vec.y, horiz);
                                }
                                g_egfield_stage_work_a.rot.x = pitch;
                            } else {
                                g_egfield_stage_work_a.aim_flag = 0U;
                            }
                        } else {
                            g_egfield_stage_work_a.rot.x = g_egfield_render_settings.fog_scale;
                        }
                    } else {
                        g_egfield_stage_work_a.rot.x = g_egfield_w9_cam_idle_pitch_target;
                    }

                    if (g_egfield_player_status.cam_target_flag_e2 != 0U) {
                        g_egfield_stage_work_a.rot.y = g_egfield_env_matrices.cam_rot.y;
                    } else {
                        f32 diff_val = EgUtil_AngleAbsDiff(g_egfield_w9_cam_yaw_diff_base, yaw_diff_y);
                        g_egfield_stage_work_a.rot.y = g_egfield_spawn_pos.rot.y;
                        if (diff_val < g_egfield_w9_cam_yaw_diff_limit) {
                            g_egfield_stage_work_a.rot.y = g_egfield_env_matrices.cam_rot.y;
                        }
                        if (player_move_dist == 0.0f || g_egfield_spawn_slots_a[g_egfield_player_status.action_mode_40] == 0U) {
                            g_egfield_stage_work_a.rot.y = g_egfield_env_matrices.cam_rot.y;
                        }
                    }

                    EgUtil_StepAngleVec3Smooth(eg_field_w9_vec4_to_util3(&g_egfield_stage_work_a.rot),
                                               eg_field_w9_vec4_to_util3(&g_egfield_env_matrices.cam_rot),
                                               g_egfield_w9_cam_rot_smooth_ratio,
                                               g_egfield_w9_cam_rot_smooth_min,
                                               g_egfield_w9_cam_rot_smooth_max);
                    g_egfield_stage_work_a.rot_vel_x = 0.0f;
                    g_egfield_stage_work_a.rot_vel_y = 0.0f;
                } else {
                    if (slot_12 == 1) {
                        g_egfield_stage_work_a.rot.x = 0.0f;
                        g_egfield_stage_work_a.rot.y = EgUtil_WrapAngle(g_egfield_player_status.scatter_angle_44);
                    }
                    if (slot_12 >= 4) {
                        if (cam_pad_active != 0 && stick_x == 0.0f) {
                            f32 new_y = EgUtil_WrapAngle(g_egfield_player_status.scatter_angle_44 + stick_rx * g_egfield_w9_cam_free_pitch_scale);
                            f32 new_x = stick_y * g_egfield_w9_cam_free_pitch_offset;
                            g_egfield_stage_work_a.rot.x = new_x;
                            g_egfield_stage_work_a.rot.y = new_y;
                            EgUtil_StepAngleVec3Linear(eg_field_w9_vec4_to_util3(&g_egfield_stage_work_a.rot),
                                                       eg_field_w9_vec4_to_util3(&g_egfield_env_matrices.cam_rot),
                                                       g_egfield_w9_cam_free_rot_ratio,
                                                       g_egfield_w9_cam_free_rot_min);
                            g_egfield_stage_work_a.rot.x = 0.0f;
                            g_egfield_stage_work_a.rot_vel_y = 0.0f;
                            g_egfield_stage_work_a.rot.y = EgUtil_WrapAngle(g_egfield_player_status.scatter_angle_44);
                            g_egfield_stage_work_a.rot_vel_x = 0.0f;
                        } else {
                            if (g_egworld_slot_value_04 != 0 && g_egfield_w9_cam_pad_thresh_up < yaw_diff_x) {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_x, g_egfield_w9_cam_pad_target_up, g_egfield_w9_cam_pad_step_up);
                            } else if (g_egworld_slot_value_05 != 0 && yaw_diff_x < g_egfield_w9_cam_pad_thresh_down) {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_x, g_egfield_w9_cam_pad_target_down, g_egfield_w9_cam_pad_step_down);
                            } else {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_x, 0.0f, g_egfield_w9_cam_pad_vel_decay_x);
                            }

                            if (g_egworld_slot_value_06 != 0 && yaw_diff_y < g_egfield_w9_cam_pad_thresh_left) {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_y, g_egfield_w9_cam_pad_target_left, g_egfield_w9_cam_pad_step_y);
                            } else if (g_egworld_slot_value_07 != 0 && g_egfield_w9_cam_pad_thresh_right < yaw_diff_y) {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_y, g_egfield_w9_cam_pad_target_right, g_egfield_w9_cam_pad_step_y);
                            } else {
                                EgWorld_StepFloatTowards(&g_egfield_stage_work_a.rot_vel_y, 0.0f, g_egfield_w9_cam_pad_vel_decay_y);
                            }

                            g_egfield_stage_work_a.rot.x += g_egfield_stage_work_a.rot_vel_x;
                            g_egfield_stage_work_a.rot.y += g_egfield_stage_work_a.rot_vel_y;
                            EgUtil_StepAngleVec3Linear(eg_field_w9_vec4_to_util3(&g_egfield_stage_work_a.rot),
                                                       eg_field_w9_vec4_to_util3(&g_egfield_env_matrices.cam_rot),
                                                       g_egfield_w9_cam_pad_rot_ratio,
                                                       g_egfield_w9_cam_pad_rot_min);
                        }
                    }
                }

                EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.cam_zoom_offset,
                                             player_move_dist,
                                             g_egfield_w9_cam_zoom_ratio,
                                             g_egfield_w9_cam_zoom_min,
                                             1.0f);
                g_egfield_stage_work_a.cam_dist_target = g_egfield_render_settings.draw_dist + g_egfield_stage_work_a.cam_zoom_offset * 10.0f;

                {
                    f32 signed_yaw = (0.0f < yaw_diff_y) ? yaw_diff_y : -yaw_diff_y;
                    f32 yaw_err = g_egfield_w9_cam_yaw_bias_base - EgUtil_AngleAbsDiff(g_egfield_w9_cam_yaw_bias_base, signed_yaw);

                    if (slot_12 == 0) {
                        f32 scale = (0.0f <= yaw_diff_y) ? 1800.0f : -1800.0f;
                        u32 party_idx = g_egcore_party_status.parity & 1U;
                        f32 mid_clip = g_egfield_clip_distances[party_idx * 3U + 1U];

                        g_egfield_stage_work_a.follow_target.x = (yaw_err * scale) / g_egfield_w9_cam_yaw_bias_base;
                        if (g_egfield_stage_work_a.cam_dist_cur < mid_clip) {
                            g_egfield_stage_work_a.follow_target.x = (g_egfield_stage_work_a.follow_target.x * g_egfield_stage_work_a.cam_dist_cur * 0.5f) / mid_clip;
                        }
                        EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.follow_offset.x,
                                                     g_egfield_stage_work_a.follow_target.x,
                                                     g_egfield_w9_cam_follow_dist_ratio,
                                                     0.5f,
                                                     20.0f);
                    } else {
                        g_egfield_stage_work_a.follow_target.x = yaw_diff_y;
                    }
                }

                if (slot_12 == 0) {
                    if (g_egfield_player_status.cam_target_flag_e2 != 0U) {
                        f32 diff_val = g_egfield_player_status.cam_yaw_diff_f4;
                        if (0.0f < diff_val) {
                            g_egfield_stage_work_a.follow_target.z = -1000.0f - diff_val * 1000.0f * g_egfield_w9_cam_look_scale_pos;
                        } else {
                            g_egfield_stage_work_a.follow_target.z = -1000.0f - (-diff_val) * 1000.0f * g_egfield_w9_cam_look_scale_neg;
                        }
                    } else {
                        g_egfield_stage_work_a.follow_target.z = 0.0f;
                    }
                } else {
                    g_egfield_stage_work_a.follow_target.z = 0.0f;
                }

                EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.follow_offset.z,
                                             g_egfield_stage_work_a.follow_target.z,
                                             g_egfield_w9_cam_follow_rot_min,
                                             0.5f,
                                             20.0f);
                if (g_egfield_stage_work_a.active_flag == 0U && slot_12 != 0) {
                    EgWorld_ClampedLerpStepVec3Towards(&g_egfield_stage_work_a.follow_target,
                                  &g_egfield_stage_work_a.follow_offset,
                                  g_egfield_w9_cam_follow_vec_ratio,
                                  g_egfield_w9_cam_follow_rot_min,
                                  200.0f);
                }
            } else {
                if (g_egfield_player_status.cam_lock_flag_173 == 0U) {
                    g_egfield_stage_work_a.target_pos = g_egfield_spawn_pos.pos;
                    g_egfield_stage_work_a.target_pos.y -= g_egfield_spawn_pos.base_y_2a8;
                }
                g_egfield_stage_work_a.pos = g_egfield_stage_work_a.target_pos;
                g_egfield_stage_work_a.rot = g_egfield_stage_work_a.talk_rot;

                EgWorld_LerpStepWrappedAngleClamped(&g_egfield_env_matrices.cam_rot.x,
                                                    g_egfield_stage_work_a.rot.x,
                                                    g_egfield_w9_cam_lock_rot_ratio,
                                                    g_egfield_w9_cam_lock_x_min,
                                                    g_egfield_w9_cam_lock_x_max);
                EgWorld_LerpStepWrappedAngle(&g_egfield_env_matrices.cam_rot.y,
                                             g_egfield_stage_work_a.rot.y,
                                             g_egfield_w9_cam_lock_rot_ratio,
                                             g_egfield_w9_cam_lock_y_min);
                if (g_egfield_player_status.cam_lock_flag_173 == 0U) {
                    g_egfield_stage_work_a.cam_dist_target = g_egfield_spawn_pos.pos.y - g_egfield_stage_work_a.height_offset;
                }
                EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.follow_offset.x,
                                             g_egfield_stage_work_a.follow_target.x,
                                             g_egfield_w9_cam_lock_rot_ratio,
                                             0.5f,
                                             20.0f);
                EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.follow_offset.z,
                                             g_egfield_stage_work_a.follow_target.z,
                                             g_egfield_w9_cam_lock_rot_ratio,
                                             0.5f,
                                             20.0f);
            }

            eg_field_w9_apply_cam_orbit_offset(g_egfield_stage_work_a.cam_dist_target,
                                               &g_egfield_stage_work_a.pos,
                                               &g_egfield_stage_work_a.follow_offset);
            EgEquip_UpdateCameraAvoidance();

            if (g_egfield_stage_work_a.active_flag == 0U) {
                f32 step_ratio = (g_egfield_stage_work_a.cam_dist_target < g_egfield_stage_work_a.cam_dist_cur)
                                 ? 0.25f
                                 : g_egfield_w9_cam_dist_step_near;
                EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_a.cam_dist_cur,
                                             g_egfield_stage_work_a.cam_dist_target,
                                             step_ratio,
                                             1.0f);
                EgWorld_LerpStepFloatTowards(&g_egfield_stage_work_a.follow_offset.z,
                                             g_egfield_stage_work_a.follow_target.z,
                                             step_ratio,
                                             1.0f);
            } else {
                EgWorld_LerpStepFloatClamped(&g_egfield_stage_work_a.cam_dist_cur,
                                             g_egfield_stage_work_a.cam_dist_target,
                                             g_egfield_w9_cam_dist_ratio,
                                             g_egfield_w9_cam_dist_min,
                                             100.0f);
            }

            eg_field_w9_apply_cam_orbit_offset(g_egfield_stage_work_a.cam_dist_cur,
                                               &g_egfield_stage_work_a.pos,
                                               &g_egfield_stage_work_a.follow_offset);
        }
    }

    EgField_UpdateSkyMatrices();
    eg_field_w9_update_sky_points();
}

void EgField_ProcessActorCollision(EgFieldW9MoveEntity *actor) {
    (void)Timer_GetTicks();

    if (actor->skip_collision_1b1 == 0U) {
        EgFieldW9Vec4 delta;
        f32 actor_y = actor->pos.y;
        f32 actor_bottom_y = actor_y - g_egfield_spawn_pos.base_y_2a8;
        s32 step_count = eg_field_w9_calc_step_count(&actor->pos, &actor->prev_pos, 200.0f, &delta);
        s32 step;

        for (step = 1; step <= step_count; step++) {
            f32 t = (f32)step / (f32)step_count;
            s32 pass;

            actor->pos.x = actor->prev_pos.x + delta.x * t;
            actor->pos.y = actor->prev_pos.y + delta.y * t;
            actor->pos.z = actor->prev_pos.z + delta.z * t;

            for (pass = 0; pass < 2; pass++) {
                s32 x_min;
                s32 x_max;
                s32 z_min;
                s32 z_max;
                s32 gx;
                s32 gz;
                s32 b_idx;
                s32 s_idx;
                f32 push_base;

                g_egfield_push_impulses.count = 0U;
                g_egfield_w9_wall_probe_radius_sq = g_egfield_w9_col_wall_radius_extra_a;
                g_egfield_w9_wall_probe_radius_z = 700.0f;
                g_egfield_w9_wall_probe_radius_x = 700.0f;

                eg_field_w9_compute_grid_bounds(actor->pos.x, actor->pos.z, 700.0f, &x_min, &x_max, &z_min, &z_max);
                for (gx = x_min; gx <= x_max; gx++) {
                    for (gz = z_min; gz <= z_max; gz++) {
                        if ((u32)gx < EGFIELD_W9_GRID_SIZE && gz >= 0 && gz < EGFIELD_W9_GRID_SIZE) {
                            EgFieldW9GridBucket *bucket = &g_egfield_grid_buckets[gx][gz];
                            if (bucket->indices != NULL) {
                                s32 k;
                                for (k = 0; k < bucket->count; k++) {
                                    EgFieldW9StaticNode *node = &g_egboot_entity_a_list[bucket->indices[k]];
                                    EgFieldW9Bounds *bounds = node->rig->bounds;
                                    f32 top_y;
                                    f32 bot_y;
                                    EgFieldW9Vec4 rel;

                                    if (bounds->wall_enabled == 0U) {
                                        continue;
                                    }
                                    top_y = node->pos.y + bounds->top_y;
                                    if (actor_y <= top_y) {
                                        continue;
                                    }
                                    bot_y = node->pos.y + bounds->bottom_y;
                                    if (bot_y <= actor_bottom_y) {
                                        continue;
                                    }
                                    if (pass == 0 && node->voice_id_21b != 0U && ActiveVoice_IsPresent((s32)node->voice_id_21b) != 1) {
                                        atof((s32)node->voice_id_21b);
                                    }
                                    rel = eg_field_w9_vec_sub_xyz(actor->pos, node->pos);
                                    EgField_CollectWallContacts(actor, node, &rel, pass);
                                }
                            }
                        }
                    }
                }

                for (b_idx = 0; b_idx < g_egboot_entity_b_count; b_idx++) {
                    EgFieldW9MoveEntity *body = eg_field_w9_body_as_entity(&g_egboot_entity_b_list[b_idx]);
                    EgFieldW9Rig *rig;
                    EgFieldW9Bounds *bounds;
                    EgFieldW9Vec4 diff_abs;
                    f32 box_r;
                    f32 body_top;
                    f32 body_bot;
                    EgFieldW9Vec4 rel;

                    if (body->state_140.fields.skip_142 != 0U || body->state_140.fields.skip_143 != 0U) {
                        continue;
                    }
                    rig = body->rig;
                    if (rig == NULL || rig->mesh == NULL) {
                        continue;
                    }
                    bounds = rig->bounds;
                    if (bounds == NULL || bounds->wall_enabled == 0U || body->skip_wall_1a1 != 0U) {
                        continue;
                    }
                    diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(body->pos, actor->pos));
                    box_r = g_egfield_w9_wall_probe_radius_x + bounds->radius_x * body->scale.x;
                    if (box_r <= diff_abs.x || box_r <= diff_abs.z) {
                        continue;
                    }
                    body_top = body->pos.y + bounds->top_y * body->scale.y;
                    if (actor_y <= body_top) {
                        continue;
                    }
                    body_bot = body->pos.y + bounds->bottom_y * body->scale.y;
                    if (body_bot <= actor_bottom_y) {
                        continue;
                    }
                    rel = eg_field_w9_vec_sub_xyz(actor->pos, body->pos);
                    EgField_CollectWallContacts(actor, eg_field_w9_entity_as_static(body), &rel, pass);
                }

                push_base = g_egfield_spawn_pos.body_radius_2ac;
                g_egfield_w9_wall_probe_radius_x = push_base;

                for (s_idx = 0; s_idx < EGFIELD_W9_STATIC_NODE_COUNT; s_idx++) {
                    EgFieldW9MoveEntity *node = eg_field_w9_static_as_entity(&g_egboot_static_nodes_220[s_idx]);
                    EgFieldW9ModelSpec *spec;

                    if (node->rig == NULL) {
                        continue;
                    }
                    if ((node->state_140.flags_140 & 0xFFFF0000ULL) != 0ULL) {
                        continue;
                    }
                    if (node->skip_actor_push_214 != 0U || node->skip_push_1bd != 0U) {
                        continue;
                    }
                    spec = &g_egcore_model_specs[node->model_spec_id];
                    if (spec->kind_08 == 0xDU || spec->hp_64 <= 0) {
                        continue;
                    }
                    eg_field_w9_probe_push_body(actor, node, actor_y, actor_bottom_y, g_egfield_w9_col_push_scale_a, push_base);
                }

                {
                    EgFieldW9MoveEntity *root = &g_egboot_root_scene_node;
                    if (root->rig != NULL && root->state_140.fields.skip_143 == 0U) {
                        EgFieldW9Vec4 diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(root->pos, actor->pos));
                        f32 push_radius = (g_egfield_w9_wall_probe_radius_x + root->body_radius_2ac) * g_egfield_w9_col_push_scale_b;
                        if (diff_abs.x <= push_radius && diff_abs.z <= push_radius) {
                            f32 root_top = root->pos.y;
                            f32 root_bot = root_top - root->base_y_2a8;
                            if (root_bot <= actor_y && actor_bottom_y <= root_top) {
                                f32 dist_xz = eg_field_w9_dist2d(diff_abs.x, diff_abs.z);
                                if (dist_xz < push_radius && g_egfield_push_impulses.count < EGFIELD_W9_PUSH_CAP) {
                                    eg_field_w9_push_contact_from_delta(&actor->pos, &root->pos, push_radius, dist_xz);
                                }
                            }
                        }
                    }
                }

                EgField_ApplyPushImpulses(actor, pass);
                if (g_egfield_push_impulses.count == 0U || pass != 0) {
                    break;
                }
            }
        }
    }

    if (actor->skip_ground_1b2 != 0U) {
        actor->ground_y = actor->pos.y;
        return;
    }

    {
        s32 x_min;
        s32 x_max;
        s32 z_min;
        s32 z_max;
        s32 gx;
        s32 gz;
        s32 b_idx;

        g_egfield_push_impulses.contact_count = 0U;
        g_egfield_w9_wall_probe_radius_sq = g_egfield_w9_col_floor_radius_extra;
        g_egfield_w9_wall_probe_radius_z = 250.0f;
        g_egfield_w9_wall_probe_radius_x = 250.0f;

        eg_field_w9_compute_grid_bounds(actor->pos.x, actor->pos.z, 250.0f, &x_min, &x_max, &z_min, &z_max);
        for (gx = x_min; gx <= x_max; gx++) {
            for (gz = z_min; gz <= z_max; gz++) {
                if ((u32)gx < EGFIELD_W9_GRID_SIZE && gz >= 0 && gz < EGFIELD_W9_GRID_SIZE) {
                    EgFieldW9GridBucket *bucket = &g_egfield_grid_buckets[gx][gz];
                    if (bucket->indices != NULL) {
                        s32 k;
                        for (k = 0; k < bucket->count; k++) {
                            EgFieldW9MoveEntity *node = eg_field_w9_static_as_entity(&g_egboot_entity_a_list[bucket->indices[k]]);
                            EgFieldW9Vec4 rel = eg_field_w9_vec_sub_xyz(actor->pos, node->pos);
                            EgField_CollectSurfaceContacts(actor, node, &rel);
                        }
                    }
                }
            }
        }

        for (b_idx = 0; b_idx < g_egboot_entity_b_count; b_idx++) {
            EgFieldW9MoveEntity *body = eg_field_w9_body_as_entity(&g_egboot_entity_b_list[b_idx]);
            EgFieldW9Rig *rig;
            EgFieldW9Bounds *bounds;
            EgFieldW9Vec4 diff_abs;
            f32 box_r;
            EgFieldW9Vec4 rel;

            if (body->state_140.fields.skip_142 != 0U || body->state_140.fields.skip_143 != 0U) {
                continue;
            }
            rig = body->rig;
            if (rig == NULL || rig->mesh == NULL) {
                continue;
            }
            bounds = rig->bounds;
            if (bounds == NULL || body->skip_floor_1a2 != 0U) {
                continue;
            }
            diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(body->pos, actor->pos));
            box_r = g_egfield_w9_wall_probe_radius_x + bounds->radius_x * body->scale.x;
            if (box_r <= diff_abs.x || box_r <= diff_abs.z) {
                continue;
            }
            rel = eg_field_w9_vec_sub_xyz(actor->pos, body->pos);
            EgField_CollectSurfaceContacts(actor, body, &rel);
        }

        EgField_ResolveFloorAndPlatformTargets(actor);
    }
}

void EgField_CollectWallContacts(EgFieldW9MoveEntity *actor, EgFieldW9StaticNode *collider, EgFieldW9Vec4 *rel_pos, s32 pass) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgFieldW9Matrix4 inv_rot;
    s32 use_inv_rot = 0;
    f32 y_min;
    f32 y_max;
    EgFieldW9MeshHeader *mesh;
    EgFieldW9Vec4 *normals;
    EgFieldW9Vec4 *verts;
    s32 prim_idx;
    s32 i;

    for (i = 0; i < 3; i++) {
        tri_next[i] = g_egfield_w8_tri_next_idx[i];
    }
    for (i = 0; i < 4; i++) {
        quad_next[i] = g_egfield_w8_quad_next_idx[i];
    }

    if (collider->rot.y != 0.0f) {
        EgFieldW9Matrix4 fwd_rot;
        use_inv_rot = 1;
        sceVu0RotMatrixY(&fwd_rot, &g_egfield_identity_matrix, EgUtil_WrapAngle(-collider->rot.y));
        *rel_pos = eg_field_w9_mat_mul_vec3(&fwd_rot, *rel_pos);
        sceVu0RotMatrixY(&inv_rot, &g_egfield_identity_matrix, EgUtil_WrapAngle(collider->rot.y));
    }

    y_min = rel_pos->y - g_egfield_w9_wall_y_min_offset;
    y_max = rel_pos->y - g_egfield_w9_wall_y_max_offset;
    EgField_ScaleMeshToScratchpad(eg_field_w9_rig_to_mesh_host(collider->rig), &collider->scale);

    mesh = collider->rig->mesh;
    normals = eg_field_w9_mesh_normals(mesh);
    verts = g_egfield_active_vertex_ptr;

    for (prim_idx = 0; prim_idx < (s32)mesh->tri_count; prim_idx++) {
        EgFieldW9MeshPrim *prim = &mesh->prims[prim_idx];
        EgFieldW9Vec4 *normal;
        EgFieldW9Vec4 *v0;
        f32 ny_abs;
        f32 tri_ymin;
        f32 tri_ymax;
        f32 probe_ys[2];
        s32 probe_idx;

        if (prim->flag_c == 0xFFU || prim->flag_a != 0xFFU) {
            continue;
        }
        normal = &normals[prim->normal_idx];
        ny_abs = eg_field_w9_abs_f32(normal->y);
        if (ny_abs == 1.0f) {
            continue;
        }
        v0 = &verts[prim->vert_idx[0]];
        if (normal->y == 0.0f) {
            f32 dot = (rel_pos->x - v0->x) * normal->x + (rel_pos->z - v0->z) * normal->z;
            if (dot < 0.0f || g_egfield_w9_wall_probe_radius_z < eg_field_w9_abs_f32(dot)) {
                continue;
            }
        }

        tri_ymin = g_egfield_w9_wall_tri_ymin_init;
        tri_ymax = g_egfield_w9_wall_tri_ymax_init;
        for (i = 2; i >= 0; i--) {
            f32 vy = verts[prim->vert_idx[i]].y;
            if (vy < tri_ymin) {
                tri_ymin = vy;
            }
            if (tri_ymax < vy) {
                tri_ymax = vy;
            }
        }
        if (tri_ymax <= y_min || y_max <= tri_ymin) {
            continue;
        }

        probe_ys[0] = (y_min < tri_ymin) ? tri_ymin : y_min;
        probe_ys[1] = (tri_ymax < y_max) ? tri_ymax : y_max;

        for (probe_idx = 1; probe_idx >= 0; probe_idx--) {
            f32 denom_xz;
            f32 plane_neg;
            EgFieldW9Vec4 hit_pos;
            f32 dist_sq;
            u8 stop_prim = 0U;

            rel_pos->y = probe_ys[probe_idx];
            if (normal->y != 0.0f) {
                f32 dot = (rel_pos->x - v0->x) * normal->x + (rel_pos->y - v0->y) * normal->y + (rel_pos->z - v0->z) * normal->z;
                if (dot < 0.0f || g_egfield_w9_wall_probe_radius_z < eg_field_w9_abs_f32(dot)) {
                    continue;
                }
            }

            plane_neg = -((rel_pos->x - v0->x) * normal->x + (rel_pos->y - v0->y) * normal->y + (rel_pos->z - v0->z) * normal->z);
            denom_xz = normal->x * normal->x + normal->z * normal->z;
            if (denom_xz == 0.0f) {
                continue;
            }
            hit_pos.x = rel_pos->x + (plane_neg * normal->x) / denom_xz;
            hit_pos.y = 0.0f;
            hit_pos.z = rel_pos->z + (plane_neg * normal->z) / denom_xz;
            hit_pos.w = 0.0f;

            if (eg_field_w9_test_face_inside(verts, prim->vert_idx, tri_next, 3, rel_pos->y, &hit_pos, normal) != 0) {
                dist_sq = eg_field_w9_dist2d_sq(rel_pos->x - hit_pos.x, rel_pos->z - hit_pos.z);
                if (dist_sq <= g_egfield_w9_wall_probe_radius_sq) {
                    if (g_egfield_push_impulses.count >= EGFIELD_W9_PUSH_CAP) {
                        break;
                    }
                    if (collider->state_140.fields.mode_141 == 2U && collider->rig->info->damage_flag_04 != 0U) {
                        eg_field_w9_apply_wall_damage(collider, pass);
                        return;
                    }
                    eg_field_w9_push_wall_impulse(actor, collider, &hit_pos, use_inv_rot, &inv_rot, sqrtf(dist_sq));
                    if (normal->y == 0.0f) {
                        break;
                    }
                }
            }

            if (eg_field_w9_probe_wall_edges(actor, collider, rel_pos, verts, prim->vert_idx, tri_next, 3, normal, use_inv_rot, &inv_rot, &hit_pos) != 0) {
                stop_prim = 1U;
            }
            if (stop_prim != 0U) {
                break;
            }
        }
    }

    for (prim_idx = 0; prim_idx < (s32)mesh->quad_count; prim_idx++) {
        EgFieldW9MeshPrim *prim = &mesh->prims[(s32)mesh->tri_count + prim_idx];
        EgFieldW9Vec4 *normal;
        EgFieldW9Vec4 *v0;
        f32 ny_abs;
        f32 quad_ymin;
        f32 quad_ymax;
        f32 probe_ys[2];
        s32 probe_idx;

        if (prim->flag_c == 0xFFU || prim->flag_a != 0xFFU) {
            continue;
        }
        normal = &normals[prim->normal_idx];
        ny_abs = eg_field_w9_abs_f32(normal->y);
        if (ny_abs == 1.0f) {
            continue;
        }
        v0 = &verts[prim->vert_idx[0]];
        if (normal->y == 0.0f) {
            f32 dot = (rel_pos->x - v0->x) * normal->x + (rel_pos->z - v0->z) * normal->z;
            if (dot < 0.0f || g_egfield_w9_wall_probe_radius_z < eg_field_w9_abs_f32(dot)) {
                continue;
            }
        }

        quad_ymin = g_egfield_w9_wall_quad_ymin_init;
        quad_ymax = g_egfield_w9_wall_quad_ymax_init;
        for (i = 3; i >= 0; i--) {
            f32 vy = verts[prim->vert_idx[i]].y;
            if (vy < quad_ymin) {
                quad_ymin = vy;
            }
            if (quad_ymax < vy) {
                quad_ymax = vy;
            }
        }
        if (quad_ymax <= y_min || y_max <= quad_ymin) {
            continue;
        }

        probe_ys[0] = (y_min < quad_ymin) ? quad_ymin : y_min;
        probe_ys[1] = (quad_ymax < y_max) ? quad_ymax : y_max;

        for (probe_idx = 1; probe_idx >= 0; probe_idx--) {
            f32 denom_xz;
            f32 plane_neg;
            EgFieldW9Vec4 hit_pos;
            f32 dist_sq;
            u8 stop_prim = 0U;

            rel_pos->y = probe_ys[probe_idx];
            if (normal->y != 0.0f) {
                f32 dot = (rel_pos->x - v0->x) * normal->x + (rel_pos->y - v0->y) * normal->y + (rel_pos->z - v0->z) * normal->z;
                if (dot < 0.0f || g_egfield_w9_wall_probe_radius_z < eg_field_w9_abs_f32(dot)) {
                    continue;
                }
            }

            plane_neg = -((rel_pos->x - v0->x) * normal->x + (rel_pos->y - v0->y) * normal->y + (rel_pos->z - v0->z) * normal->z);
            denom_xz = normal->x * normal->x + normal->z * normal->z;
            if (denom_xz == 0.0f) {
                continue;
            }
            hit_pos.x = rel_pos->x + (plane_neg * normal->x) / denom_xz;
            hit_pos.y = 0.0f;
            hit_pos.z = rel_pos->z + (plane_neg * normal->z) / denom_xz;
            hit_pos.w = 0.0f;

            if (eg_field_w9_test_face_inside(verts, prim->vert_idx, quad_next, 4, rel_pos->y, &hit_pos, normal) != 0) {
                dist_sq = eg_field_w9_dist2d_sq(rel_pos->x - hit_pos.x, rel_pos->z - hit_pos.z);
                if (dist_sq <= g_egfield_w9_wall_probe_radius_sq) {
                    if (g_egfield_push_impulses.count >= EGFIELD_W9_PUSH_CAP) {
                        break;
                    }
                    if (prim->flag_b == 0xFFU) {
                        if (pass != 0) {
                            return;
                        }
                        if (collider->state_140.fields.mode_141 == 1U) {
                            if (collider->voice_id_21c != 0U && ActiveVoice_IsPresent((s32)collider->voice_id_21c) != 1) {
                                atof((s32)collider->voice_id_21c);
                            }
                        } else if (collider->state_140.fields.mode_141 == 2U) {
                            if (collider->voice_id_1ec != 0U && ActiveVoice_IsPresent((s32)collider->voice_id_1ec) != 1) {
                                atof((s32)collider->voice_id_1ec);
                            }
                        }
                        break;
                    }
                    if (collider->state_140.fields.mode_141 == 2U && collider->rig->info->damage_flag_04 != 0U) {
                        eg_field_w9_apply_wall_damage(collider, pass);
                        return;
                    }
                    eg_field_w9_push_wall_impulse(actor, collider, &hit_pos, use_inv_rot, &inv_rot, sqrtf(dist_sq));
                    if (normal->y == 0.0f) {
                        break;
                    }
                }
            }

            if (eg_field_w9_probe_wall_edges(actor, collider, rel_pos, verts, prim->vert_idx, quad_next, 4, normal, use_inv_rot, &inv_rot, &hit_pos) != 0) {
                stop_prim = 1U;
            }
            if (stop_prim != 0U) {
                break;
            }
        }
    }
}

void EgField_ProcessActorGroundProbe(EgFieldW9MoveEntity *actor, EgFieldW9PushResult *push_result, f32 radius, f32 height) {
    EgFieldW9Vec4 delta;
    f32 actor_y;
    f32 actor_bottom_y;
    f32 radius_sq;
    s32 step_count;
    s32 step;

    if (push_result->disabled_11 != 0U) {
        return;
    }

    actor_y = actor->pos.y;
    actor_bottom_y = actor_y - height;
    step_count = eg_field_w9_calc_step_count(&actor->pos, &actor->prev_pos, radius * g_egfield_w9_probe_step_scale, &delta);
    radius_sq = radius * radius;

    for (step = 1; step <= step_count; step++) {
        f32 t = (f32)step / (f32)step_count;
        s32 pass;

        actor->pos.x = actor->prev_pos.x + delta.x * t;
        actor->pos.y = actor->prev_pos.y + delta.y * t;
        actor->pos.z = actor->prev_pos.z + delta.z * t;

        for (pass = 0; pass < 2; pass++) {
            s32 x_min;
            s32 x_max;
            s32 z_min;
            s32 z_max;
            s32 gx;
            s32 gz;
            s32 b_idx;
            s32 s_idx;
            s32 pair_idx;

            g_egfield_push_impulses.count = 0U;
            g_egfield_push_radius_x = radius;
            g_egfield_push_radius_z = radius;
            g_egfield_push_radius_sq = radius_sq;

            eg_field_w9_compute_grid_bounds(actor->pos.x, actor->pos.z, radius, &x_min, &x_max, &z_min, &z_max);
            for (gx = x_min; gx <= x_max; gx++) {
                for (gz = z_min; gz <= z_max; gz++) {
                    if ((u32)gx < EGFIELD_W9_GRID_SIZE && gz >= 0 && gz < EGFIELD_W9_GRID_SIZE) {
                        EgFieldW9GridBucket *bucket = &g_egfield_grid_buckets[gx][gz];
                        if (bucket->indices != NULL) {
                            s32 k;
                            for (k = 0; k < bucket->count; k++) {
                                EgFieldW9MoveEntity *node = eg_field_w9_static_as_entity(&g_egboot_entity_a_list[bucket->indices[k]]);
                                EgFieldW9Bounds *bounds = node->rig->bounds;
                                f32 top_y;
                                f32 bot_y;
                                EgFieldW9Vec4 rel;

                                if (bounds->wall_enabled == 0U) {
                                    continue;
                                }
                                top_y = node->pos.y + bounds->top_y;
                                if (actor_y <= top_y) {
                                    continue;
                                }
                                bot_y = node->pos.y + bounds->bottom_y;
                                if (bot_y <= actor_bottom_y) {
                                    continue;
                                }
                                rel = eg_field_w9_vec_sub_xyz(actor->pos, node->pos);
                                eg_field_w9_collect_wall_push_impulses(actor, node, &rel, height);
                            }
                        }
                    }
                }
            }

            for (b_idx = 0; b_idx < g_egboot_entity_b_count; b_idx++) {
                EgFieldW9MoveEntity *body = eg_field_w9_body_as_entity(&g_egboot_entity_b_list[b_idx]);
                EgFieldW9Rig *rig;
                EgFieldW9Bounds *bounds;
                EgFieldW9Vec4 diff_abs;
                f32 box_r;
                f32 body_top;
                f32 body_bot;
                EgFieldW9Vec4 rel;

                if (body->state_140.fields.skip_143 != 0U) {
                    continue;
                }
                rig = body->rig;
                if (rig == NULL || rig->mesh == NULL) {
                    continue;
                }
                bounds = rig->bounds;
                if (bounds == NULL || bounds->wall_enabled == 0U || body->skip_wall_1a1 != 0U) {
                    continue;
                }
                diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(body->pos, actor->pos));
                box_r = g_egfield_push_radius_x + bounds->radius_x * body->scale.x;
                if (box_r <= diff_abs.x || box_r <= diff_abs.z) {
                    continue;
                }
                body_top = body->pos.y + bounds->top_y * body->scale.y;
                if (actor_y <= body_top) {
                    continue;
                }
                body_bot = body->pos.y + bounds->bottom_y * body->scale.y;
                if (body_bot <= actor_bottom_y) {
                    continue;
                }
                rel = eg_field_w9_vec_sub_xyz(actor->pos, body->pos);
                eg_field_w9_collect_wall_push_impulses(actor, body, &rel, height);
            }

            if (actor->state_140.fields.mode_141 != 4U) {
                for (s_idx = 0; s_idx < EGFIELD_W9_STATIC_NODE_COUNT; s_idx++) {
                    EgFieldW9MoveEntity *node = eg_field_w9_static_as_entity(&g_egboot_static_nodes_220[s_idx]);
                    if (node->rig == NULL || node->state_140.fields.skip_143 != 0U || node->skip_actor_push_214 != 0U || node == actor) {
                        continue;
                    }
                    eg_field_w9_probe_push_body(actor, node, actor_y, actor_bottom_y, g_egfield_w9_probe_push_scale_a, g_egfield_push_radius_x);
                }

                for (pair_idx = 0; pair_idx < 2; pair_idx++) {
                    EgFieldW9MoveEntity *node = (pair_idx == 0) ? &g_egfield_spawn_pos : &g_egboot_root_scene_node;
                    EgFieldW9Vec4 diff_abs;
                    f32 push_radius;
                    f32 node_top;
                    f32 node_bot;
                    f32 dist_xz;

                    if (node == actor || node->rig == NULL || node->state_140.fields.skip_143 != 0U) {
                        continue;
                    }
                    diff_abs = eg_field_w9_vec_abs_xyz(eg_field_w9_vec_sub_xyz(node->pos, actor->pos));
                    push_radius = (g_egfield_push_radius_x + node->body_radius_2ac) * g_egfield_w9_probe_push_scale_b;
                    if (push_radius < diff_abs.x || push_radius < diff_abs.z) {
                        continue;
                    }
                    node_top = node->pos.y;
                    node_bot = node_top - node->base_y_2a8;
                    if (actor_y < node_bot || node_top < actor_bottom_y) {
                        continue;
                    }
                    dist_xz = eg_field_w9_dist2d(diff_abs.x, diff_abs.z);
                    if (dist_xz < push_radius && g_egfield_push_impulses.count < EGFIELD_W9_PUSH_CAP) {
                        eg_field_w9_push_contact_from_delta(&actor->pos, &node->pos, push_radius, dist_xz);
                    }
                }
            }

            EgField_ApplyPushImpulsesWithState(actor, push_result, pass);
            if (g_egfield_push_impulses.count == 0U || pass != 0) {
                break;
            }
        }
    }
}
