#include "field/player_scene_rebuild.h"

static void EgField_SyncRenderSlotQueue(s32 is_p1, s32 slot_idx) {
    u32 rem = g_egcore_draw_pool_cursor[0];

    g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
    while (rem != 0U) {
        u32 key = g_egcore_draw_pool_cursor[0];
        u32 entry_idx = 0U;
        u8 render_idx;

        rem -= 1U;
        g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
        while (entry_idx < 0x28U) {
            if (egfield_w7_queue_bank_entry(is_p1, slot_idx, (s32)entry_idx) != 0xFFU &&
                egfield_w7_queue_bank_subkey(is_p1, slot_idx, (s32)entry_idx) == (u8)key) {
                break;
            }
            entry_idx += 1U;
        }

        render_idx = egfield_w7_queue_bank_entry(is_p1, slot_idx, (s32)entry_idx);
        EgCore_InitDrawSlot(&g_egscript_render_slot_pool[render_idx], 5, (s32)key, (s32)render_idx);
        g_egscript_render_slot_pool[render_idx].pool_cursor = g_egcore_draw_pool_cursor;
        g_egscript_render_slot_pool[render_idx].tex_ptr = egfield_w7_queue_bank_tex(is_p1, slot_idx, (s32)entry_idx);
        g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
    }
}

static void EgField_AllocBoneTrackLinks(s32 is_p1, EgFieldW7RigPart *rig, u32 active_bank) {
    s32 link_a;
    s32 link_b;

    if (active_bank != 0U) {
        link_a = egfield_w7_alloc_track_link(rig, 0x13);
        link_b = egfield_w7_alloc_track_link(rig, 0x0B);
    } else {
        link_a = egfield_w7_alloc_track_link(rig, 0x19);
        link_b = egfield_w7_alloc_track_link(rig, 0x13);
    }

    if (is_p1 != 0) {
        egfield_w7_set_upper_bone_p1(0, link_a);
        egfield_w7_set_upper_bone_p1(1, link_b);
    } else {
        egfield_w7_set_upper_bone_p0(0, link_a);
        egfield_w7_set_upper_bone_p0(1, link_b);
    }
}

static void EgField_RemapActorLookupPair(s32 val_a, s32 val_b) {
    s32 idx;

    for (idx = 0; idx < 0x50; idx += 1) {
        s8 cur = g_egactor_lookup_table_b[idx];
        if (cur == val_a) {
            g_egactor_lookup_table_b[idx] = (s8)(u8)val_b;
        } else if (cur == val_b) {
            g_egactor_lookup_table_b[idx] = (s8)(u8)val_a;
        }
    }
}

void EgField_UpdatePlayerAndSceneFrame(void) {
    EgFieldW7ActorBody *root = egfield_w7_actor_from_bytes(g_egboot_root_scene_node);
    EgFieldW7ActorBody *player = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    u8 action_mode;

    if (root->rig != NULL) {
        egfield_w7_apply_root_motion(g_egboot_root_scene_node);
        egfield_w7_update_collisions(g_egboot_root_scene_node, 0x1A0, root->range_2ac, root->range_2a8);
        if (root->probe_y_1a4 < root->y) {
            root->y = root->probe_y_1a4;
        }
        EgField_RenderPlayerParts();
        egfield_w7_update_occlusion(g_egboot_root_scene_node, 0x1A0, root->fade_ctrl);
    }

    egfield_w7_status_set_f32(0x04, 50.0f);
    egfield_w7_status_set_f32(0x08, 100.0f);
    egfield_w7_status_set_f32(0x14, 1.0f);

    if (g_egcore_overlay_locked != 0) {
        egfield_w7_set_float_ptr(player->anim_state, 0x1C, 1.0f);
        action_mode = egfield_w7_status_u8(0x40);
        EgField_ProcessActionInputAndTurn((s32)action_mode);
        EgField_UpdateFallDamage();
        EgField_DispatchPlayerStateAndRootMotion((s32)egfield_w7_status_u8(0x40));
        EgField_FollowMovingPlatform();
        EgField_UpdateUpperBodyAim((s32)egfield_w7_status_u8(0x40));
        EgField_ProcessPlayerCollision();
        EgField_RenderPlayerParts();
        EgField_UpdateDialogFade();
        EgField_SnapPlayerToGround((s32)egfield_w7_status_u8(0x40));
        egfield_w7_update_occlusion(g_egfield_spawn_pos, 0x1A0, player->fade_ctrl);
        EgField_UpdateCrestPulseAndCamera();
        return;
    }

    egfield_w7_copy_vec4(&player->prev_pos, egfield_w7_actor_vec4(player, 0));
    EgField_ProcessActionInputAndTurn((s32)egfield_w7_status_u8(0x40));
    EgField_UpdateFallDamage();
    EgField_UpdatePlayerActionState((s32)egfield_w7_status_u8(0x40));
    EgField_DispatchPlayerStateAndRootMotion((s32)egfield_w7_status_u8(0x40));
    EgField_FollowMovingPlatform();
    EgField_UpdateUpperBodyAim((s32)egfield_w7_status_u8(0x40));
    EgField_ProcessPlayerCollision();
    EgField_UpdateLockOnTargets();
    EgField_FindTargetEntity(0);
    EgField_RenderPlayerParts();
    EgField_UpdateDialogFade();
    EgField_SnapPlayerToGround((s32)egfield_w7_status_u8(0x40));
    egfield_w7_update_occlusion(g_egfield_spawn_pos, 0x1A0, player->fade_ctrl);
    EgField_UpdateCrestPulseAndCamera();
    egfield_w7_set_float_ptr(player->anim_state, 0x1C, 1.0f);
}

void EgField_ProcessActionInputAndTurn(s32 mode) {
    EgFieldW7ActorBody *player = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    u8 slot_type;
    u8 rig_flag;
    s16 dmg;

    if (g_egcore_overlay_locked != 0) {
        player->action_timer_150 = 0U;
        return;
    }

    if ((s16)g_egcore_overlay_timer <= 0 || player->fall_abort_flag_1b3 != 0U || g_egfield_grid_max_y <= player->y) {
        egfield_w7_status_set_u8(0x40, 0x0DU);
        g_egcore_overlay_timer = 0U;
        g_egrender_command_queue_head = 1;
        EgRender_ResetCommandSlots();
        return;
    }

    if (player->action_timer_150 == 0U) {
        return;
    }

    slot_type = g_egfield_spawn_slots_f[mode];
    if (slot_type == 1U) {
        player->action_timer_150 = 0U;
        return;
    }

    if (slot_type == 3U) {
        u64 act_bits = egfield_w7_actor_u64(player, 0x150);
        u32 sub_mode = (u32)((act_bits >> 17) & 0x7FU);
        if (sub_mode == 0U) {
            act_bits = (act_bits & 0xFFFFFFFFFF01FFFFULL) | 0x00020000ULL;
            egfield_w7_actor_set_u64(player, 0x150, act_bits);
        } else if (sub_mode != 1U) {
            player->action_timer_150 = 0U;
            return;
        }
    }

    rig_flag = egfield_w7_status_u8(0x11);
    if (rig_flag != 0U) {
        (void)EgUtil_AngleAbsDiff(player->rot_y, player->target_angle_174);
        rig_flag = egfield_w7_status_u8(0x11);
        if (rig_flag == 1U || rig_flag == 2U) {
            u32 blocked = (rig_flag == 1U) ? ((u32)player->action_timer_150 & 1U) : ((u32)player->action_timer_150 & 0x8000U);
            if (blocked == 0U) {
                player->action_timer_150 = 0U;
                EgWorld_PlaySoundEffectAtPos(player->action_aux_160, g_egfield_guard_effect_id, 5, -1, 0, 0x3F, -1, -1, 0);
                return;
            }
        }
    }

    dmg = player->action_dmg_154;
    if ((s16)g_egcore_overlay_timer < dmg) {
        g_egcore_overlay_timer = 0U;
    } else {
        g_egcore_overlay_timer = (u16)((u32)g_egcore_overlay_timer - (u32)(s32)dmg);
    }

    if ((s16)g_egcore_overlay_timer == 0) {
        egfield_w7_status_set_u8(0x40, 0x0DU);
        g_egcore_overlay_timer = 0U;
        g_egrender_command_queue_head = 1;
        EgRender_ResetCommandSlots();
        return;
    }

    if (egfield_w7_status_u8(0x140) != 0U) {
        egfield_w7_status_set_u16(0x166, egfield_w7_status_u16(0x142));
        egfield_w7_status_set_f32(0x168, egfield_w7_status_f32(0x144));
        egfield_w7_status_set_u8(0x140, 0U);
    } else {
        egfield_w7_status_set_u16(0x166, 0U);
        egfield_w7_status_set_s32(0x168, 0);
    }

    {
        s32 sfx_bank = ((player->action_timer_150 & 0x8000U) != 0U) ? 9 : 10;
        EgWorld_PlaySoundEffectAtPos(player->action_aux_160, g_egfield_warp_sound_handle, sfx_bank, -1, 0, 0x3F, -1, -1, 0);
    }

    {
        u64 st_bits = egfield_w7_status_u64(0x160);
        u64 base_bits = ((st_bits & 0xFFFFFFFFFFFFE0FFULL) | 0x600ULL);
        u64 masked_bits = (base_bits & 0xFFFFFFFFFFFF1FFFULL);
        u64 init_bits = masked_bits | 0x8000ULL;
        u16 p_timer = player->action_timer_150;

        egfield_w7_status_set_u64(0x160, init_bits);
        if ((p_timer & 0x0800U) == 0U) {
            if ((p_timer & 0x0400U) != 0U) {
                egfield_w7_status_set_u64(0x160, masked_bits | 0x2000ULL);
            } else if ((p_timer & 0x0100U) != 0U) {
                egfield_w7_status_set_u64(0x160, masked_bits | 0x4000ULL);
            } else if ((p_timer & 0x0200U) != 0U) {
                egfield_w7_status_set_u64(0x160, masked_bits | 0x6000ULL);
            }
        }
    }

    {
        u32 sub_mode = (u32)((egfield_w7_actor_u64(player, 0x150) >> 17) & 0x7FU);
        if (sub_mode == 0U) {
            f32 diff = EgUtil_AngleAbsDiff(player->rot_y, player->target_angle_174);
            u8 next_sub;

            egfield_w7_status_set_u8(0x40, 0x0BU);
            if (g_egfield_w7_angle_3pi_4 <= diff) {
                next_sub = (((u32)rand() & 0xFFFFU) >> 15) != 0U ? 3U : 6U;
            } else {
                f32 diff2 = EgUtil_AngleAbsDiff(player->rot_y, player->target_angle_174);
                if (diff2 <= g_egfield_w7_angle_pi_4) {
                    next_sub = 7U;
                } else {
                    f32 sdiff = EgUtil_AngleSignedDiff(player->rot_y, player->target_angle_174);
                    next_sub = (sdiff < 0.0f) ? 4U : 5U;
                }
            }
            egfield_w7_status_set_u8(0x160, next_sub);
            player->action_timer_150 = 0U;
        } else if (sub_mode == 1U || sub_mode == 5U) {
            f32 diff = EgUtil_AngleAbsDiff(player->rot_y, player->target_angle_174);
            f32 yaw_cur = egfield_w7_status_f32(0x48);

            egfield_w7_status_set_u8(0x40, 0x0CU);
            if (g_egfield_w7_angle_pi_2 <= diff) {
                f32 target = (player->rot_y - yaw_cur) + g_egfield_w7_angle_pi;
                egfield_w7_status_set_f32(0x16C, -140.0f);
                egfield_w7_status_set_u8(0x160, 0x0AU);
                egfield_w7_status_set_f32(0x44, EgUtil_AngleSignedDiff(player->target_angle_174, target));
            } else {
                f32 target = player->rot_y - yaw_cur;
                egfield_w7_status_set_f32(0x16C, 140.0f);
                egfield_w7_status_set_u8(0x160, 0x0CU);
                egfield_w7_status_set_f32(0x44, EgUtil_AngleSignedDiff(player->target_angle_174, target));
            }
            player->action_timer_150 = 0U;
        } else {
            player->action_timer_150 = 0U;
        }
    }
}

void EgField_UpdateCrestPulseAndCamera(void) {
    EgFieldW7ActorBody *player = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    u32 tick = (u32)g_egequip_default_state_id;
    u32 slot_phase = (tick % 60U) / 15U;
    u32 pulse_step = tick % 15U;
    u64 flags;
    u32 active;
    u16 s0;
    u16 s1;
    u16 s2;
    u16 s3;
    s32 chosen = -1;

    EgAnim_UpdateStatusTimersAndRegen();
    player->rgb_100[0] = 128.0f;
    player->rgb_100[1] = 128.0f;
    player->rgb_100[2] = 128.0f;

    if (g_egcore_overlay_locked != 0) {
        egfield_w7_status_set_u8(0x330, 0U);
        flags = egfield_w7_status_u64(0x160);
        egfield_w7_status_set_u64(0x160, flags & 0xFFFFFFFFFFFFE0FFULL);
        return;
    }

    if (egfield_w7_status_u8(0x330) != 0U) {
        egfield_w7_status_set_u8(0x330, (u8)(egfield_w7_status_u8(0x330) - 1U));
    }

    flags = egfield_w7_status_u64(0x160);
    if ((flags & 0x1F00ULL) != 0ULL) {
        u32 color_idx = (u32)((flags >> 13) & 0x7U);
        u32 rem_cnt = (u32)(((flags >> 8) & 0x1FU) - 1U) & 0x1FU;
        egfield_w7_status_set_u64(0x160, (flags & 0xFFFFFFFFFFFFE0FFULL) | ((u64)rem_cnt << 8));
        player->rgb_100[0] = g_egfield_w7_crest_glow_colors[color_idx].r;
        player->rgb_100[1] = g_egfield_w7_crest_glow_colors[color_idx].g;
        player->rgb_100[2] = g_egfield_w7_crest_glow_colors[color_idx].b;
        return;
    }

    active = g_egcore_party_status[0] & 1U;
    s0 = egfield_w7_party_u16(0x60 + (s32)(active << 1));
    s1 = egfield_w7_party_u16(0x64 + (s32)(active << 1));
    if (s0 != 0U && slot_phase == 0U) {
        chosen = 0;
    }

    if (s1 != 0U) {
        egfield_w7_status_set_f32(0x04, egfield_w7_status_f32(0x04) * 0.5f);
        egfield_w7_status_set_f32(0x08, egfield_w7_status_f32(0x08) * 0.5f);
        egfield_w7_status_set_f32(0x14, egfield_w7_status_f32(0x14) * 0.5f);
        if (slot_phase == 1U) {
            chosen = 1;
        }
    }

    s2 = egfield_w7_party_u16(0x68 + (s32)(active << 1));
    if (s2 != 0U && slot_phase == 2U) {
        chosen = 2;
    }

    s3 = egfield_w7_party_u16(0x6C + (s32)(active << 1));
    if (s3 != 0U && slot_phase == 3U) {
        chosen = 3;
    }

    if (chosen != -1) {
        const EgFieldW7Color3 *crest = &egfield_w7_crest_colors_b()[chosen];
        f32 sin_base = sinf((f32)pulse_step * g_egfield_w7_pulse_phase_step);
        f32 mr = ((crest->r - 128.0f) * sinf(sin_base) * g_egfield_w7_pulse_color_scale) + 128.0f;
        f32 mg;
        f32 mb;

        player->rgb_100[0] = mr;
        mg = ((crest->g - 128.0f) * sinf(sin_base) * g_egfield_w7_pulse_color_scale) + 128.0f;
        player->rgb_100[1] = mg;
        mb = ((crest->b - 128.0f) * sinf(sin_base) * g_egfield_w7_pulse_color_scale) + 128.0f;
        player->rgb_100[2] = mb;

        if (player->crest_active_2bc == 0U) {
            egfield_w7_status_set_u8(0x330, 6U);
            player->crest_active_2bc = 1U;
            egfield_w7_status_set_f32(0x360, crest->r);
            egfield_w7_status_set_f32(0x364, crest->g);
            egfield_w7_status_set_f32(0x368, crest->b);
            egfield_w7_status_set_f32(0x36C, 120.0f);
            egfield_w7_status_set_s64(0x338, 0x48);
        }
    }

    active = g_egcore_party_status[0] & 1U;
    if (egfield_w7_party_u16(0x60 + (s32)(active << 1)) == 0U &&
        egfield_w7_party_u16(0x64 + (s32)(active << 1)) == 0U &&
        egfield_w7_party_u16(0x68 + (s32)(active << 1)) == 0U &&
        egfield_w7_party_u16(0x6C + (s32)(active << 1)) == 0U) {
        player->crest_active_2bc = 0U;
    }
}

void EgField_InitPlayerSpawnAndScene(void) {
    EgFieldW7ActorBody *player = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    EgFieldW7ActorBody *cam = egfield_w7_actor_from_bytes(g_egboot_active_camera_node);
    u32 area = (u32)g_eganim_default_area;
    u32 spawn_idx;
    s32 locked_target;
    s32 reward;
    u32 active;
    s32 state_val;

    if (area == 0U) {
        area = g_egequip_env_state[0x90];
    }

    spawn_idx = (u32)(g_egcombat_prev_menu_state / 100);
    locked_target = g_egequip_locked_target_id;
    reward = g_egequip_reward_table;

    if (locked_target != -1 && reward != 0x23) {
        const EgFieldW7ActorBody *target = egfield_w7_entity_b_at(locked_target);
        f32 angle = target->rot_y;

        player->x = target->x - (sinf(angle) * g_egfield_w7_lockon_spawn_dist);
        player->y = target->y;
        player->z = target->z - (CRT__cosf(angle) * g_egfield_w7_lockon_spawn_dist);
        player->w = 1.0f;
        player->rot_x = 0U;
        player->rot_y = EgUtil_WrapAngle(angle);
        player->rot_z = 0U;
        player->scale_w = 1.0f;
        g_egequip_locked_target_id = -1;
    } else {
        const EgFieldW7EnvEntry *entries = egfield_w7_env_entries();
        s32 idx = 0;

        while (idx < 4) {
            if (entries[idx].area_id == area && entries[idx].spawn_id == spawn_idx) {
                egfield_w7_copy_vec4(egfield_w7_actor_vec4(player, 0), &entries[idx].pos);
                player->scale_w = 1.0f;
                player->y = entries[idx].pos.y;
                player->z = entries[idx].pos.z;
                player->rot_y = entries[idx].angle_deg * g_egfield_w7_deg_to_rad_a;
                player->w = 1.0f;
                player->rot_x = 0U;
                player->rot_z = 0U;
                player->x = entries[idx].pos.x;
                break;
            }
            if (reward != 0x23) {
                idx += 1;
            }
            entries += 1;
        }

        if (idx == 4) {
            const EgFieldW7EnvEntry *fallback = egfield_w7_env_entries();
            egfield_w7_copy_vec4(egfield_w7_actor_vec4(player, 0), &fallback->pos);
            player->scale_w = 1.0f;
            player->x = fallback->pos.x;
            player->y = fallback->pos.y;
            player->z = fallback->pos.z;
            player->rot_y = fallback->angle_deg * g_egfield_w7_deg_to_rad_b;
            player->w = 1.0f;
            player->rot_x = 0U;
            player->rot_z = 0U;
        }
    }

    egfield_w7_copy_vec4(&player->prev_pos, egfield_w7_actor_vec4(player, 0));
    player->range_2a8 = g_egfield_w7_spawn_cull_max;
    player->range_2ac = 700.0f;
    player->range_2b0 = 250.0f;
    player->range_2b4 = g_egfield_w7_spawn_cull_mid;
    player->timer_2a6 = player->timer_2a0;
    player->dead_flag_143 = 0U;
    player->param_148 = 0U;
    player->gif_render_mode_13f = 0U;
    player->culled_flag_142 = 0U;
    egfield_w7_zero_words_at(g_egfield_spawn_pos, 0x150, 0x0CU);

    player->state_2ba = 0U;
    player->state_2b8 = 0U;
    active = g_egcore_party_status[0] & 1U;
    if (egfield_w7_party_u16(0x60 + (s32)(active << 1)) != 0U ||
        egfield_w7_party_u16(0x64 + (s32)(active << 1)) != 0U ||
        egfield_w7_party_u16(0x68 + (s32)(active << 1)) != 0U ||
        egfield_w7_party_u16(0x6C + (s32)(active << 1)) != 0U) {
        player->crest_active_2bc = 1U;
    }

    egfield_w7_zero_words_at(g_egboot_active_camera_node, 0, 0x10U);
    player->probe_y_1a4 = player->y;
    EgBoot_MarkSceneNodesDirty();
    EgField_ProcessActorCollision(player);
    if (cam->x != 0.0f) {
        player->y = player->probe_y_1a4;
    }
    EgBoot_UpdateSceneNodeVisibility();

    egfield_w7_zero_words_ptr(egfield_w7_status_ptr(0), 0xDCU);
    egfield_w7_status_set_f32(0x04, 50.0f);
    egfield_w7_status_set_f32(0x08, 100.0f);
    egfield_w7_status_set_f32(0x0C, g_egfield_w7_deg_to_rad_c);
    egfield_w7_status_set_f32(0x48, player->rot_y);
    egfield_w7_status_set_f32(0x44, player->rot_y);
    egfield_w7_status_set_u8(0x40, 0U);
    egfield_w7_update_model_matrix(g_egfield_spawn_pos);

    state_val = g_egequip_default_state_id - 0x3C;
    egfield_w7_status_set_u8(0x1C6, 0xFFU);
    egfield_w7_status_set_f32(0x148, g_egfield_w7_floor_sentinel_init);
    egfield_w7_status_set_s32(0x1C, state_val);
    egfield_w7_status_set_s32(0x18, state_val);
    egfield_w7_status_set_u8(0x70, 0xFFU);
}

void EgField_DrawWarpRingAndDialogWindow(void) {
    u8 ring_timer = egfield_w7_status_u8(0x330);
    s8 line_count;
    u8 col_count;

    if (ring_timer != 0U) {
        f32 phase = (g_egfield_w7_ring_angle_pi / (f32)egfield_w7_status_u8(0x320)) * (f32)ring_timer;
        egfield_w7_status_set_f32(0x36C, (f32)(CRT__sin((f64)phase) * 120.0));
        EgBoot_SubmitSpriteOverlayGif(egfield_w7_status_ptr(0x330));
    }

    if (egfield_w7_status_u8(0x298) == 0U) {
        line_count = (s8)egfield_w7_status_u8(0x211);
        if (line_count < 4 && egfield_w7_status_u8(0x210) == 0U) {
            return;
        }
        col_count = egfield_w7_status_u8(0x213);
        if (col_count == 0U) {
            return;
        }
        EgAnim_DrawMenuWindowFrame(0x130 - ((s32)col_count * 7), 0xC8 - (line_count / 2), ((s32)col_count * 0x0E) + 0x20, line_count);
        if ((s8)egfield_w7_status_u8(0x211) == 0x18) {
            u8 c2 = egfield_w7_status_u8(0x213);
            EgAnim_DrawTextGrid(egfield_w7_status_ptr(0x220), egfield_w7_status_ptr(0x270), 0x140 - ((s32)c2 * 7), 0xC0, 0x20, 1, (s32)c2);
        }
    } else {
        line_count = (s8)egfield_w7_status_u8(0x299);
        col_count = egfield_w7_status_u8(0x29B);
        if (col_count == 0U) {
            return;
        }
        EgAnim_DrawMenuWindowFrame(0x130 - ((s32)col_count * 7), 0xC8 - (line_count / 2), ((s32)col_count * 0x0E) + 0x20, line_count);
        if ((s8)egfield_w7_status_u8(0x299) == 0x18) {
            u8 c2 = egfield_w7_status_u8(0x29B);
            EgAnim_DrawTextGrid(egfield_w7_status_ptr(0x2A8), egfield_w7_status_ptr(0x2F8), 0x140 - ((s32)c2 * 7), 0xC0, 0x20, 1, (s32)c2);
        }
    }
}

void EgField_ResolveFloorAndPlatformTargets(struct EgFieldActor *actor_ptr) {
    EgFieldW7ActorBody *actor = egfield_w7_actor_from_opaque(actor_ptr);
    EgFieldW7ContactWork *contact = egfield_w7_contact_of(actor);
    EgFieldW7PushImpulses *impulses = egfield_w7_impulses();
    u8 count = impulses->count_00;
    s32 step_idx = -1;
    f32 best_step_y = g_egfield_w7_floor_max_init;
    s32 above_idx = -1;
    s32 below_idx = -1;
    f32 best_below_y = g_egfield_w7_ceil_min_init;
    f32 best_above_y = g_egfield_w7_floor_above_init;
    u32 surf_attr = 0U;
    s32 i;
    s32 chosen_idx;
    f32 chosen_y;

    for (i = 0; i < (s32)count; i += 1) {
        if (0.0f <= impulses->hit_w[i]) {
            f32 cand_y = impulses->hit_y[i];
            if (cand_y < (actor->y - 250.0f) && best_step_y < cand_y) {
                step_idx = i;
                best_step_y = cand_y;
            }
        }
    }

    contact->gauge_hit_1e = 0U;
    contact->plat_hit_1f = 0U;
    contact->ground_state_13 = 0U;
    count = impulses->count_00;

    for (i = 0; i < (s32)count; i += 1) {
        f32 cand_y;
        u8 tag;
        u32 surf_flags = 0U;
        EgFieldW7ActorBody *hit_actor;

        if (0.0f < impulses->hit_w[i]) {
            continue;
        }

        tag = impulses->tag_flags[i];
        if (tag != 0x80U) {
            hit_actor = impulses->hit_actors[i];
            if (hit_actor->state_141 == 2U) {
                const EgFieldW7HitRigProps *props = egfield_w7_hit_rig(hit_actor)->properties;
                surf_flags = props->flags_2b;
                if ((surf_flags & 1U) != 0U) {
                    f32 plat_y = impulses->hit_y[i];
                    contact->plat_hit_1f = 1U;
                    contact->plat_surface_y = plat_y;
                    if (plat_y < (actor->y - actor->range_2a8)) {
                        contact->plat_hit_1f = 2U;
                    }
                }

                if ((surf_flags & 8U) == 0U || egfield_w7_status_u8(3) == 0U) {
                    if ((surf_flags & 2U) != 0U && impulses->hit_y[i] <= actor->y) {
                        contact->ground_state_13 = 2U;
                    }
                    if ((surf_flags & 4U) != 0U && props->mode_half_22 != 0 && props->interval_95 != 0 &&
                        ((u32)g_egequip_default_state_id % props->interval_95) == 0U &&
                        impulses->hit_y[i] <= actor->y) {
                        egfield_w7_submit_render_3d(hit_actor, actor);
                    }
                }

                if ((surf_flags & 1U) != 0U && impulses->hit_y[i] <= (actor->y - actor->range_2a8)) {
                    contact->ground_state_13 = 3U;
                }
            }
        }

        cand_y = impulses->hit_y[i];
        if (cand_y < best_step_y) {
            continue;
        }

        hit_actor = impulses->hit_actors[i];
        if (hit_actor->state_141 == 1U) {
            surf_attr = g_egequip_env_surface_attr;
        } else if (hit_actor->state_141 == 2U) {
            surf_attr = egfield_w7_hit_rig(hit_actor)->properties->attr_94;
        }

        if ((surf_attr & 4U) != 0U) {
            contact->gauge_hit_1e = (u8)egfield_w7_check_gauge(actor, cand_y, actor->range_2a8);
        }

        if ((surf_flags & 1U) == 0U) {
            if (cand_y < actor->y) {
                if (best_below_y < cand_y) {
                    below_idx = i;
                    best_below_y = cand_y;
                }
            } else {
                if (cand_y < best_above_y) {
                    above_idx = i;
                    best_above_y = cand_y;
                }
            }
        }
    }

    contact->ceil_clamp_10 = 0U;
    if (best_above_y == g_egfield_w7_floor_above_sentinel) {
        above_idx = -1;
        best_above_y = actor->y + 4000.0f;
    }

    if (actor->hit_scale < best_below_y || (actor->y - best_below_y) <= actor->range_2a8) {
        chosen_y = best_below_y;
        chosen_idx = below_idx;
    } else {
        chosen_idx = above_idx;
        chosen_y = best_above_y;
        if (chosen_idx == -1) {
            contact->ceil_clamp_10 = 1U;
        }
    }

    contact->floor_y = chosen_y;
    if (chosen_idx == -1) {
        contact->ground_state_13 = 1U;
        contact->floor_normal_14 = 1.0f;
        contact->floor_actor = NULL;
    } else {
        EgFieldW7ActorBody *hit_actor = impulses->hit_actors[chosen_idx];

        contact->prev_floor_actor = contact->floor_actor;
        contact->floor_actor = hit_actor;
        contact->plat_x = hit_actor->x;
        contact->plat_y = hit_actor->y;
        contact->plat_z = hit_actor->z;
        contact->plat_rot_y = hit_actor->rot_y;
        contact->floor_normal_14 = impulses->hit_w[chosen_idx];

        if (hit_actor->state_141 == 2U) {
            const EgFieldW7HitRigProps *props;

            if (-30.0f < (actor->y - chosen_y)) {
                u64 hf = hit_actor->flags_1f0;
                u64 nibble = hf & 0x00000F0000000000ULL;
                if (nibble != 0ULL) {
                    u32 state_id = (u32)g_egequip_default_state_id;
                    if (nibble == 0x0000010000000000ULL && hit_actor->timer_1f8 < (state_id - 1U)) {
                        hit_actor->flags_1f0 = (hf & 0xFFFFF0FFFFFFFFFFULL) | 0x0000020000000000ULL;
                    }
                    hit_actor->timer_1f8 = state_id;
                }
            }

            props = egfield_w7_hit_rig(hit_actor)->properties;
            if (props->hit_surface_enabled_05 != 0U && actor->y == chosen_y) {
                EgFieldW7Vec4 hit_pos;
                egfield_w7_copy_vec4(&hit_pos, egfield_w7_actor_vec4(hit_actor, 0));
                hit_pos.y += egfield_w7_props_scale(props) * hit_actor->hit_scale;
                egfield_w7_apply_damage(hit_actor, -1, &hit_pos);
            }
        }
    }

    if (g_egfield_grid_max_y <= actor->y) {
        contact->ground_state_13 = 1U;
    }

    if (step_idx == -1) {
        contact->step_actor = NULL;
        contact->step_y = g_egfield_w7_floor_below_fallback;
    } else {
        contact->step_actor = impulses->hit_actors[step_idx];
        contact->step_y = impulses->hit_y[step_idx];
    }
}

void EgField_RebuildAllPlayerRenderSlots(void) {
    EgFieldW7ActorBody *p0 = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    EgFieldW7ActorBody *p1 = egfield_w7_actor_from_bytes(g_egboot_root_scene_node);
    EgFieldW7Vec4 unit_vec;
    EgFieldW7Vec4 p0_pos;
    EgFieldW7Vec4 p0_rot;
    EgFieldW7Vec4 p1_pos;
    EgFieldW7Vec4 p1_rot;
    u32 *saved_pool;
    void *saved_slice;
    s32 p1_slots[10];
    s32 p0_slots[10];
    s32 i;
    u32 active;
    u16 old_timer;

    egfield_w7_copy_vec4(&unit_vec, &g_egfield_w7_unit_scale_vec4);
    saved_pool = g_egcore_draw_pool_cursor;
    saved_slice = g_egcore_draw_slice_cursor;

    if (g_egworld_w6_bgm_active_flag != 0) {
        EgWorld_StopBgmStream();
    }

    egfield_w7_clear_obj_slots(g_egfield_spawn_pos);
    egfield_w7_clear_obj_slots(g_egboot_root_scene_node);

    for (i = 0; i < 10; i += 1) {
        egfield_w7_clear_owner_fx(g_egfield_spawn_pos, &g_egfield_player_rigs[i]);
    }
    for (i = 0; i < 10; i += 1) {
        egfield_w7_clear_owner_fx(g_egboot_root_scene_node, &g_egrender_secondary_templates[i]);
    }

    if (g_egfield_warp_sound_handle != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_warp_sound_handle);
    }
    if (g_egfield_guard_effect_id != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_guard_effect_id);
    }
    if (g_egfield_w7_equip_sound_handle_10 != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_w7_equip_sound_handle_10);
    }
    if (g_egfield_w7_equip_sound_handle_14 != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_w7_equip_sound_handle_14);
    }
    if (g_egfield_w7_equip_sound_handle_18 != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_w7_equip_sound_handle_18);
    }

    egfield_w7_copy_vec4(&p0_pos, egfield_w7_actor_vec4(p0, 0x00));
    egfield_w7_copy_vec4(&p1_pos, egfield_w7_actor_vec4(p1, 0x00));
    egfield_w7_copy_vec4(&p0_rot, egfield_w7_actor_vec4(p0, 0x20));
    egfield_w7_copy_vec4(&p1_rot, egfield_w7_actor_vec4(p1, 0x20));

    egfield_w7_swap_words_at(g_egfield_spawn_pos, g_egboot_root_scene_node, 0x190, 4U);
    egfield_w7_zero_words_at(g_egfield_spawn_pos, 0x180, 4U);
    egfield_w7_zero_words_at(g_egboot_root_scene_node, 0x180, 4U);

    for (i = 0; i < 10; i += 1) {
        s32 slot0 = (s32)g_egfield_player_rigs[i].item_id;
        s32 slot1 = (s32)g_egrender_secondary_templates[i].item_id;

        p0_slots[i] = -1;
        p1_slots[i] = -1;

        if (slot0 == 0x63) {
            p0_slots[i] = slot0;
        } else if (slot0 != 0xFF && g_egfield_player_rigs[i].slice_a0 != 0U) {
            p0_slots[i] = slot0;
            if (i == 5) {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[5], -0x400, -0x20);
            } else {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[i], -0x400, 0);
            }
        }

        if (slot1 == 0x63) {
            p1_slots[i] = slot1;
        } else if (slot1 != 0xFF && g_egrender_secondary_templates[i].slice_a0 != 0U) {
            p1_slots[i] = slot1;
            if (i == 5) {
                egfield_w7_scroll_uv(&g_egrender_secondary_templates[5], -0x400, -0x360);
            } else {
                egfield_w7_scroll_uv(&g_egrender_secondary_templates[i], -0x400, -0x340);
            }
        }
    }

    EgBoot_CopyGsVramImage(0x3B40, 0, 0, 0x40, 0x40, 0x1A40, 0, 0, 0);
    EgBoot_CopyGsVramImage(0x3E80, 0, 0, 0x40, 0x40, 0x3B40, 0, 0, 0);
    EgBoot_CopyGsVramImage(0x1A40, 0, 0, 0x40, 0x40, 0x3E80, 0, 0, 0);

    Memory_SwapWords(g_egmenu_w6_equip_bg_tex, g_egfield_w7_equip_tex_bank_b0, 0xE000U);
    Memory_SwapWords(g_egfield_w7_equip_tex_bank_a0, g_egfield_w7_equip_tex_bank_c0, 0x2000U);
    Memory_SwapWords(g_egfield_w7_equip_tex_bank_a1, g_egfield_w7_equip_tex_bank_c1, 0x2000U);

    for (i = 9; i >= 0; i -= 1) {
        Memory_SwapWords(
            g_egcombat_queue_x_offsets[i],
            g_egcombat_queue_alt_x_offsets[i],
            egfield_w7_ptr_word_diff(g_egcombat_queue_x_offsets[i + 1], g_egcombat_queue_x_offsets[i])
        );
        Memory_SwapWords(
            egfield_w7_u32_ptr(g_egcombat_queue_offsets[i]),
            egfield_w7_u32_ptr(g_egcombat_queue_alt_offsets[i]),
            egfield_w7_ptr_word_diff(g_egcombat_queue_offsets[i + 1], g_egcombat_queue_offsets[i])
        );
        EgCombat_SwapQueueBankPair(i);

        if (i == 9) {
            s32 p1_slot = p1_slots[9];
            s32 p0_slot = p0_slots[9];

            egfield_w7_zero_words_ptr(&g_egfield_equip_slots[9], 0x54U);
            egfield_w7_zero_words_ptr(&g_egfield_player_rigs[9], 0x10U);

            if (p1_slot != -1) {
                u32 mesh_words;
                g_egcore_draw_pool_cursor = g_egcombat_queue_x_offsets[9];
                g_egcore_draw_slice_cursor = g_egcombat_queue_offsets[9];
                FlushCache(0);
                active = g_egcore_party_status[0] & 1U;
                mesh_words = egfield_w7_mesh_entry_words((u32)(p1_slot + 900), active);
                if (mesh_words != 0U) {
                    EgWorld_ReloadSoundHandleBank(&g_egfield_warp_sound_handle, g_egcore_draw_pool_cursor, 0x5010U);
                    EgWorld_PollAndReleaseActiveVoice(1);
                    active = g_egcore_party_status[0] & 1U;
                    mesh_words = egfield_w7_mesh_entry_words((u32)(p1_slot + 900), active);
                    g_egcore_draw_pool_cursor = egfield_w7_advance_pool_bytes(g_egcore_draw_pool_cursor, mesh_words << 11);
                }

                EgCore_InitDrawSlot(&g_egfield_player_rigs[9], 0, p1_slot, 9);
                egfield_w7_scroll_uv(&g_egfield_player_rigs[9], 0x400, 0);
                active = g_egcore_party_status[0] & 1U;
                g_egfield_player_rigs[9].tex_bank = g_egmenu_w6_equip_bg_tex;
                g_egfield_player_rigs[9].inv_entry = g_egscript_inventory_blocks[((900 + p1_slot) * 2) + (s32)active];
                g_egfield_player_rigs[9].attach_data = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
                g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, g_egcore_draw_pool_cursor[0] + 4U);
                EgMenu_InitActionTimeline(egfield_w7_actor_attach_slot(g_egfield_spawn_pos, 9), g_egfield_player_rigs[9].attach_data);
                EgField_SyncRenderSlotQueue(0, 9);
                EgCore_InitEntitySlot(&g_egfield_equip_slots[9], &g_egfield_player_rigs[9], 0, &p0_pos, &p0_rot, &unit_vec);
                egfield_w7_set_equip_callbacks(&g_egfield_equip_slots[9], p0);
            }

            egfield_w7_zero_words_ptr(&g_egmenu_alt_sub_entities[9], 0x54U);
            egfield_w7_zero_words_ptr(&g_egrender_secondary_templates[9], 0x10U);
            if (p0_slot != -1) {
                u32 mesh_words;
                g_egcore_draw_pool_cursor = g_egcombat_queue_alt_x_offsets[9];
                g_egcore_draw_slice_cursor = g_egcombat_queue_alt_offsets[9];
                FlushCache(0);
                active = g_egcore_party_status[0] & 1U;
                mesh_words = egfield_w7_mesh_entry_words((u32)(p0_slot + 900), active);
                if (mesh_words != 0U) {
                    g_egcore_draw_pool_cursor = egfield_w7_advance_pool_bytes(g_egcore_draw_pool_cursor, mesh_words << 11);
                }

                EgCore_InitDrawSlot(&g_egrender_secondary_templates[9], 0, p0_slot, 9);
                egfield_w7_scroll_uv(&g_egrender_secondary_templates[9], 0x400, 0x340);
                active = g_egcore_party_status[0] & 1U;
                g_egrender_secondary_templates[9].tex_bank = g_egfield_w7_equip_tex_bank_b0;
                g_egrender_secondary_templates[9].inv_entry = g_egscript_inventory_blocks[((900 + p0_slot) * 2) + (s32)active];
                g_egrender_secondary_templates[9].attach_data = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
                g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, g_egcore_draw_pool_cursor[0] + 4U);
                EgMenu_InitActionTimeline(egfield_w7_actor_attach_slot(g_egboot_root_scene_node, 9), g_egrender_secondary_templates[9].attach_data);
                EgField_SyncRenderSlotQueue(1, 9);
                EgCore_InitEntitySlot(&g_egmenu_alt_sub_entities[9], &g_egrender_secondary_templates[9], 0, &p1_pos, &p1_rot, &unit_vec);
                egfield_w7_set_equip_callbacks(&g_egmenu_alt_sub_entities[9], p1);
            }
        } else {
            s32 p1_slot = p1_slots[i];
            s32 p0_slot = p0_slots[i];

            egfield_w7_zero_words_ptr(&g_egfield_equip_slots[i], 0x54U);
            egfield_w7_zero_words_ptr(&g_egfield_player_rigs[i], 0x10U);

            if (p1_slot == 0xFF) {
                egfield_w7_zero_words_ptr(&g_egfield_equip_slots[i], 0x54U);
                egfield_w7_zero_words_ptr(&g_egfield_player_rigs[i], 0x10U);
                g_egfield_equip_slots[i].rig_part = NULL;
                g_egfield_player_rigs[i].item_id = (s16)p1_slot;
                g_egfield_player_rigs[i].inv_entry = NULL;
            } else if (i == 7 && p1_slot == 0x63) {
                egfield_w7_zero_words_ptr(&g_egfield_equip_slots[14], 0x54U);
                egfield_w7_zero_words_ptr(&g_egfield_player_rigs[7], 0x10U);
                active = g_egcore_party_status[0] & 1U;
                g_egfield_equip_slots[14].rig_part = &g_egfield_player_rigs[7];
                g_egfield_player_rigs[7].item_id = (s16)p1_slot;
                g_egfield_player_rigs[7].inv_entry = g_egscript_inventory_blocks[((700 + p1_slot) * 2) + (s32)active];
            } else if (p1_slot != -1) {
                s32 bank_slot = (i == 5) ? 0 : i;
                u32 mesh_words;

                g_egcore_draw_pool_cursor = g_egcombat_queue_x_offsets[i];
                g_egcore_draw_slice_cursor = g_egcombat_queue_offsets[i];
                FlushCache(0);
                active = g_egcore_party_status[0] & 1U;
                mesh_words = egfield_w7_mesh_entry_words((u32)((bank_slot * 100) + p1_slot), active);
                if (mesh_words != 0U) {
                    if (i != 5) {
                        u32 sound_bank = (i == 0) ? 0x69010U : ((i < 4) ? 0x78010U : 0x7D010U);
                        EgWorld_ReloadSoundHandleBank(egfield_w7_sound_handle_for_slot(i), g_egcore_draw_pool_cursor, sound_bank);
                        EgWorld_PollAndReleaseActiveVoice(1);
                    }
                    active = g_egcore_party_status[0] & 1U;
                    mesh_words = egfield_w7_mesh_entry_words((u32)((bank_slot * 100) + p1_slot), active);
                    g_egcore_draw_pool_cursor = egfield_w7_advance_pool_bytes(g_egcore_draw_pool_cursor, mesh_words << 11);
                }

                EgCore_InitDrawSlot(&g_egfield_player_rigs[i], 6, p1_slot, i);
                if (i == 5) {
                    egfield_w7_scroll_uv(&g_egfield_player_rigs[5], 0x400, 0x20);
                } else {
                    egfield_w7_scroll_uv(&g_egfield_player_rigs[i], 0x400, 0);
                }

                active = g_egcore_party_status[0] & 1U;
                g_egfield_player_rigs[i].inv_entry = g_egscript_inventory_blocks[(((i * 100) + p1_slot) * 2) + (s32)active];
                if (i == 0) {
                    g_egfield_player_rigs[0].tex_bank = g_egfield_w7_equip_tex_bank_a1;
                } else if (i == 5) {
                    g_egfield_player_rigs[5].tex_bank = g_egfield_w7_equip_tex_bank_a0;
                }
                if (i != 4) {
                    EgField_AllocBoneTrackLinks(0, &g_egfield_player_rigs[i], active);
                }
                g_egfield_player_rigs[i].attach_data = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
                g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, g_egcore_draw_pool_cursor[0] + 4U);
                EgMenu_InitActionTimeline(egfield_w7_actor_attach_slot(g_egfield_spawn_pos, i), g_egfield_player_rigs[i].attach_data);
                EgField_SyncRenderSlotQueue(0, i);
                EgCore_InitEntitySlot(&g_egfield_equip_slots[i], &g_egfield_player_rigs[i], 6, &p0_pos, &p0_rot, &unit_vec);
                egfield_w7_set_equip_callbacks(&g_egfield_equip_slots[i], p0);
            } else {
                egfield_w7_set_equip_callbacks(&g_egfield_equip_slots[i], p0);
            }

            if (p1_slot != 0xFF && !(i == 7 && p1_slot == 0x63)) {
                egfield_w7_zero_words_ptr(&g_egmenu_alt_sub_entities[i], 0x54U);
                egfield_w7_zero_words_ptr(&g_egrender_secondary_templates[i], 0x10U);

                if (p0_slot == 0xFF) {
                    egfield_w7_zero_words_ptr(&g_egmenu_alt_sub_entities[i], 0x54U);
                    egfield_w7_zero_words_ptr(&g_egrender_secondary_templates[i], 0x10U);
                    g_egmenu_alt_sub_entities[i].rig_part = NULL;
                    g_egrender_secondary_templates[i].item_id = (s16)p0_slot;
                    g_egrender_secondary_templates[i].inv_entry = NULL;
                } else if (i == 7 && p0_slot == 0x63) {
                    egfield_w7_zero_words_ptr(&g_egmenu_alt_sub_entities[14], 0x54U);
                    egfield_w7_zero_words_ptr(&g_egrender_secondary_templates[7], 0x10U);
                    active = g_egcore_party_status[0] & 1U;
                    g_egmenu_alt_sub_entities[14].rig_part = &g_egrender_secondary_templates[7];
                    g_egrender_secondary_templates[7].item_id = (s16)p0_slot;
                    g_egrender_secondary_templates[7].inv_entry = g_egscript_inventory_blocks[((700 + p0_slot) * 2) + (s32)active];
                } else if (p0_slot != -1) {
                    s32 bank_slot = (i == 5) ? 0 : i;
                    u32 mesh_words;

                    g_egcore_draw_pool_cursor = g_egcombat_queue_alt_x_offsets[i];
                    g_egcore_draw_slice_cursor = g_egcombat_queue_alt_offsets[i];
                    FlushCache(0);
                    active = g_egcore_party_status[0] & 1U;
                    mesh_words = egfield_w7_mesh_entry_words((u32)((bank_slot * 100) + p0_slot), active);
                    if (mesh_words != 0U) {
                        g_egcore_draw_pool_cursor = egfield_w7_advance_pool_bytes(g_egcore_draw_pool_cursor, mesh_words << 11);
                    }

                    EgCore_InitDrawSlot(&g_egrender_secondary_templates[i], 6, p0_slot, i);
                    if (i == 5) {
                        egfield_w7_scroll_uv(&g_egrender_secondary_templates[5], 0x400, 0x360);
                    } else {
                        egfield_w7_scroll_uv(&g_egrender_secondary_templates[i], 0x400, 0x340);
                    }

                    active = g_egcore_party_status[0] & 1U;
                    g_egrender_secondary_templates[i].inv_entry = g_egscript_inventory_blocks[(((i * 100) + p0_slot) * 2) + (s32)active];
                    if (i == 0) {
                        g_egrender_secondary_templates[0].tex_bank = g_egfield_w7_equip_tex_bank_c1;
                    } else if (i == 5) {
                        g_egrender_secondary_templates[5].tex_bank = g_egfield_w7_equip_tex_bank_c0;
                    }
                    if (i != 4) {
                        EgField_AllocBoneTrackLinks(1, &g_egrender_secondary_templates[i], active);
                    }
                    g_egrender_secondary_templates[i].attach_data = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
                    g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, g_egcore_draw_pool_cursor[0] + 4U);
                    EgMenu_InitActionTimeline(egfield_w7_actor_attach_slot(g_egboot_root_scene_node, i), g_egrender_secondary_templates[i].attach_data);
                    EgField_SyncRenderSlotQueue(1, i);
                    EgCore_InitEntitySlot(&g_egmenu_alt_sub_entities[i], &g_egrender_secondary_templates[i], 6, &p1_pos, &p1_rot, &unit_vec);
                    egfield_w7_set_equip_callbacks(&g_egmenu_alt_sub_entities[i], p1);
                } else {
                    egfield_w7_set_equip_callbacks(&g_egmenu_alt_sub_entities[i], p1);
                }
            }
        }
    }

    active = g_egcore_party_status[0] & 1U;
    for (i = 0; i < 10; i += 1) {
        s32 val_a = g_egfield_w7_equip_slot_id_remaps[((s32)active * 11) + i];
        s32 val_b = g_egfield_w7_equip_slot_id_remaps[(((s32)(active ^ 1U)) * 11) + i];
        EgField_RemapActorLookupPair(val_a, val_b);
    }

    old_timer = p0->timer_2a0;
    egfield_w7_hud_set_u16(0x40 + (s32)(active << 1), old_timer);
    g_egcore_party_status[0] = (g_egcore_party_status[0] & ~1U) | (active ^ 1U);
    p0->timer_2a0 = egfield_w7_hud_u16(0x40 + (s32)((g_egcore_party_status[0] & 1U) << 1));

    EgAnim_RecalcPartyEquipStats();
    EgMenu_RebuildPlayer0BaseEquipSlots();
    EgMenu_RebuildPlayer1BaseEquipSlots();
    egfield_w7_assign_obj_slots(g_egfield_spawn_pos);
    egfield_w7_assign_obj_slots(g_egboot_root_scene_node);
    egfield_w7_update_model_matrix(g_egfield_spawn_pos);
    egfield_w7_update_model_matrix(g_egboot_root_scene_node);

    g_egcore_draw_pool_cursor = saved_pool;
    g_egcore_draw_slice_cursor = saved_slice;
}

void EgField_RebuildActiveEquipRenderSlots(void) {
    EgFieldW7ActorBody *p0 = egfield_w7_actor_from_bytes(g_egfield_spawn_pos);
    EgFieldW7Vec4 unit_vec;
    EgFieldW7Vec4 pos_buf = {0};
    EgFieldW7Vec4 rot_buf = {0};
    u32 *saved_pool;
    void *saved_slice;
    s32 slot_ids[6];
    u32 slot_flags[6];
    s32 i;
    u32 active;

    for (i = 0; i < 6; i += 1) {
        slot_ids[i] = 0;
        slot_flags[i] = 0U;
    }

    egfield_w7_copy_vec4(&unit_vec, &g_egfield_w7_unit_scale_vec4);
    saved_pool = g_egcore_draw_pool_cursor;
    saved_slice = g_egcore_draw_slice_cursor;

    if (g_egworld_w6_bgm_active_flag != 0) {
        EgWorld_StopBgmStream();
    }

    egfield_w7_clear_obj_slots(g_egfield_spawn_pos);

    for (i = 0; i < 10; i += 1) {
        egfield_w7_clear_owner_fx(g_egfield_spawn_pos, &g_egfield_player_rigs[i]);
    }

    if (g_egfield_guard_effect_id != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_guard_effect_id);
    }
    if (g_egfield_w7_equip_sound_handle_14 != 100) {
        EgWorld_StopAndReleaseSoundHandle(&g_egfield_w7_equip_sound_handle_14);
    }

    EgScript_TriggerSideCompletion();

    for (i = 0; i < 6; i += 5) {
        if (g_egfield_player_rigs[i].slice_a0 != 0U) {
            s32 dst_idx = 5 - i;
            active = g_egcore_party_status[0] & 1U;
            slot_ids[dst_idx] = (s32)g_egfield_player_rigs[i].item_id;
            slot_flags[dst_idx] = g_eganim_overlay_bank_slots[(active << 3) + (u32)i];
            if (i == 5) {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[5], -0x400, -0x20);
            } else {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[i], -0x400, 0);
            }
        }
    }

    EgBoot_CopyGsVramImage(0x3B40, 0, 0, 0x20, 0x10, 0x1A40, 0, 0, 0);
    EgBoot_CopyGsVramImage(0x3B60, 0, 0, 0x20, 0x10, 0x3B40, 0, 0, 0);
    EgBoot_CopyGsVramImage(0x1A40, 0, 0, 0x20, 0x10, 0x3B60, 0, 0, 0);

    Memory_SwapWords(g_egfield_w7_equip_tex_bank_a0, g_egfield_w7_equip_tex_bank_a1, 0x2000U);
    Memory_SwapWords(
        g_egcombat_queue_x_offsets[0],
        g_egcombat_queue_x_offsets[5],
        egfield_w7_ptr_word_diff(g_egcombat_queue_x_offsets[1], g_egcombat_queue_x_offsets[0])
    );
    Memory_SwapWords(
        egfield_w7_u32_ptr(g_egcombat_queue_offsets[0]),
        egfield_w7_u32_ptr(g_egcombat_queue_offsets[5]),
        egfield_w7_ptr_word_diff(g_egcombat_queue_offsets[1], g_egcombat_queue_offsets[0])
    );
    EgCombat_SwapPrimaryQueueRows();

    for (i = 0; i < 6; i += 5) {
        s32 slot_id;

        egfield_w7_zero_words_ptr(&g_egfield_equip_slots[i], 0x54U);
        egfield_w7_zero_words_ptr(&g_egfield_player_rigs[i], 0x10U);
        g_egcore_draw_pool_cursor = g_egcombat_queue_x_offsets[i];
        g_egcore_draw_slice_cursor = g_egcombat_queue_offsets[i];
        slot_id = slot_ids[i];

        if (slot_id != 0xFF) {
            u32 mesh_words;
            FlushCache(0);
            active = g_egcore_party_status[0] & 1U;
            mesh_words = egfield_w7_mesh_entry_words((u32)slot_id, active);
            if (mesh_words != 0U) {
                if (i != 5) {
                    EgWorld_ReloadSoundHandleBank(egfield_w7_sound_handle_for_slot(i), g_egcore_draw_pool_cursor, 0x69010U);
                    EgWorld_PollAndReleaseActiveVoice(1);
                }
                active = g_egcore_party_status[0] & 1U;
                mesh_words = egfield_w7_mesh_entry_words((u32)slot_id, active);
                g_egcore_draw_pool_cursor = egfield_w7_advance_pool_bytes(g_egcore_draw_pool_cursor, mesh_words << 11);
            }

            EgCore_InitDrawSlot(&g_egfield_player_rigs[i], 6, slot_id, i);
            if (i == 5) {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[5], 0x400, 0x20);
            } else {
                egfield_w7_scroll_uv(&g_egfield_player_rigs[i], 0x400, 0);
            }

            active = g_egcore_party_status[0] & 1U;
            g_egfield_player_rigs[i].inv_entry = g_egscript_inventory_blocks[(((i * 100) + slot_id) * 2) + (s32)active];
            g_egfield_player_rigs[i].tex_bank = (i == 5) ? g_egfield_w7_equip_tex_bank_a0 : g_egfield_w7_equip_tex_bank_a1;
            EgField_AllocBoneTrackLinks(0, &g_egfield_player_rigs[i], active);

            g_egfield_player_rigs[i].attach_data = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, 4U);
            g_egcore_draw_pool_cursor = egfield_w7_advance_pool_words(g_egcore_draw_pool_cursor, g_egcore_draw_pool_cursor[0] + 4U);
            EgMenu_InitActionTimeline(egfield_w7_actor_attach_slot(g_egfield_spawn_pos, i), g_egfield_player_rigs[i].attach_data);
            EgField_SyncRenderSlotQueue(0, i);
            EgCore_InitEntitySlot(&g_egfield_equip_slots[i], &g_egfield_player_rigs[i], 6, &pos_buf, &rot_buf, &unit_vec);
        }

        egfield_w7_set_equip_callbacks(&g_egfield_equip_slots[i], p0);
    }

    EgField_RemapActorLookupPair(g_egfield_w7_equip_slot_id_remaps[0], g_egfield_w7_equip_slot_id_remaps[5]);

    active = g_egcore_party_status[0] & 1U;
    egfield_w7_party_set_u8(0x7C + (s32)(active << 3), (u8)slot_flags[0]);
    egfield_w7_party_set_u8(0x81 + (s32)(active << 3), (u8)slot_flags[5]);

    EgAnim_RecalcPartyEquipStats();
    EgMenu_RebuildPlayer0BaseEquipSlots();
    egfield_w7_assign_obj_slots(g_egfield_spawn_pos);
    egfield_w7_update_model_matrix(g_egfield_spawn_pos);
    egfield_w7_advance_script(g_egfield_spawn_pos, egfield_w7_unk118_slot_idx(p0->anim_state), egfield_w7_unk118_step_count(p0->anim_state), 0x1E0);
    egfield_w7_advance_script(g_egfield_spawn_pos, egfield_w7_unk118_slot_idx(p0->anim_state), egfield_w7_unk118_step_count(p0->anim_state), 0x230);

    g_egcore_draw_pool_cursor = saved_pool;
    g_egcore_draw_slice_cursor = saved_slice;
}
