#include "equip/spawn_try_action.h"

void EgEquip_ResetActorModelState(EgEquipW7Actor *actor) {
    EgEquipW7SlotLink *slot_link = actor->slot_link;
    EgEquipW7ActorDescriptor *desc = slot_link->descriptor;
    EgEquipW7MotionState *motion = &g_egcore_model_specs[actor->record_index];
    EgEquipW7BitList *bit_list;
    s32 i;

    if (actor->spawn_blocked_212 != 0 || desc->persist_mode_a_134 != 0U) {
        f32 scale_val = actor->scale_x;

        if (scale_val < 0.5f) {
            motion->scale_7c = 1.0f;
        } else {
            motion->scale_7c = scale_val;
        }
        desc = slot_link->descriptor;
    }

    for (i = 3; i >= 0; i -= 1) {
        if (desc->actions_80[i].anim_00 != 0xFFU) {
            motion->ranges_80[i].min_val = desc->actions_80[i].val_04 * motion->scale_7c;
            motion->ranges_80[i].max_val = desc->actions_80[i].val_08 * motion->scale_7c;
        }
    }

    motion->pos_a4 = actor->pos.x;
    motion->flags_00 = 0U;
    motion->pos_a8 = actor->pos.y;
    motion->flags_04 = 0U;
    motion->pos_ac = actor->pos.z;
    motion->angle_b0 = actor->angle;

    bit_list = slot_link->bit_list_20;
    if (bit_list != NULL && bit_list->count != 0U) {
        s32 idx;

        for (idx = (s32)bit_list->count - 1; idx >= 0; idx -= 1) {
            u32 bit_idx = bit_list->entries[idx].bit_index;

            if (bit_idx < 0x20U) {
                motion->flags_00 |= (1U << bit_idx);
            } else {
                motion->flags_04 |= (1U << (bit_idx & 31U));
            }
        }
    }

    desc = slot_link->descriptor;
    if (desc->persist_mode_a_134 != 0U || desc->persist_mode_b_135 != 0U || actor->spawn_blocked_212 != 0) {
        motion->mode_08 = 5U;
    } else {
        motion->mode_08 = 0U;
    }

    motion->anim_id_09 = 0U;
    motion->action_active_66 = 1U;
    motion->step_state_64 = (s16)actor->u16_200;
    motion->reset_clear_6b = 0U;
    motion->slot_28 = 0U;
    motion->b5 = 0U;

    actor->hit_flags_150 = 0U;
    actor->hit_timer_154 = 0;

    if (actor->slot_link->script_data_28 != NULL) {
        EgEquipW7AnimCtrl *anim_ctrl;

        EgMenu_InitActionTimeline(&actor->script_stream_1e0, actor->slot_link->script_data_28);
        anim_ctrl = actor->anim_ctrl;
        EgCombat_AdvanceUnitScript(
            actor,
            (s32)anim_ctrl->anim_id,
            (s32)anim_ctrl->current_frame,
            &actor->script_stream_1e0
        );
    }

    actor->lock_motion_211 = 1U;
    motion->u32_a0 = 0U;
    EgRender_AssignObjectSlots(actor);
}

void EgEquip_SpawnActorByTemplateId(s32 spawn_id, f32 pos_x, f32 pos_y, f32 pos_z, f32 angle) {
    void *saved_cursor = g_egcore_draw_slice_cursor;
    s32 offset_idx = 0;
    s32 slot_idx = 0;
    EgEquipW7Actor *actor;
    EgEquipW7MotionState *motion;
    EgEquipW7ActorDescriptor *desc;
    f32 scale_val;
    f32 rand_scale;

    if (g_egactor_spawn_offsets[0].id_00 != (u32)spawn_id) {
        for (offset_idx = 1; offset_idx < 8; offset_idx += 1) {
            if (g_egactor_spawn_offsets[offset_idx].id_00 == (u32)spawn_id) {
                break;
            }
        }
    }

    if (g_egboot_static_nodes_220[0].slot_link != NULL) {
        for (slot_idx = 1; slot_idx < 32; slot_idx += 1) {
            if (g_egboot_static_nodes_220[slot_idx].slot_link == NULL) {
                break;
            }
        }
    }

    if (slot_idx == 32) {
        return;
    }

    actor = &g_egboot_static_nodes_220[slot_idx];
    motion = &g_egcore_model_specs[slot_idx];
    g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[slot_idx];
    EgCore_InitEntitySlot(actor, &g_egactor_spawn_templates[offset_idx], 3, 0, 0, 0);
    g_egcore_draw_slice_cursor = saved_cursor;

    actor->record_index = (s16)slot_idx;
    actor->layer_mask_148 = g_egequip_w7_spawn_layer_mask;
    actor->pos.x = pos_x;
    actor->pos.y = pos_y;
    actor->pos.z = pos_z;
    actor->angle = angle;
    actor->pos.w = 1.0f;
    actor->init_param_20 = 0U;
    actor->init_param_28 = 0U;
    actor->scale_w_2c = 1.0f;

    rand_scale = (f32)rand() * 0.5f * eg_w7_f32_from_bits(0x30000000U);
    desc = g_egactor_spawn_templates[offset_idx].descriptor;
    scale_val = desc->scale_10 * (rand_scale + 0.75f);
    if (scale_val < 0.5f) {
        motion->scale_7c = 1.0f;
    } else {
        motion->scale_7c = scale_val;
    }

    scale_val = motion->scale_7c;
    actor->scale_w_3c = 1.0f;
    actor->scale_z = scale_val;
    actor->scale_y = scale_val;
    actor->scale_x = scale_val;

    actor->u16_200 = desc->u16_02;
    actor->vel_208 = desc->f32_08 * scale_val;
    actor->vel_204 = desc->f32_04 * scale_val;
    actor->vel_20c = desc->f32_0c * scale_val;
    actor->prev_pos = actor->pos;

    EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->vel_208, actor->vel_204);
    actor->pos.y = actor->push_work_1a0.y;
    EgEquip_InitActorByPattern(actor);
    eg_w7_copy_spawn_offset(&actor->spawn_offset_1f0, &g_egactor_spawn_offsets[offset_idx], 4U);

    actor->active_state_143 = 0U;
    actor->spawn_blocked_212 = 1;
    actor->lock_motion_211 = 0U;
}

void EgEquip_TrySpawnActiveLayerActor(void) {
    u32 default_state;
    u32 init_flag;
    u32 active_layer;
    s32 primary_slot = 8;
    s32 secondary_slot = 8;
    s32 total_weight;
    u16 tmpl_id_a;
    u16 tmpl_id_b;
    s32 attempts;
    f32 spawn_radius = 0.0f;
    EgEquipW7Vec4 probe_pos;
    EgEquipW7ProbeDir probe_dir;
    s32 slot_idx;

    if (g_egfield_dialog_flag != 0) {
        return;
    }

    default_state = g_egequip_default_state_id;
    if ((default_state & 0x3FU) != 0U) {
        return;
    }

    init_flag = g_egequip_init_flag;
    if (init_flag != 0U) {
        active_layer = g_egequip_w7_active_layer_id;
        if (init_flag == (u32)g_egequip_w7_layer_spawn_table[active_layer].layer_flag) {
            s32 alive_count = 0;
            s32 idx;

            for (idx = 0; idx < 32; idx += 1) {
                EgEquipW7SlotLink *link = g_egboot_static_nodes_220[idx].slot_link;

                if (link != NULL && g_egboot_static_nodes_220[idx].spawn_blocked_212 == 0) {
                    EgEquipW7ActorDescriptor *desc = link->descriptor;

                    if (desc->persist_mode_a_134 == 0U && desc->persist_mode_b_135 == 0U) {
                        alive_count += 1;
                    }
                }
            }

            if (alive_count == 0) {
                g_egequip_init_flag = 0U;
                init_flag = 0U;
            }
            if (g_egequip_active_count >= init_flag) {
                g_egequip_init_flag = 0U;
            }
            return;
        }
    } else {
        s32 layer_id = 0x20;
        u32 shift_amt = 0x20U;
        s32 layer_mask;
        f32 prob_roll;

        if ((default_state & 0xFFU) != 0U) {
            return;
        }

        g_egequip_w7_active_layer_id = 0x20U;
        layer_mask = g_egboot_active_layer_mask;
        for (;;) {
            layer_id -= 1;
            shift_amt -= 2U;
            if (layer_id == -1) {
                break;
            }
            if (((layer_mask >> (shift_amt & 31U)) & 1) != 0) {
                break;
            }
            shift_amt = (u32)layer_id;
        }

        g_egequip_w7_active_layer_id = (u32)layer_id;
        if (layer_id == 0) {
            return;
        }

        active_layer = (u32)layer_id;
        if (g_egequip_w7_layer_spawn_table[active_layer].spawn_prob < 1.0f) {
            return;
        }

        prob_roll = (f32)rand() * 100.0f * eg_w7_f32_from_bits(0x30000000U);
        if (g_egequip_w7_layer_spawn_table[active_layer].spawn_prob < prob_roll) {
            return;
        }

        g_egequip_active_count = 0U;
    }

    tmpl_id_a = g_egequip_w7_layer_spawn_table[active_layer].tmpl_id_a;
    if (tmpl_id_a != 0U) {
        if ((s32)g_egactor_spawn_templates[0].kind_id == (s32)tmpl_id_a &&
            g_egactor_spawn_offsets[0].id_00 != 0U) {
            primary_slot = 0;
        } else {
            s32 idx;

            for (idx = 1; idx < 8; idx += 1) {
                if ((s32)g_egactor_spawn_templates[idx].kind_id == (s32)tmpl_id_a &&
                    g_egactor_spawn_offsets[idx].id_00 != 0U) {
                    primary_slot = idx;
                    break;
                }
            }
        }
    }

    tmpl_id_b = g_egequip_w7_layer_spawn_table[active_layer].tmpl_id_b;
    if (tmpl_id_b != 0U) {
        if ((s32)g_egactor_spawn_templates[0].kind_id == (s32)tmpl_id_b &&
            g_egactor_spawn_offsets[0].id_00 != 0U) {
            secondary_slot = 0;
        } else {
            s32 idx;

            for (idx = 1; idx < 8; idx += 1) {
                if ((s32)g_egactor_spawn_templates[idx].kind_id == (s32)tmpl_id_b &&
                    g_egactor_spawn_offsets[idx].id_00 != 0U) {
                    secondary_slot = idx;
                    break;
                }
            }
        }
    }

    total_weight = 0;
    if ((u32)primary_slot < 8U) {
        total_weight += (s32)g_egactor_spawn_templates[primary_slot].descriptor->spawn_weight_64;
    }
    if ((u32)secondary_slot < 8U) {
        total_weight += (s32)g_egactor_spawn_templates[secondary_slot].descriptor->spawn_weight_64;
    }

    if (total_weight == 0) {
        return;
    }

    if (primary_slot == 8) {
        primary_slot = secondary_slot;
    } else if ((u32)secondary_slot < 8U) {
        u32 weight_a = g_egactor_spawn_templates[primary_slot].descriptor->spawn_weight_64;
        u32 weight_b = g_egactor_spawn_templates[secondary_slot].descriptor->spawn_weight_64;
        u32 roll = (((u32)rand() & 0xFFFFU) * (weight_a + weight_b)) >> 16;

        if (weight_a < roll) {
            primary_slot = secondary_slot;
        }
    }

    probe_dir.x = 0.0f;
    probe_dir.y = 0.0f;
    probe_dir.z = 0.0f;
    probe_dir.w = 0.0f;
    probe_pos.x = 0.0f;
    probe_pos.y = 0.0f;
    probe_pos.z = 0.0f;
    probe_pos.w = 0.0f;

    for (attempts = 4; attempts != -1; attempts -= 1) {
        f32 base_dist = g_egactor_spawn_templates[primary_slot].descriptor->spawn_dist_60;
        f32 jitter = (f32)rand() * base_dist * eg_w7_f32_from_bits(0x30800000U);
        f32 player_angle = g_egfield_spawn_pos.base.angle;
        f32 offset_angle;

        spawn_radius = base_dist + ((base_dist - jitter) * 0.25f);
        probe_pos.x = g_egfield_spawn_pos.base.pos.x + ((spawn_radius * sinf(player_angle)) * 0.5f);
        probe_pos.y = g_egfield_spawn_pos.base.pos.y - g_egfield_spawn_pos.offset_y_2b4;
        probe_pos.z = g_egfield_spawn_pos.base.pos.z + ((spawn_radius * CRT__cosf(player_angle)) * 0.5f);
        probe_dir.x = 0.0f;
        probe_dir.z = 0.0f;

        offset_angle = g_egequip_w7_spawn_angle_bias -
                       (((f32)rand() * g_egequip_w7_spawn_angle_scale * eg_w7_f32_from_bits(0x30000000U)) / 113.0f);
        probe_dir.y = offset_angle;
        probe_pos.x += spawn_radius * sinf(offset_angle);
        probe_pos.z += spawn_radius * CRT__cosf(offset_angle);
        probe_dir.y = atan2f(probe_pos.x - g_egfield_spawn_pos.base.pos.x, probe_pos.z - g_egfield_spawn_pos.base.pos.z);

        if (EgEquip_ProbeSegmentAgainstWorld(&g_egfield_spawn_pos.base, &probe_dir, (spawn_radius * 3.0f) * 0.5f, 0, 0, 0) == 0) {
            break;
        }
    }

    if (attempts == -1) {
        return;
    }

    for (slot_idx = 0; slot_idx < 32; slot_idx += 1) {
        EgEquipW7Actor *actor = &g_egboot_static_nodes_220[slot_idx];

        if (actor->slot_link == NULL) {
            void *saved_cursor = g_egcore_draw_slice_cursor;
            EgEquipW7MotionState *motion = &g_egcore_model_specs[slot_idx];
            EgEquipW7ActorDescriptor *desc;
            f32 scale_val;
            f32 delta_y;
            s32 probe_failed;

            g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[slot_idx];
            EgCore_InitEntitySlot(actor, &g_egactor_spawn_templates[primary_slot], 3, 0, 0, 0);
            g_egcore_draw_slice_cursor = saved_cursor;

            actor->layer_mask_148 = 1U << ((g_egequip_w7_active_layer_id - 1U) & 31U);
            actor->pos.x = probe_pos.x;
            actor->pos.z = probe_pos.z;
            actor->pos.y = g_egfield_spawn_pos.base.pos.y;
            actor->record_index = (s16)slot_idx;
            actor->pos.w = 1.0f;
            actor->angle = EgUtil_WrapAngle(probe_dir.y + g_egequip_w7_spawn_facing_offset);
            actor->scale_w_2c = 1.0f;

            desc = g_egactor_spawn_templates[primary_slot].descriptor;
            scale_val = desc->scale_10 * (((f32)rand() * 0.5f * eg_w7_f32_from_bits(0x30000000U)) + 0.75f);
            motion->scale_7c = scale_val;
            if (scale_val < 0.5f) {
                motion->scale_7c = 1.0f;
            }

            actor->scale_x = 1.0f;
            actor->scale_w_3c = 1.0f;
            actor->scale_z = 1.0f;
            actor->scale_y = 1.0f;

            scale_val = motion->scale_7c;
            actor->u16_200 = desc->u16_02;
            actor->vel_208 = desc->f32_08 * scale_val;
            actor->vel_204 = desc->f32_04 * scale_val;
            actor->vel_20c = desc->f32_0c * scale_val;
            actor->prev_pos = actor->pos;

            EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->vel_208, actor->vel_204);

            probe_failed = 0;
            if (actor->push_work_1a0.wall_blocked_10 != 0U) {
                probe_failed = 1;
            } else if (actor->slot_link->descriptor->skip_ground_turn_136 == 0U && actor->push_work_1a0.ground_state_1f != 0U) {
                probe_failed = 1;
            } else {
                f32 height_limit = actor->vel_204 + actor->vel_204;

                delta_y = g_egfield_spawn_pos.base.pos.y - actor->pos.y;
                if (0.0f <= delta_y) {
                    if (height_limit < delta_y) {
                        probe_failed = 1;
                    }
                } else {
                    if (height_limit < -delta_y) {
                        probe_failed = 1;
                    }
                }
            }

            if (probe_failed != 0) {
                s32 item_idx;

                eg_w7_zero_actor(actor, 0x88U);
                for (item_idx = 7; item_idx >= 0; item_idx -= 1) {
                    actor->item_slots[item_idx] = -1;
                }
                actor->record_index = (s16)slot_idx;
                actor->faction_kind_141 = 3U;
                return;
            }

            actor->pos.y = actor->push_work_1a0.y - actor->slot_link->descriptor->y_offset_128;
            EgEquip_InitActorByPattern(actor);
            eg_w7_copy_spawn_offset(&actor->spawn_offset_1f0, &g_egactor_spawn_offsets[primary_slot], 4U);

            actor->lock_motion_211 = 1U;
            motion->angle_14 = actor->angle;
            motion->radius_18 = spawn_radius;
            g_egequip_init_flag += 1U;
            actor->active_state_143 = 0U;
            actor->spawn_blocked_212 = 0;
            return;
        }
    }
}

void EgEquip_SelectNextActionPhase(EgEquipW7Actor *actor, EgEquipW7MotionState *motion) {
    u8 phase = motion->phase_68;
    s32 retry;

    if (phase == 0U || phase == 1U) {
        if (actor->slot_link->descriptor->charge_reaction_mode_138 == 0U) {
            motion->mode_08 = 4U;
            motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, 1);
            return;
        }

        for (retry = 9; retry != -1; retry -= 1) {
            if (EgEquip_InitRandomFallbackTarget(actor, motion) != 0) {
                motion->move_speed_b8 = motion->move_speed_44;
                motion->mode_08 = 1U;
                motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, 1);
                motion->active_67 = 0U;
                break;
            }
        }

        if (motion->mode_08 == 0xFEU) {
            motion->mode_08 = (phase == 0U) ? 5U : 4U;
            motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, 1);
        }
        return;
    }

    if (phase != 2U) {
        return;
    }

    if (motion->sub_flag_6a == 0U) {
        u32 roll = (((u32)rand() & 0xFFFFU) * 100U) >> 16;

        if ((u32)motion->prob_61 < roll) {
            motion->state_60 = 0U;
            motion->prob_61 = 100U;
        } else {
            s32 denom = (s32)actor->slot_link->descriptor->u8_6f + 1;

            motion->state_60 = 1U;
            motion->prob_61 = (u8)((s32)motion->prob_61 - (50 / denom));
        }
    } else {
        motion->state_60 = 0U;
        motion->prob_61 = 100U;
    }

    for (retry = 9; retry != -1; retry -= 1) {
        if (motion->state_60 == 0U) {
            EgEquipW7ActorDescriptor *desc = actor->slot_link->descriptor;

            if (desc->charge_reaction_mode_138 == 0U) {
                motion->mode_08 = 4U;
                motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, 1);
                return;
            }

            {
                u32 roll = (((u32)rand() & 0xFFFFU) * 100U) >> 16;
                u32 thresh = 100U - (u32)(80 / ((s32)desc->u8_6f + 1));

                if (thresh < roll) {
                    s32 slot_kind;

                    if ((rand() & 3) != 0) {
                        motion->mode_08 = 2U;
                        slot_kind = 0;
                    } else {
                        motion->mode_08 = 3U;
                        slot_kind = 2;
                    }
                    motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, slot_kind);
                } else {
                    f32 radius = motion->radius_18;

                    if (eg_w7_f32_from_bits(0x46000000U) < radius &&
                        (motion->flags_00 & 0x10000000U) != 0U) {
                        motion->mode_08 = 8U;
                    } else if (desc->s8_6e != -1) {
                        s32 slot_kind = 1;

                        motion->mode_08 = 6U;
                        if (eg_w7_f32_from_bits(0x45800000U) < radius) {
                            slot_kind = 2;
                        }
                        motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, slot_kind);
                        motion->b6 = (u8)desc->s8_6e;
                        desc = actor->slot_link->descriptor;
                        EgCore_TriggerEntityAttachment(actor, (s32)desc->actions_80[motion->b6].sfx_slot_offset_01 + 7);
                    }
                }
            }
        } else if (motion->state_60 == 1U) {
            EgEquipW7ActorDescriptor *desc = actor->slot_link->descriptor;
            s32 weights[4];
            s32 total_weight = 0;
            s32 idx;

            for (idx = 3; idx != -1; idx -= 1) {
                weights[idx] = 0;
                if (desc->actions_80[idx].anim_00 != 0xFFU && desc->actions_80[idx].action_disabled_02 == 0U) {
                    f32 cur_val = motion->float_1c;
                    f32 max_val = motion->ranges_80[idx].max_val;

                    if (cur_val < max_val) {
                        s32 diff = (s32)(max_val - cur_val);

                        if (diff < 10000) {
                            weights[idx] = 100 - (diff / 100);
                        }
                    } else {
                        f32 min_val = motion->ranges_80[idx].min_val;

                        if (min_val < cur_val) {
                            s32 diff = (s32)(cur_val - min_val);

                            if (diff < 20000) {
                                weights[idx] = 100 - (diff / 200);
                            }
                        } else {
                            weights[idx] = 100;
                        }
                    }

                    if (desc->u8_72 != 0U) {
                        if (desc->actions_80[idx].sfx_slot_offset_01 != 0U) {
                            weights[idx] /= 2;
                        } else {
                            weights[idx] <<= 1;
                        }
                    } else {
                        if (desc->actions_80[idx].sfx_slot_offset_01 == 0U) {
                            weights[idx] /= 2;
                        } else {
                            weights[idx] <<= 1;
                        }
                    }

                    total_weight += weights[idx];
                }
            }

            if (total_weight != 0) {
                s32 roll = (s32)((((u32)rand() & 0xFFFFU) * (u32)total_weight) >> 16);
                s32 accum = 0;

                for (idx = 0; idx < 4; idx += 1) {
                    accum += weights[idx];
                    if (roll < accum) {
                        break;
                    }
                }

                motion->b6 = (u8)idx;
                motion->mode_08 = 6U;
                motion->action_active_66 = 1U;
                motion->anim_id_09 = actor->slot_link->descriptor->actions_80[idx].anim_00;

                if (motion->ranges_80[idx].min_val < motion->float_1c) {
                    motion->active_67 = 0U;
                    EgCore_TriggerEntityAttachment(actor, 5);
                } else {
                    f32 diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
                    u8 action_flag = actor->slot_link->descriptor->actions_80[motion->mode_08].sfx_slot_offset_01;

                    if (action_flag != 0U) {
                        motion->active_67 = (diff < g_egequip_w7_turn_thresh_a) ? 4U : 3U;
                    } else {
                        motion->active_67 = (diff < g_egequip_w7_turn_thresh_b) ? 4U : 3U;
                    }
                    desc = actor->slot_link->descriptor;
                    EgCore_TriggerEntityAttachment(actor, (s32)desc->actions_80[motion->b6].sfx_slot_offset_01 + 7);
                }
            } else if (desc->charge_reaction_mode_138 != 0U) {
                if ((motion->flags_00 & 0x10000000U) != 0U &&
                    eg_w7_f32_from_bits(0x46000000U) < motion->radius_18) {
                    motion->mode_08 = 8U;
                } else {
                    motion->mode_08 = 4U;
                }
            } else {
                f32 diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);

                if (diff < g_egequip_w7_turn_thresh_c) {
                    motion->mode_08 = 6U;
                    motion->anim_id_09 = 12U;
                    desc = actor->slot_link->descriptor;
                    EgCore_TriggerEntityAttachment(actor, (s32)desc->actions_80[motion->b6].sfx_slot_offset_01 + 7);
                } else {
                    motion->anim_id_09 = 0U;
                    motion->mode_08 = 5U;
                }
            }
        }

        if (motion->mode_08 != 0xFEU && EgEquip_SetupActionMoveProbe(actor, motion, 0) != 0) {
            return;
        }
    }

    motion->mode_08 = 4U;
    motion->anim_id_09 = (u8)Equip_GetSlotAttribute(actor, motion, 1);
}

s32 EgEquip_SetupChargeMovePhase(EgEquipW7Actor *actor, EgEquipW7MotionState *motion, s32 step_count) {
    u32 hit_sub = ((u32)actor->hit_flags_152 >> 1) & 0x7FU;
    u8 sub_mode;
    f32 diff;

    motion->b4 = (u8)hit_sub;
    if (hit_sub == 4U) {
        return 0;
    }

    if (hit_sub == 1U || hit_sub == 3U || hit_sub == 5U) {
        if (hit_sub == 5U) {
            motion->move_speed_b8 = actor->slot_link->descriptor->f32_110;
        } else {
            s32 hp_val = (s16)actor->u16_200;

            if (hp_val < step_count) {
                motion->move_speed_b8 = (actor->slot_link->descriptor->f32_110 * (f32)step_count) / (f32)hp_val;
            } else {
                motion->move_speed_b8 = actor->slot_link->descriptor->f32_110;
            }
        }

        motion->move_decel_bc = actor->slot_link->descriptor->f32_114;
        if ((step_count * 20) < (s32)(s16)actor->u16_200 && motion->b4 == 5U) {
            motion->b4 = 0U;
            motion->anim_id_09 = 16U;
        } else {
            motion->anim_id_09 = ((motion->flags_00 & 0x01000000U) != 0U) ? 24U : 16U;
        }

        if (motion->anim_id_09 != 16U) {
            diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
            if (g_egequip_w7_charge_turn_thresh_c < diff) {
                motion->anim_id_09 = ((motion->flags_00 & 0x04000000U) != 0U) ? 26U : 24U;
            } else {
                motion->anim_id_09 = 24U;
            }
        } else if ((actor->hit_flags_152 & 1U) == 0U && (motion->flags_00 & 0x00100000U) != 0U) {
            motion->anim_id_09 = 20U;
        } else {
            diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
            if (diff < g_egequip_w7_charge_turn_thresh_a) {
                motion->anim_id_09 = 16U;
            } else {
                diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
                if (g_egequip_w7_charge_turn_thresh_b < diff) {
                    motion->anim_id_09 = ((motion->flags_00 & 0x00020000U) != 0U) ? 17U : 16U;
                } else {
                    f32 signed_diff = EgUtil_AngleSignedDiff(motion->angle_14, actor->angle);

                    if (0.0f < signed_diff) {
                        motion->anim_id_09 = ((motion->flags_00 & 0x00040000U) != 0U) ? 18U : 16U;
                    } else {
                        motion->anim_id_09 = ((motion->flags_00 & 0x00080000U) != 0U) ? 19U : 16U;
                    }
                }
            }
        }

        if ((motion->flags_00 & 0x05000000U) != 0U) {
            motion->trigger_frame_c4 = (s16)actor->slot_link->descriptor->u16_12c;
        } else {
            s32 hp_val = (s16)actor->u16_200;

            if (hp_val < step_count) {
                motion->trigger_frame_c4 = 20;
            } else {
                motion->trigger_frame_c4 = (s16)((step_count * 20) / hp_val);
            }
        }

        motion->move_angle_c0 = motion->angle_14;
        motion->mode_08 = 10U;
        return 1;
    }

    if ((motion->flags_00 & 0x05000000U) == 0U) {
        return 0;
    }

    {
        s32 hp_val = (s16)actor->u16_200;
        s32 ratio = (step_count * 100) / hp_val;

        if (actor->slot_link->descriptor->persist_mode_b_135 != 0U) {
            if (ratio < 10) {
                return 0;
            }
        } else {
            if (ratio < 5) {
                return 0;
            }
        }

        motion->trigger_frame_c4 = (s16)((ratio / 5) + 1);
    }

    diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
    if (diff < g_egequip_w7_charge_turn_thresh_d) {
        motion->anim_id_09 = 16U;
    } else {
        diff = EgUtil_AngleAbsDiff(motion->angle_14, actor->angle);
        if (g_egequip_w7_charge_turn_thresh_e < diff) {
            sub_mode = ((motion->flags_00 & 0x00020000U) != 0U) ? 17U : 16U;
        } else {
            f32 signed_diff = EgUtil_AngleSignedDiff(motion->angle_14, actor->angle);

            if (0.0f < signed_diff) {
                sub_mode = ((motion->flags_00 & 0x00040000U) != 0U) ? 18U : 16U;
            } else {
                sub_mode = ((motion->flags_00 & 0x00080000U) != 0U) ? 19U : 16U;
            }
        }
        motion->anim_id_09 = sub_mode;
    }

    motion->move_speed_b8 = 270.0f;
    motion->move_decel_bc = 16.0f;
    motion->trigger_frame_c4 = -1;
    motion->move_angle_c0 = motion->angle_14;
    motion->mode_08 = 10U;
    return 1;
}

void EgEquip_UpdateChargePulseColor(EgEquipW7Actor *actor, EgEquipW7MotionState *motion) {
    u8 remaining;
    u8 sub_mode;

    if (EgEquip_ProcessActorDamageReaction(actor, motion, actor->slot_link->descriptor->charge_reaction_mode_138) != 0) {
        return;
    }

    remaining = (u8)(motion->b5 - 1U);
    motion->b5 = remaining;

    if (remaining == 0U) {
        sub_mode = motion->b4;
        if (sub_mode == 1U) {
            motion->anim_id_09 = 9U;
            motion->mode_08 = 13U;
            motion->step_state_64 = 0;
        } else if (sub_mode == 0U) {
            motion->action_active_66 = 0U;
            motion->mode_08 = 0xFEU;
        } else if (sub_mode < 4U) {
            if (motion->step_state_64 > 0) {
                motion->mode_08 = 0xFEU;
            } else {
                motion->mode_08 = 13U;
                motion->anim_id_09 = 9U;
            }
            motion->action_active_66 = 0U;
        }

        actor->color_rgba[2] = 128.0f;
        actor->color_rgba[0] = 128.0f;
        actor->color_rgba[1] = 128.0f;
        return;
    }

    sub_mode = motion->b4;
    if (sub_mode == 0U) {
        f32 phase_r = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        f32 phase_g;
        f32 phase_b;

        actor->color_rgba[0] = (sinf(phase_r) * 126.0f) + 128.0f;
        phase_g = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        actor->color_rgba[1] = (sinf(phase_g) * 108.0f) + 128.0f;
        phase_b = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        actor->color_rgba[2] = 128.0f - (sinf(phase_b) * 25.0f);
    } else if (sub_mode == 1U) {
        actor->color_rgba[0] = 200.0f;
        actor->color_rgba[2] = 200.0f;
        actor->color_rgba[1] = 200.0f;
    } else if (sub_mode == 2U) {
        f32 phase_r = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        f32 phase_g;
        f32 phase_b;

        actor->color_rgba[0] = (sinf(phase_r) * 72.0f) + 128.0f;
        phase_g = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        actor->color_rgba[1] = (sinf(phase_g) * 72.0f) + 128.0f;
        phase_b = (f32)(g_egequip_default_state_id % 44U) / 7.0f;
        actor->color_rgba[2] = 128.0f - (sinf(phase_b) * 72.0f);
    }
}

void EgEquip_UpdateActionScaleFade(EgEquipW7Actor *actor, EgEquipW7MotionState *motion) {
    EgEquipW7AnimCtrl *anim_ctrl;
    u8 target_anim;
    u8 saved_anim;

    if (actor->slot_link->descriptor->skip_break_steal_137 == 0U && motion->anim_id_09 == 9U) {
        EgEquip_TryBreakOrStealTarget(actor, motion, 1, 0);
        EgEquip_IncrementActiveCount(actor);
        EgWorld_ReleaseEntitySound(actor);
        motion->mode_08 = 0xFFU;
        if (actor->slot_link->descriptor->skip_ground_turn_136 == 0U) {
            actor->angle = motion->angle_14;
        }
        EgEquip_FlushMissingVoice(actor);
        return;
    }

    EgWorld_StepFloatTowards(&actor->angle, motion->angle_14, 256.0f);
    EgField_UpdateEntityAnim(actor, (s32)motion->anim_id_09, 1);

    anim_ctrl = actor->anim_ctrl;
    if (anim_ctrl->anim_id == 0x7FU) {
        anim_ctrl->current_frame = 0U;
        return;
    }

    if (anim_ctrl->current_frame == 1U) {
        actor->visual_flag = 1U;
        actor->color_rgba[0] = 128.0f;
        actor->color_rgba[3] = 127.0f;
        actor->color_rgba[2] = 128.0f;
        actor->color_rgba[1] = 128.0f;
    } else {
        target_anim = motion->anim_id_09;
        if (anim_ctrl->anim_id == target_anim &&
            (s32)anim_ctrl->target_frame < (s32)anim_ctrl->current_frame + 2) {
            if (anim_ctrl->anim_id == 9U) {
                EgEquip_FlushMissingVoice(actor);
            }
            EgWorld_ReleaseEntitySound(actor);
        } else {
            f32 alpha_ratio;
            f32 rgb_ratio;

            actor->visual_flag = anim_ctrl->anim_id;
            if (((s32)anim_ctrl->target_frame - (s32)anim_ctrl->current_frame) < 12) {
                f32 frame_ratio = (f32)anim_ctrl->current_frame / (f32)anim_ctrl->target_frame;

                actor->scale_x = 1.0f - frame_ratio;
                actor->scale_y = frame_ratio + 1.0f;
                actor->scale_z = 1.0f - frame_ratio;
            }

            alpha_ratio = ((f32)anim_ctrl->current_frame * 127.0f) / (f32)anim_ctrl->target_frame;
            rgb_ratio = ((f32)anim_ctrl->current_frame * 128.0f) / (f32)anim_ctrl->target_frame;
            actor->color_rgba[3] = 127.0f - alpha_ratio;
            actor->color_rgba[0] = 128.0f - rgb_ratio;
            actor->color_rgba[2] = 128.0f - rgb_ratio;
            actor->color_rgba[1] = 128.0f - rgb_ratio;
        }
    }

    target_anim = motion->anim_id_09;
    saved_anim = target_anim;
    if (saved_anim == 9U) {
        anim_ctrl = actor->anim_ctrl;
        if (anim_ctrl->current_frame == (u16)(anim_ctrl->target_frame >> 1)) {
            EgEquip_TryBreakOrStealTarget(actor, motion, 1, 0);
            target_anim = motion->anim_id_09;
        }
        if (target_anim == saved_anim) {
            anim_ctrl = actor->anim_ctrl;
            if ((s32)anim_ctrl->current_frame - 2 == (s32)anim_ctrl->target_frame) {
                EgEquip_IncrementActiveCount(actor);
            }
        }
    }
}

void EgEquip_TryBreakOrStealTarget(EgEquipW7Actor *actor, EgEquipW7MotionState *motion_unused, s32 mode, s32 param) {
    u32 drop_mask = 0U;
    s32 slot_idx;
    s32 tier;

    (void)motion_unused;

    if (mode != 0) {
        EgEquipW7ActorDescriptor *desc = actor->slot_link->descriptor;

        if (desc->persist_mode_a_134 == 0U && actor->spawn_blocked_212 != 0 && actor->spawn_offset_1f0.target_id_04 != 0) {
            s16 target_id = actor->spawn_offset_1f0.target_id_04;
            s32 id_s32 = (s32)target_id;
            u16 target_u16 = (u16)actor->spawn_offset_1f0.target_id_04;

            drop_mask = 1U;
            if (id_s32 / 1000 == 8) {
                EgEquipW7InvItem *item = g_egscript_inventory_blocks[((id_s32 / 10) * 2) + (id_s32 % 10)];

                if (item->lock_flag_25 == 0U) {
                    if (EgAi_UpdateSlotEntryCount(id_s32, 0, 2) != 0) {
                        drop_mask = 0U;
                    }
                    if (EgActor_HasActiveTargetId((s32)actor->spawn_offset_1f0.target_id_04) != 0) {
                        drop_mask = 0U;
                    }
                    target_u16 = (u16)actor->spawn_offset_1f0.target_id_04;
                }
            }

            {
                s32 check_id = (s32)(s16)target_u16;

                if ((check_id / 1000) < 4) {
                    EgEquipW7InvItem *item = g_egscript_inventory_blocks[((check_id / 10) * 2) + (check_id % 10)];
                    u8 equip_slot = item->equip_slot_03;

                    if (equip_slot == 2U) {
                        if (EgAi_UpdateSlotEntryCount(check_id - 10, 0, 2) != 0) {
                            drop_mask = 0U;
                        }
                        if (EgAi_UpdateSlotEntryCount((s32)actor->spawn_offset_1f0.target_id_04 + 10, 0, 2) != 0) {
                            drop_mask = 0U;
                        }
                    } else if (equip_slot < 3U) {
                        if (equip_slot == 1U) {
                            if (EgAi_UpdateSlotEntryCount(check_id + 10, 0, 2) != 0) {
                                drop_mask = 0U;
                            }
                            if (EgAi_UpdateSlotEntryCount((s32)actor->spawn_offset_1f0.target_id_04 + 20, 0, 2) != 0) {
                                drop_mask = 0U;
                            }
                        }
                    } else if (equip_slot == 3U) {
                        if (EgAi_UpdateSlotEntryCount(check_id - 20, 0, 2) != 0) {
                            drop_mask = 0U;
                        }
                        if (EgAi_UpdateSlotEntryCount((s32)actor->spawn_offset_1f0.target_id_04 - 10, 0, 2) != 0) {
                            drop_mask = 0U;
                        }
                    }
                }
            }
        } else {
            for (slot_idx = 0; slot_idx < 3; slot_idx += 1) {
                EgEquipW7ActorDescriptor *cur_desc = actor->slot_link->descriptor;
                s32 drop_id;
                s32 chance;
                s16 stat_20;
                s16 stat_22;

                if (cur_desc->u8_11e[slot_idx] == 0U) {
                    continue;
                }

                drop_id = (s32)cur_desc->s16_118[slot_idx];
                if (drop_id == -1) {
                    continue;
                }

                if (drop_id / 1000 == 8) {
                    if ((drop_id % 10) != (s32)(g_egcore_party_status.parity & 1U)) {
                        continue;
                    }
                    {
                        EgEquipW7InvItem *item = g_egscript_inventory_blocks[((drop_id / 10) * 2) + (drop_id % 10)];

                        if (item->lock_flag_25 != 0U) {
                            continue;
                        }
                    }
                } else {
                    if (EgAi_UpdateSlotEntryCount(drop_id, 0, 2) != 0) {
                        continue;
                    }
                    if (EgActor_HasActiveTargetId((s32)actor->slot_link->descriptor->s16_118[slot_idx]) != 0) {
                        continue;
                    }
                }

                {
                    s32 cur_id = (s32)actor->slot_link->descriptor->s16_118[slot_idx];

                    if ((cur_id / 1000) < 4) {
                        EgEquipW7InvItem *item = g_egscript_inventory_blocks[((cur_id / 10) * 2) + (cur_id % 10)];
                        u8 equip_slot = item->equip_slot_03;

                        if (equip_slot == 2U) {
                            if (EgAi_UpdateSlotEntryCount(cur_id - 10, 0, 2) != 0) {
                                continue;
                            }
                            if (EgAi_UpdateSlotEntryCount((s32)actor->slot_link->descriptor->s16_118[slot_idx] + 10, 0, 2) != 0) {
                                continue;
                            }
                        } else if (equip_slot < 3U) {
                            if (equip_slot == 1U) {
                                if (EgAi_UpdateSlotEntryCount(cur_id + 10, 0, 2) != 0) {
                                    continue;
                                }
                                if (EgAi_UpdateSlotEntryCount((s32)actor->slot_link->descriptor->s16_118[slot_idx] + 20, 0, 2) != 0) {
                                    continue;
                                }
                            }
                        } else if (equip_slot == 3U) {
                            if (EgAi_UpdateSlotEntryCount(cur_id - 20, 0, 2) != 0) {
                                continue;
                            }
                            if (EgAi_UpdateSlotEntryCount((s32)actor->slot_link->descriptor->s16_118[slot_idx] - 10, 0, 2) != 0) {
                                continue;
                            }
                        }
                    }
                }

                stat_20 = g_egcore_party_status.stat_20;
                stat_22 = g_egcore_party_status.stat_22;
                cur_desc = actor->slot_link->descriptor;
                chance = (s32)cur_desc->u8_11e[slot_idx] + (((s32)stat_20 - (s32)stat_22) / 50) +
                         (((stat_20 << 4) - stat_20) / 999);
                if (chance < 0) {
                    continue;
                }

                if ((((u32)rand() & 0xFFFFU) * 100U) >> 16 < (u32)chance) {
                    drop_mask = (1U << (u32)slot_idx) & 0xFFU;
                    break;
                }
            }
        }
    } else {
        s32 scaled_param = param * 100;

        for (tier = 0; tier < 3; tier += 1) {
            s32 rate = 0;

            if (tier == 0) {
                if (param >= 0) {
                    s32 ratio = scaled_param / (s16)actor->u16_200;

                    if (ratio >= 41) {
                        rate = 15;
                    } else if (ratio >= 31) {
                        rate = 10;
                    } else if (ratio >= 21) {
                        rate = 7;
                    } else if (ratio >= 11) {
                        rate = 5;
                    } else if (ratio >= 6) {
                        rate = 3;
                    } else {
                        rate = 0;
                    }
                }
            } else if (tier == 1) {
                if (param >= 0) {
                    s32 ratio = scaled_param / (s16)actor->u16_200;

                    if (ratio >= 41) {
                        rate = 20;
                    } else if (ratio >= 31) {
                        rate = 15;
                    } else if (ratio >= 21) {
                        rate = 10;
                    } else if (ratio >= 11) {
                        rate = 7;
                    } else if (ratio >= 6) {
                        rate = 5;
                    } else {
                        rate = 3;
                    }
                }
            } else {
                if (param >= 0) {
                    s32 ratio = scaled_param / (s16)actor->u16_200;

                    if (ratio >= 41) {
                        rate = 30;
                    } else if (ratio >= 31) {
                        rate = 20;
                    } else if (ratio >= 21) {
                        rate = 15;
                    } else if (ratio >= 11) {
                        rate = 10;
                    } else if (ratio >= 6) {
                        rate = 7;
                    } else {
                        rate = 0;
                    }
                }
            }

            if (rate != 0) {
                s32 denom = 100 - (g_egcore_party_status.stat_20 / 10);
                s32 steal_chance = ((rate * 120) / denom) * (s32)actor->slot_link->descriptor->s16_14 / 100;
                u32 roll = (((u32)rand() & 0xFFFFU) * 100U) >> 16;

                if (roll < (u32)steal_chance) {
                    drop_mask = (drop_mask | (1U << (u32)(tier + 3))) & 0xFFU;
                }
            }
        }
    }

    if (drop_mask == 0U) {
        return;
    }

    for (slot_idx = 5; slot_idx != -1; slot_idx -= 1) {
        if ((((s32)drop_mask >> slot_idx) & 1) == 0) {
            continue;
        }

        if (slot_idx < 3) {
            EgEquipW7ActorDescriptor *desc = actor->slot_link->descriptor;

            if (desc->persist_mode_a_134 != 0U || actor->spawn_blocked_212 != 0) {
                if (actor->spawn_offset_1f0.target_id_04 != 0) {
                    EgAi_SpawnDynamicEntity(actor, (s32)actor->spawn_offset_1f0.target_id_04, 1);
                    return;
                }
            }
            EgAi_SpawnDynamicEntity(actor, (s32)actor->slot_link->descriptor->s16_118[slot_idx], 0);
            return;
        }

        EgAi_SpawnDynamicEntity(actor, slot_idx + 0x2325, 0);
    }
}

void EgEquip_HandleAttackHitReaction(EgEquipW7Actor *actor, EgEquipW7Actor *other_actor) {
    EgEquipW7Actor *cur_actor = actor;
    s32 hops;

    if (actor == NULL || actor->slot_link == NULL) {
        return;
    }

    if (actor->faction_kind_141 != 3U) {
        for (hops = 1; hops != 3; hops += 1) {
            cur_actor = g_egmenu_tasks[cur_actor->record_index].actor_18;
            if (cur_actor == NULL || cur_actor->slot_link == NULL) {
                return;
            }
            if (cur_actor->faction_kind_141 == 3U) {
                break;
            }
        }

        if (hops == 3) {
            g_egmenu_tasks[actor->record_index].state_14 = 1;
            return;
        }
    }

    if (cur_actor == NULL || cur_actor->slot_link == NULL) {
        return;
    }

    if (other_actor->faction_kind_141 != 0U) {
        return;
    }

    {
        EgEquipW7MotionState *motion = &g_egcore_model_specs[cur_actor->record_index];
        u8 hit_mode = g_egequip_w7_player_hit_mode;
        u32 anim_val;
        u32 sub_idx;
        s8 react_mode;

        if (hit_mode != 1U) {
            return;
        }

        anim_val = motion->anim_id_09;
        sub_idx = anim_val - 12U;
        if (sub_idx >= 4U) {
            anim_val = cur_actor->anim_ctrl->anim_id;
            sub_idx = anim_val - 12U;
            if (sub_idx >= 4U) {
                return;
            }
        }

        react_mode = cur_actor->slot_link->descriptor->actions_80[motion->b6].hit_mode_03;
        if (react_mode == 0) {
            u32 target_tag = anim_val + 20U;

            if (ActorModel_HasPartTag(cur_actor, (s32)target_tag) != -1 &&
                ((((s32)motion->flags_04 >> sub_idx) & 1) != 0)) {
                motion->action_active_66 = hit_mode;
                motion->mode_08 = 15U;
                motion->anim_id_09 = (u8)target_tag;
            }

            EgScript_UpdateEquipDurability((s32)g_egcore_party_status.slot_83[g_egcore_party_status.parity & 1U][0], 1, 0);
            EgCore_UpdateActorAttachStatus(&g_egfield_spawn_pos.base, 9);
            other_actor->hit_flags_150 &= 0xFFFEU;
            return;
        }

        if ((s32)react_mode == (s32)hit_mode) {
            s16 new_timer = (s16)(other_actor->hit_timer_154 / 10);

            if (new_timer != 0) {
                other_actor->hit_timer_154 = new_timer;
            } else {
                other_actor->hit_timer_154 = (s16)react_mode;
            }
            other_actor->hit_flags_150 |= 1U;
        }

        EgScript_UpdateEquipDurability((s32)g_egcore_party_status.slot_83[g_egcore_party_status.parity & 1U][0], 1, 0);
        EgCore_UpdateActorAttachStatus(&g_egfield_spawn_pos.base, 15);
    }
}
