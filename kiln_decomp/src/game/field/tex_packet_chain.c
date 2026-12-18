#include "field/tex_packet_chain.h"

static f32 EgField_ComputeInputYaw(s32 *out_has_input) {
    f32 cam_yaw = g_egmenu_fx_zero_vec.y;
    f32 pi_quarter = egfield_w10_f32_from_bits(0x3F490FDBU);
    f32 pi_half = egfield_w10_f32_from_bits(0x3FC90FDBU);
    f32 pi_three_quarter = egfield_w10_f32_from_bits(0x4016CBE4U);
    f32 pi_full = egfield_w10_f32_from_bits(0x40490FDBU);

    *out_has_input = 1;
    if (g_egworld_slot_value_00 != 0) {
        if (g_egworld_slot_value_02 != 0) {
            return cam_yaw - pi_quarter;
        }
        if (g_egworld_slot_value_03 != 0) {
            return cam_yaw + pi_quarter;
        }
        return cam_yaw + 0.0f;
    }
    if (g_egworld_slot_value_01 != 0) {
        if (g_egworld_slot_value_02 != 0) {
            return cam_yaw - pi_three_quarter;
        }
        if (g_egworld_slot_value_03 != 0) {
            return cam_yaw + pi_three_quarter;
        }
        return cam_yaw + pi_full;
    }
    if (g_egworld_slot_value_02 != 0) {
        return cam_yaw - pi_half;
    }
    if (g_egworld_slot_value_03 != 0) {
        return cam_yaw + pi_half;
    }
    *out_has_input = 0;
    return cam_yaw;
}

static s32 EgField_CanUseActiveEquipSkill(void) {
    u32 parity = g_egcore_party_status.parity & 1U;
    u8 hud_slot = g_egcore_hud_overlay.active_slot[parity];
    u8 item_id = g_egcore_party_status.slot_7c[parity][hud_slot];

    return (EgScript_GetOrSetSlotBrokenFlag((s32)hud_slot, (u32)item_id, 2) == 0) ? 1 : 0;
}

static void EgField_CollectShadowPass(
    EgFieldW10Actor *entity,
    EgFieldW10ShadowWork *shadow,
    EgFieldW10Actor **list_cursor,
    s32 *inout_count,
    EgFieldW10Actor **inout_lowest,
    s32 want_flag8,
    f32 scale_val,
    f32 range_val) {
    s32 idx;

    for (idx = 0; idx < g_egboot_entity_b_count; idx += 1) {
        EgFieldW10Actor *candidate = egfield_w10_entity_b_at(idx);
        EgFieldW10Rig *rig = candidate->rig;
        u8 flags_11;
        f32 dx;
        f32 dz;
        f32 abs_dx;
        f32 abs_dz;
        f32 limit;

        if (rig->mesh_18 == NULL) {
            continue;
        }
        flags_11 = rig->info_24->flags_11;
        if ((flags_11 & 1U) != 0U) {
            continue;
        }
        if (want_flag8 != 0) {
            if ((flags_11 & 8U) == 0U) {
                continue;
            }
        } else {
            if ((flags_11 & 8U) != 0U) {
                continue;
            }
        }

        shadow->scale_00 = scale_val;
        shadow->range_1c = range_val;

        dx = entity->pos.x - candidate->pos.x;
        dz = entity->pos.z - candidate->pos.z;
        abs_dx = (dx < 0.0f) ? -dx : dx;
        abs_dz = (dz < 0.0f) ? -dz : dz;
        limit = (rig->bounds_1c->radius_x * candidate->scale_x_30) + range_val;
        if (limit <= abs_dx || limit <= abs_dz) {
            continue;
        }

        if (EgCore_CheckEntityMeshBounds(entity, candidate) != 0) {
            list_cursor[*inout_count] = candidate;
            *inout_count += 1;
            if (*inout_lowest == NULL || candidate->pos.y < (*inout_lowest)->pos.y) {
                *inout_lowest = candidate;
            }
        }
    }
}

void EgField_UpdatePlayerActionState(s32 mode) {
    u32 parity_init = g_egcore_party_status.parity & 1U;
    u16 slot_64_init = g_egcore_party_status.slot_64[parity_init];
    s32 action_slot_11_ready = (slot_64_init == 0U) ? g_egworld_slot_value_11 : 0;
    s32 can_guard = (slot_64_init == 0U && g_egworld_slot_value_08 == 1) ? 1 : 0;
    u32 parity_second = g_egcore_party_status.parity & 1U;
    s32 action_slot_10_ready = 0;
    u8 pad_mode;
    s32 stick_active;
    s32 slot_value_09;
    u8 move_slot;
    EgFieldW10Rig *equip_rig_7;

    if (g_egcore_party_status.slot_64[parity_second] == 0U &&
        g_egcore_party_status.slot_6c[parity_second] == 0U) {
        action_slot_10_ready = g_egworld_slot_value_10;
    }

    pad_mode = g_egcombat_color_slots.pad_mode_40;
    stick_active = (pad_mode == 1U || pad_mode == 2U) ? 1 : 0;
    if (g_egfield_player_status.action_mode_40 == 10U) {
        mode = 0;
    }

    slot_value_09 = g_egworld_slot_value_09;
    if (g_egfield_player_status.reset_guard_74 != 0U) {
        g_egfield_player_status.reset_guard_74 = 0U;
        can_guard = 0;
    }

    if (g_egfield_equip_slots[5].rig_part != NULL) {
        s32 trigger_swap = 0;
        s32 check_slots_n = 1;

        if (g_egworld_slot_value_10 == 1 && slot_value_09 == 0 &&
            (g_egequip_default_state_id - 0x12) < g_egfield_player_status.timer_18) {
            trigger_swap = 1;
        } else if (g_egfield_spawn_slots_n[mode] != 1U) {
            check_slots_n = 0;
        } else if (stick_active != 0 && g_egcombat_color_slots.trigger_28 == 1.0f &&
                   (g_egequip_default_state_id - 0x12) < g_egfield_player_status.timer_1c) {
            trigger_swap = 1;
        }

        if (trigger_swap != 0) {
            s32 reset_time;

            mode = 0;
            EgField_RebuildActiveEquipRenderSlots();
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 6, -1, 0, 0x3F, -1);
            action_slot_10_ready = 0;
            reset_time = g_egequip_default_state_id - 0x3C;
            g_egfield_player_status.timer_1c = reset_time;
            g_egfield_player_status.timer_18 = reset_time;
        }

        if (check_slots_n != 0 && g_egfield_spawn_slots_n[mode] == 1U) {
            if (g_egworld_slot_value_09 == 1) {
                g_egfield_player_status.timer_18 = g_egequip_default_state_id;
            }
            if (stick_active != 0 && g_egcombat_color_slots.trigger_28 == 0.0f) {
                g_egfield_player_status.timer_1c = g_egequip_default_state_id;
            }
        }
    } else if (g_egfield_spawn_slots_n[mode] == 1U) {
        if (g_egworld_slot_value_09 == 1) {
            g_egfield_player_status.timer_18 = g_egequip_default_state_id;
        }
        if (stick_active != 0 && g_egcombat_color_slots.trigger_28 == 0.0f) {
            g_egfield_player_status.timer_1c = g_egequip_default_state_id;
        }
    }

    move_slot = g_egfield_spawn_slots_j[mode];
    if (move_slot == 0U) {
        mode = 0;
        if (stick_active == 0 || g_egcombat_color_slots.stick_mag_18 == 0.0f) {
            s32 has_input = 0;
            f32 yaw = EgField_ComputeInputYaw(&has_input);

            if (has_input != 0) {
                mode = 1;
                g_egfield_player_status.scatter_angle_44 = yaw;
            }
            g_egfield_player_status.scatter_angle_44 = EgUtil_WrapAngle(g_egfield_player_status.scatter_angle_44);
        }
        if (stick_active != 0 && g_egworld_slot_value_12 < 4) {
            f32 stick_mag = g_egcombat_color_slots.stick_mag_18;
            if (0.0f < stick_mag) {
                f32 min_speed = 0.25f;
                f32 clamped_mag = (stick_mag < min_speed) ? min_speed : stick_mag;

                mode = 1;
                g_egfield_player_status.scatter_angle_44 =
                    EgUtil_WrapAngle(g_egmenu_fx_zero_vec.y + g_egcombat_color_slots.stick_angle_1c);
                g_egfield_player_status.move_speed_04 *= clamped_mag;
                g_egfield_player_status.move_anim_speed_14 *= (clamped_mag * 0.75f + min_speed);
            }
        }
    } else if (move_slot == 2U) {
        s32 has_input = 0;
        f32 yaw = EgField_ComputeInputYaw(&has_input);

        if (has_input != 0) {
            g_egfield_player_status.scatter_angle_44 = yaw;
        }
    } else if (move_slot == 3U) {
        if (g_egworld_slot_value_00 != 0) {
            g_egfield_player_status.scatter_angle_44 = g_egmenu_fx_zero_vec.y + 0.0f;
        }
    }

    g_egfield_player_status.slope_override_02 = 0U;
    if (mode == 1) {
        f32 slope = g_egfield_spawn_pos.slope_1b8;
        f32 abs_slope = (0.0f < slope) ? slope : -slope;
        f32 slope_thresh = egfield_w10_f32_from_bits(0x3F490FDBU);

        if (slope_thresh < abs_slope && action_slot_11_ready != 0 && g_egfield_player_status.slope_override_02 == 0U) {
            mode = 2;
        }
    }

    if (mode == 0) {
        g_egfield_player_status.idle_frames_41 = (u8)(g_egfield_player_status.idle_frames_41 + 1U);
    } else {
        g_egfield_player_status.idle_frames_41 = 0U;
    }

    if (g_egworld_slot_value_09 == 1 && g_egfield_spawn_slots_c[mode] == 1U) {
        if (g_egfield_player_status.lock_flag_e0 != 0U) {
            EgFieldW10Actor *target_f8 = g_egfield_player_status.target_f8;
            if (target_f8->rig->info_24->range_mode_134 != 0U) {
                f32 dist = g_egfield_player_status.target_dist_e4 -
                           g_egfield_spawn_pos.body_radius_2ac -
                           target_f8->radius_208;
                if (dist <= 500.0f && target_f8->voice_id_1f2 != 0U &&
                    ActiveVoice_IsPresent((s32)target_f8->voice_id_1f2) != 1) {
                    slot_value_09 = 0;
                    atof((s32)target_f8->voice_id_1f2);
                }
            }
        }

        if (g_egfield_player_status.lock_flag_e1 != 0U) {
            EgFieldW10Actor *target_fc = g_egfield_player_status.target_fc;
            f32 dist = g_egfield_player_status.target_dist_e4 -
                       g_egfield_spawn_pos.body_radius_2ac -
                       target_fc->body_radius_2ac;
            if (dist <= 500.0f && g_egfield_player_status.voice_id_292 != 0U &&
                ActiveVoice_IsPresent((s32)g_egfield_player_status.voice_id_292) != 1) {
                slot_value_09 = 0;
                atof((s32)g_egfield_player_status.target_fc->voice_id_292);
            }
        }

        if (g_egfield_player_status.warp_flag_210 != 0U) {
            EgFieldW10Actor *warp_target = g_egfield_player_status.warp_target_214;
            if ((warp_target->rig->info_24->flags_12 & 4U) != 0U) {
                slot_value_09 = 0;
                EgField_TriggerWarpMarkerEffect();
            }
        }
    }

    if (slot_value_09 == 1) {
        if (g_egfield_spawn_slots_m[mode] == 1U && g_egfield_player_status.warp_flag_210 != 0U) {
            EgFieldW10Actor *warp_target = g_egfield_player_status.warp_target_214;
            if ((warp_target->rig->info_24->flags_12 & 1U) != 0U &&
                ActorModel_GetAttachSlotId(warp_target) == 1 &&
                FlagTable_GetBit(g_egequip_reward_table, (s32)warp_target->reward_bit_1e8) == 0) {
                mode = 0x0F;
                slot_value_09 = 0;
            }
        }

        if (slot_value_09 == 1 && g_egfield_spawn_slots_m[mode] == 1U) {
            g_egfield_player_status.target_submode_111 = 0x13U;
            EgField_FindTargetEntity(1);
            mode = 0x0E;
            if (g_egfield_player_status.target_mode_110 != 0U) {
                EgFieldW10Actor *target_118 = g_egfield_player_status.target_118;
                if ((target_118->pos.y - g_egfield_spawn_pos.pos.y) <= -700.0f) {
                    g_egfield_player_status.target_submode_111 = 0x12U;
                }
            }
        }
    }

    if (can_guard != 0) {
        if (g_egfield_player_status.queue_state_73 == 2) {
            can_guard = 0;
        } else {
            s8 queue_idx = g_egfield_player_status.queue_idx_70;
            if (queue_idx == -1) {
                if (g_egworld_slot_value_00 != 0 || g_egworld_slot_value_01 != 0 ||
                    g_egworld_slot_value_02 != 0 || g_egworld_slot_value_03 != 0) {
                    g_egfield_player_status.action_queue_84[0] = 0x20;
                    g_egfield_player_status.action_queue_84[1] = -1;
                } else {
                    g_egfield_player_status.action_queue_84[0] = 0x21;
                    g_egfield_player_status.action_queue_84[2] = queue_idx;
                    g_egfield_player_status.action_queue_84[1] =
                        (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x22) == 1) ? 0x22 : -1;
                }
                g_egfield_player_status.queue_state_73 = 1;
            }
        }
    }

    equip_rig_7 = g_egfield_equip_slots[7].rig_part;
    if (g_egcore_party_status.slot_7c[g_egcore_party_status.parity & 1U][7] != 0x63U &&
        equip_rig_7 != NULL && equip_rig_7->info_24 != NULL) {
        u8 equip_kind = equip_rig_7->info_24->kind_40;

        switch (equip_kind) {
            case 0U:
            case 1U:
                if (action_slot_10_ready == 1 && EgField_CanUseActiveEquipSkill() != 0 &&
                    g_egfield_spawn_slots_i[mode] == 0U &&
                    g_egfield_player_status.queue_state_73 != 1) {
                    s8 queue_idx = g_egfield_player_status.queue_idx_70;
                    if (queue_idx != -1) {
                        can_guard = 1;
                    } else if (g_egfield_spawn_pos.timer_2a6 != 0) {
                        g_egfield_player_status.action_queue_84[0] = 0x32;
                        g_egfield_player_status.action_queue_84[1] =
                            (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x33) == 1) ? 0x33 : -1;
                        g_egfield_player_status.action_queue_84[2] =
                            (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x34) == 1) ? 0x34 : -1;
                        g_egfield_player_status.action_queue_84[3] =
                            (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x35) == 1) ? 0x35 : -1;
                        g_egfield_player_status.queue_state_73 = 2;
                        can_guard = 1;
                        g_egfield_player_status.action_queue_84[4] = queue_idx;
                        EgField_TriggerEquipSkillMarker();
                    }
                }
                break;

            case 2U:
            case 3U:
                if (action_slot_10_ready == 1 && EgField_CanUseActiveEquipSkill() != 0 &&
                    g_egfield_spawn_slots_i[mode] == 0U &&
                    g_egfield_player_status.queue_state_73 != 1) {
                    s8 queue_idx = g_egfield_player_status.queue_idx_70;
                    if (queue_idx != -1) {
                        can_guard = 1;
                    } else if (g_egfield_spawn_pos.timer_2a6 != 0) {
                        if (g_egworld_slot_value_00 != 0 || g_egworld_slot_value_01 != 0 ||
                            g_egworld_slot_value_02 != 0 || g_egworld_slot_value_03 != 0) {
                            g_egfield_player_status.action_queue_84[0] = 0x20;
                            g_egfield_player_status.action_queue_84[1] = -1;
                        } else {
                            g_egfield_player_status.action_queue_84[0] = 0x21;
                            g_egfield_player_status.action_queue_84[2] = queue_idx;
                            g_egfield_player_status.action_queue_84[1] =
                                (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x22) == 1) ? 0x22 : -1;
                        }
                        g_egfield_player_status.queue_state_73 = 2;
                        can_guard = 1;
                        EgField_TriggerEquipSkillMarker();
                    }
                }
                break;

            case 4U:
                if (action_slot_10_ready != 0 && EgField_CanUseActiveEquipSkill() != 0 &&
                    g_egfield_spawn_slots_l[mode] == 0U &&
                    ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x37) == 1) {
                    if (g_egfield_player_status.special_skill_flag_1c6 != 0) {
                        mode = 0x0A;
                    } else if (g_egfield_spawn_pos.timer_2a6 != 0) {
                        g_egfield_player_status.special_skill_flag_1c6 = 1;
                        mode = 0x0A;
                    }
                    if (ActorModel_GetAttachSlotId(&g_egfield_spawn_pos) == 1) {
                        EgField_TriggerEquipSkillMarker();
                    }
                }
                break;

            default:
                break;
        }
    }

    if (can_guard != 0 && g_egfield_spawn_slots_i[mode] == 0U) {
        s8 queue_idx = g_egfield_player_status.queue_idx_70;
        if (queue_idx == -1) {
            g_egfield_player_status.queue_idx_70 = 1;
            mode = 7;
            g_egfield_player_status.cur_action_71 = (u8)g_egfield_player_status.action_queue_84[0];
            g_egfield_player_status.queued_action_72 = -1;
            g_egfield_player_status.action_state_7c = 0U;
            g_egfield_player_status.target_80 =
                (g_egfield_player_status.lock_flag_e0 == 1U) ? g_egfield_player_status.target_f8 : NULL;
            g_egfield_player_status.skill_marker_flag_77 = 1U;
            g_egfield_player_status.timer_9a = (u16)g_egfield_spawn_pos.timer_2a6;
            g_egfield_player_status.skill_cancel_flag_75 = 0U;
            g_egfield_player_status.skill_active_flag_76 = 1U;
            g_egfield_player_status.action_param_90 = 0U;
            g_egfield_player_status.charge_ratio_94 = 0U;
            g_egfield_player_status.queue_expire_flag_99 = 0U;
        } else {
            s8 qstate = g_egfield_player_status.queue_state_73;
            s8 idx;
            s8 next_act;

            if (qstate != 2) {
                if (g_egfield_player_status.queue_expire_flag_99 == 0U ||
                    g_egfield_player_status.timer_9c < (u32)(g_egequip_default_state_id - 0x258)) {
                    g_egfield_player_status.action_queue_84[queue_idx] = -1;
                }
            }
            idx = g_egfield_player_status.queue_idx_70;
            next_act = g_egfield_player_status.action_queue_84[idx];
            if (next_act != -1 && g_egfield_player_status.queued_action_72 == -1) {
                g_egfield_player_status.queued_action_72 = next_act;
                if (next_act != 7) {
                    g_egfield_player_status.queue_idx_70 = (s8)(idx + 1);
                }
            }
        }
    }

    if (mode != 7) {
        g_egfield_player_status.queue_idx_70 = -1;
        g_egfield_player_status.queue_state_73 = 0;
    }

    if (mode != 0x0A) {
        g_egfield_player_status.special_skill_flag_1c6 = 0;
    }

    if (g_egworld_slot_value_12 == 0) {
        g_egfield_player_status.crouch_end_d1 = 0U;
        if (g_egfield_player_status.crouch_flag_d0 != 0U) {
            g_egfield_player_status.crouch_flag_d0 = 0U;
            g_egfield_player_status.crouch_end_d1 = 1U;
            g_egfield_player_status.crouch_timer_d4 = 0U;
        }
    } else {
        g_egfield_player_status.crouch_flag_d0 = 1U;
    }

    if (g_egfield_player_status.move_anim_speed_14 < 0.25f) {
        g_egfield_player_status.move_anim_speed_14 = 0.25f;
    }

    if (mode == 2) {
        u8 dash_count = g_egfield_player_status.dash_frames_60;
        if (dash_count < 0xFFU) {
            g_egfield_player_status.dash_frames_60 = (u8)(dash_count + 1U);
        }
        g_egfield_player_status.non_dash_frames_61 = 0U;
    } else {
        u8 non_dash_count = g_egfield_player_status.non_dash_frames_61;
        if (non_dash_count < 0xFFU) {
            g_egfield_player_status.non_dash_frames_61 = (u8)(non_dash_count + 1U);
        }
        g_egfield_player_status.dash_frames_60 = 0U;
    }

    if (mode == 1 || mode == 0x0E) {
        g_egfield_spawn_pos.sub_118->speed_scale_1c = g_egfield_player_status.move_anim_speed_14;
    } else if (mode == 0) {
        if (egfield_w10_player_lock_pair(&g_egfield_player_status) != 0U) {
            g_egfield_player_status.scatter_angle_44 = g_egfield_player_status.target_yaw_ec;
        } else if (g_egfield_player_status.crouch_end_d1 != 0U) {
            g_egfield_player_status.scatter_angle_44 = g_egmenu_fx_zero_vec.y;
        }
    } else {
        g_egfield_spawn_pos.sub_118->speed_scale_1c = 1.0f;
    }

    g_egfield_player_status.action_mode_40 = (u8)mode;
    g_egfield_w10_action_idle_flag = (g_egfield_spawn_slots_o[mode] == 0U) ? 1 : 0;
}

void EgField_InitEntityShadowWork(EgFieldW10Actor *entity) {
    EgFieldW10Rig *rig;
    EgFieldW10ShadowWork *shadow;
    void *aligned;
    EgFieldW10Actor **list_cursor;
    EgFieldW10Actor *lowest_entity;
    s32 list_count;
    f32 scale_val;
    f32 range_val;
    u8 flags_11;

    switch (entity->mode_141) {
        case 1U:
            rig = entity->rig;
            if (rig->mesh_18 == NULL || (rig->info_24->flags_10 & 2U) != 0U) {
                entity->shadow_11c = NULL;
                return;
            }
            shadow = egfield_w10_shadow_from_ptr(egfield_w10_align_slice_cursor(g_egcore_draw_slice_cursor));
            entity->shadow_11c = shadow;
            aligned = egfield_w10_offset_bytes(shadow, 0x20U);
            g_egcore_draw_slice_cursor = aligned;
            shadow->buf_14 = aligned;
            list_cursor = egfield_w10_actor_list_at(shadow, 0x60U);
            g_egcore_draw_slice_cursor = list_cursor;
            scale_val = egfield_w10_f32_from_bits(0x3C7DF3B7U);
            range_val = egfield_w10_f32_from_bits(0x462DED7CU);
            shadow->range_1c = range_val;
            shadow->scale_00 = scale_val;
            shadow->slot_10.list_10 = list_cursor;

            lowest_entity = NULL;
            list_count = 0;
            EgField_CollectShadowPass(
                entity, shadow, list_cursor, &list_count, &lowest_entity, 1, scale_val, range_val);
            EgField_CollectShadowPass(
                entity, shadow, list_cursor, &list_count, &lowest_entity, 0, scale_val, range_val);

            shadow->lowest_entity_18 = lowest_entity;
            list_cursor[list_count] = NULL;
            g_egcore_draw_slice_cursor = &list_cursor[list_count + 1];
            break;

        case 2U:
            rig = entity->rig;
            if (rig->mesh_18 == NULL) {
                entity->shadow_11c = NULL;
                return;
            }
            flags_11 = rig->info_24->flags_11;
            if ((flags_11 & 1U) != 0U && (flags_11 & 2U) != 0U) {
                entity->shadow_11c = NULL;
                return;
            }
            shadow = egfield_w10_shadow_from_ptr(g_egcore_draw_slice_cursor);
            entity->shadow_11c = shadow;
            g_egcore_draw_slice_cursor = egfield_w10_offset_bytes(shadow, 0x20U);
            aligned = egfield_w10_align_slice_cursor(g_egcore_draw_slice_cursor);
            g_egcore_draw_slice_cursor = aligned;
            shadow->buf_14 = aligned;
            g_egcore_draw_slice_cursor = egfield_w10_offset_bytes(aligned, 0x40U);
            {
                EgFieldW10MeshBounds *bounds = entity->rig->bounds_1c;
                f32 top_scaled = bounds->top_y * entity->scale_y_34;
                f32 bottom_scaled = bounds->bottom_y * entity->scale_y_34;
                f32 factor = egfield_w10_f32_from_bits(0x3CCCCCCD);

                shadow->scale_00 = (2000.0f / (bottom_scaled - top_scaled)) * factor;
                shadow->range_1c = (bounds->radius_x * entity->scale_x_30) + 1000.0f;
            }
            break;

        case 4U:
            shadow = egfield_w10_shadow_from_ptr(g_egcore_draw_slice_cursor);
            entity->shadow_11c = shadow;
            g_egcore_draw_slice_cursor = egfield_w10_offset_bytes(shadow, 0x20U);
            shadow->slot_10.weight_10 = 1.0f;
            shadow->scale_00 = egfield_w10_f32_from_bits(0x3DCCCCCDU);
            break;

        case 0U:
        case 3U:
        case 9U:
            shadow = egfield_w10_shadow_from_ptr(g_egcore_draw_slice_cursor);
            entity->shadow_11c = shadow;
            g_egcore_draw_slice_cursor = egfield_w10_offset_bytes(shadow, 0x20U);
            shadow->slot_10.weight_10 = 1.0f;
            shadow->scale_00 = egfield_w10_f32_from_bits(0x3D4CCCCDU);
            break;

        case 5U:
        case 6U:
        case 7U:
        case 8U:
        default:
            break;
    }
}

EgFieldW10TexPacket *EgField_SetTexPacketVramChain(EgFieldW10TexPacket *head, u32 tbp0, u32 cbp, u32 count) {
    EgFieldW10TexPacket *cursor = head;
    u32 remaining = count;

    while (remaining != 0U) {
        EgField_SetTexPacketVram(cursor, tbp0, cbp);
        cursor = egfield_w10_advance_packet(cursor, cursor->byte_stride);
        remaining -= 1U;
    }
    return head;
}

void *EgField_UploadTexClutChain(EgFieldW10GsTexHeader *tex_header, u32 count) {
    void *cursor = tex_header;
    u32 remaining = count;

    while (remaining != 0U) {
        cursor = EgField_UploadTexClut(egfield_w10_gs_tex_from_ptr(cursor));
        remaining -= 1U;
    }
    return cursor;
}

EgFieldW10TexPacket *EgField_AdvanceTexPacketChain(EgFieldW10TexPacket *packet, u32 count) {
    EgFieldW10TexPacket *cursor = packet;
    u32 remaining = count;

    while (remaining != 0U) {
        cursor = EgField_NextTexPacket(cursor);
        remaining -= 1U;
    }
    return cursor;
}

EgFieldW10TexPacket *EgField_NextTexPacket(EgFieldW10TexPacket *packet) {
    return egfield_w10_advance_packet(packet, packet->byte_stride);
}

void EgField_ProcessPlayerCollision(void) {
    EgField_ProcessActorCollision(&g_egfield_spawn_pos);
}

void EgField_UpdateNoOpState(void) {
}
