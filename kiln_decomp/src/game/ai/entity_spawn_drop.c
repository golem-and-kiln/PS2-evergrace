#include "ai/entity_spawn_drop.h"

void EgAi_UpdateEntityOrbitBobAndSpawn(EgAiEntity *entity, EgAiState *state) {
    f32 angle_diff;
    f32 target_angle;
    f32 radius;
    f32 base_y;
    f32 bob_phase;
    u32 cycle_tick;
    EgAiSpawnedParticle *particle;

    EgEquip_UpdateEntityVisualScale(entity, state);
    EgField_UpdateEntityAnim(entity, 0, 1);

    state->pos_d0.y = entity->pos_00.y;
    EgAiVec3 *entity_pos = egai_w6_entity_pos_vec3(entity);
    EgWorld_StepVec3Towards(egai_w6_state_pos_d0(state), entity_pos, 120.0f);

    angle_diff = EgUtil_AngleSignedDiff(state->angle_14, g_egfield_spawn_pos.yaw_24);
    if (g_egai_w6_orbit_pos_thresh < angle_diff) {
        target_angle = entity->rot_20.y + g_egai_w6_orbit_pos_angle_off;
        radius = g_egai_w6_orbit_pos_radius;
        state->pos_d0.x = g_egfield_spawn_pos.x + (sinf(target_angle) * radius);
        state->pos_d0.z = g_egfield_spawn_pos.z + (CRT__cosf(target_angle) * radius);
    } else {
        angle_diff = EgUtil_AngleSignedDiff(state->angle_14, g_egfield_spawn_pos.yaw_24);
        if (angle_diff < g_egai_w6_orbit_neg_thresh) {
            target_angle = entity->rot_20.y - g_egai_w6_orbit_neg_angle_off;
            radius = g_egai_w6_orbit_neg_radius;
            state->pos_d0.x = g_egfield_spawn_pos.x + (sinf(target_angle) * radius);
            state->pos_d0.z = g_egfield_spawn_pos.z + (CRT__cosf(target_angle) * radius);
        } else {
            radius = g_egai_w6_orbit_back_radius;
            state->pos_d0.x = g_egfield_spawn_pos.x - (sinf(g_egfield_spawn_pos.yaw_24) * radius);
            state->pos_d0.z = g_egfield_spawn_pos.z - (CRT__cosf(g_egfield_spawn_pos.yaw_24) * radius);
        }
    }

    cycle_tick = (g_egequip_default_state_id + (u32)(s32)entity->slot_index_13c) % 0x84U;
    bob_phase = (f32)cycle_tick;
    base_y = g_egfield_spawn_pos.y - g_egfield_spawn_pos.hover_offset_2b4;
    entity->pos_00.y = base_y - (sinf(bob_phase / 21.0f) * 128.0f);

    EgWorld_StepWrappedAngle(
        &entity->rot_20.y,
        state->angle_14,
        entity->model_data_110->config_24->turn_rate_74 * g_egai_w6_orbit_turn_scale);

    particle = EgActor_AllocDrawPacket(
        entity,
        0,
        0x9040,
        10,
        &entity->pos_00,
        &entity->rot_20,
        EgEquip_HandleAttackHitReaction,
        420.0f);
    if (particle != NULL) {
        particle->particle_active_35 = 0;
    }
}

void EgAi_UpdateEntityDeathAndPhase(EgAiEntity *entity, EgAiState *state) {
    EgAiAnimState *anim;
    s32 i;
    f32 scale_delta;
    f32 fade_a;
    f32 fade_b;

    if (entity->model_data_110->config_24->death_skip_137 != 0) {
        if (state->phase_09 == 9) {
            EgEquip_TryBreakOrStealTarget(entity, state, 1, 0);
            EgEquip_IncrementActiveCount(entity);
        }
        EgWorld_ReleaseEntitySound(entity);
        entity->alpha_208 = 1.0f;
        state->prev_phase_08 = 0xFF;
        if (entity->model_data_110->config_24->keep_y_136 == 0) {
            entity->pos_00.y = entity->u_1a4.saved_y_1a4;
        }
        EgEquip_FlushMissingVoice(entity, state);
        return;
    }

    EgWorld_StepFloatTowards(&entity->pos_00.y, entity->u_1a4.saved_y_1a4, 256.0f);
    EgField_UpdateEntityAnim(entity, state->phase_09, 1);

    anim = entity->anim_118;
    if (anim->state_04 == 0x7F) {
        return;
    }

    if (anim->frame_06 == 1) {
        entity->color_100 = 128.0f;
        entity->color_10c = 127.0f;
        entity->color_108 = 128.0f;
        entity->color_104 = 128.0f;
    } else if (anim->state_04 == 1 && anim->frame_06 >= anim->duration_08) {
        if (state->phase_09 == 9) {
            EgEquip_FlushMissingVoice(entity, state);
        }
        EgWorld_ReleaseEntitySound(entity);
        for (i = 0; i < EG_AI_W6_DYNAMIC_ENTITY_COUNT; i++) {
            EgAiModelData *m = g_egboot_static_nodes_220[i].model_data_110;
            if (m != NULL && m->item_id_02 == 0x4D) {
                entity->pos_00 = g_egboot_static_nodes_220[i].pos_00;
                entity->rot_20.y = g_egboot_static_nodes_220[i].rot_20.y;
                break;
            }
        }
        EgEquip_InitActorByPattern(entity);
        entity->prev_pos_10 = entity->pos_00;
        entity->active_211 = 1;
        entity->scale_30.x = 1.0f;
        entity->color_100 = 128.0f;
        entity->color_10c = 127.0f;
        entity->init_active_143 = 0;
        entity->scale_30.z = 1.0f;
        entity->scale_30.y = 1.0f;
        entity->color_108 = 128.0f;
        entity->color_104 = 128.0f;
    } else {
        if ((s32)anim->duration_08 - (s32)anim->frame_06 < 12) {
            scale_delta = (f32)anim->frame_06 / (f32)anim->duration_08;
            entity->scale_30.x = 1.0f - scale_delta;
            entity->scale_30.y = scale_delta + 1.0f;
            entity->scale_30.z = 1.0f - ((f32)anim->frame_06 / (f32)anim->duration_08);
        }
        fade_a = 128.0f - (((f32)anim->frame_06 * 128.0f) / (f32)anim->duration_08);
        fade_b = 127.0f - (((f32)anim->frame_06 * 127.0f) / (f32)anim->duration_08);
        entity->color_10c = fade_b;
        entity->color_100 = fade_a;
        entity->color_108 = fade_a;
        entity->color_104 = fade_a;
    }

    if (state->phase_09 == 9) {
        anim = entity->anim_118;
        if (anim->frame_06 == (anim->duration_08 >> 1)) {
            EgEquip_TryBreakOrStealTarget(entity, state, 1, 0);
            EgEquip_IncrementActiveCount(entity);
        }
    }
}

static void egai_w6_step_companion_yaw(EgAiEntity *entity, f32 target_yaw, f32 dist) {
    f32 turn_rate = entity->model_data_110->config_24->anim_turn_rate_78;
    f32 cur_yaw = entity->rot_20.y;

    if (dist >= 1000.0f) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, target_yaw, turn_rate * g_egai_w6_yaw_scale_far);
        return;
    }

    if (cur_yaw < g_egai_w6_yaw_thresh_0) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_0, turn_rate * g_egai_w6_yaw_scale_0);
    } else if (cur_yaw < g_egai_w6_yaw_thresh_1) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_1, turn_rate * g_egai_w6_yaw_scale_1);
    } else if (cur_yaw < g_egai_w6_yaw_thresh_2) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_2, turn_rate * g_egai_w6_yaw_scale_2);
    } else if (cur_yaw < g_egai_w6_yaw_thresh_3) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, 0.0f, turn_rate * g_egai_w6_yaw_scale_3);
    } else if (cur_yaw < g_egai_w6_yaw_thresh_4) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_4, turn_rate * g_egai_w6_yaw_scale_4);
    } else if (cur_yaw < g_egai_w6_yaw_thresh_5) {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_5, turn_rate * g_egai_w6_yaw_scale_5);
    } else {
        EgWorld_StepWrappedAngle(&entity->rot_20.y, g_egai_w6_yaw_target_6, turn_rate * g_egai_w6_yaw_scale_6);
    }
}

void EgAi_UpdateCompanionBehavior(EgAiEntity *entity, EgAiState *state) {
    u8 mode;
    u8 sub;
    EgAiWorldObject *obj;
    EgAiAnimState *anim;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 target_yaw;
    s32 i;

    EgField_UpdateEntityAnim(entity, state->phase_09, 0);

    mode = state->mode_b6;
    if (mode == 1) {
        EgAiAnimConfig *cfg = entity->anim_118->cfg_14;
        entity->pos_00.x -= cfg->move_x_28 * sinf(entity->rot_20.y);
        cfg = entity->anim_118->cfg_14;
        entity->pos_00.z -= cfg->move_x_28 * CRT__cosf(entity->rot_20.y);
        cfg = entity->anim_118->cfg_14;
        entity->pos_00.x -= cfg->move_z_20 * CRT__cosf(entity->rot_20.y);
        cfg = entity->anim_118->cfg_14;
        entity->pos_00.z += cfg->move_z_20 * sinf(entity->rot_20.y);
        entity->pos_00.y += entity->anim_118->cfg_14->move_y_24;
    } else if (mode == 2) {
        if (state->phase_09 == 0x0E) {
            entity->pos_00.x += sinf(entity->rot_20.y) * 300.0f;
            entity->pos_00.z += CRT__cosf(entity->rot_20.y) * 300.0f;
        }
        if (state->phase_09 == 0x3E) {
            entity->pos_00.x += sinf(entity->rot_20.y) * 100.0f;
            entity->pos_00.z += CRT__cosf(entity->rot_20.y) * 100.0f;
        }
        anim = entity->anim_118;
        if (anim->state_04 != state->phase_09) {
            return;
        }
        if (anim->frame_06 < anim->duration_08) {
            return;
        }
        if (state->phase_09 == 1) {
            state->phase_09 = 0x3E;
            entity->anim_118->frame_06 = 0;
        } else if (state->phase_09 == 0x3C) {
            state->phase_09 = 1;
            entity->anim_118->frame_06 = 0;
        }
    } else if (mode == 0) {
        sub = state->sub_67;
        if (sub == 0) {
            obj = EgActor_FindNearbyWorldObject();
            state->target_obj_e4 = obj;
            if (obj == NULL) {
                state->action_active_66 = 0;
                state->action_6a = entity->model_data_110->config_24->behavior_entry_8c[(s32)state->mode_b6 * 0x18];
                return;
            }
            entity->pos_00.x += sinf(entity->rot_20.y) * 100.0f;
            entity->pos_00.z += CRT__cosf(entity->rot_20.y) * 100.0f;
            state->step_moved_62 = 1;
            for (i = 6; i >= 0; i--) {
                entity->model_data_110->config_24->flags_109[i] = 1;
            }
            state->sub_67++;
        } else if (sub == 1) {
            obj = state->target_obj_e4;
            dx = obj->x - entity->pos_00.x;
            dz = obj->z - entity->pos_00.z;
            dist = sqrtf((dx * dx) + (dz * dz));
            target_yaw = atan2f(dx, dz);
            if (dist < 100.0f) {
                obj = state->target_obj_e4;
                entity->pos_00.x = obj->x;
                entity->pos_00.z = obj->z;
                state->phase_09 = 0x0C;
                state->sub_67++;
            } else {
                egai_w6_step_companion_yaw(entity, target_yaw, dist);
                entity->pos_00.x += sinf(target_yaw) * 100.0f;
                entity->pos_00.z += CRT__cosf(target_yaw) * 100.0f;
            }
            anim = entity->anim_118;
            if (anim->state_04 != state->phase_09) {
                return;
            }
            if (anim->frame_06 < anim->duration_08) {
                return;
            }
            anim->frame_06 = 0;
        } else if (sub == 2) {
            anim = entity->anim_118;
            if (anim->frame_06 == 0x12C) {
                obj = state->target_obj_e4;
                EgRender_FlushBuffers(obj->script_id_1e1, obj);
                for (i = 6; i >= 0; i--) {
                    entity->model_data_110->config_24->flags_109[i] = state->saved_flags_dc[i];
                }
            }
        }
    }

    anim = entity->anim_118;
    if (anim->state_04 != state->phase_09) {
        return;
    }
    if (anim->frame_06 < anim->duration_08) {
        return;
    }

    state->action_active_66 = 0;
    state->action_6a = entity->model_data_110->config_24->behavior_entry_8c[(s32)state->mode_b6 * 0x18];
}

void EgAi_RebuildInventorySlotEntries(void) {
    s32 out_idx;
    s32 group;
    s32 slot;
    u16 offset;
    const u8 *cursor;
    EgAiModelConfig *cfg;
    EgAiSlotEntry *entry;
    u32 w;
    u8 item_id;
    u8 equipped_id;

    Memory_ZeroWords(&g_egactor_slot_entries[0].word0, 0x400U);
    g_egworld_save_chunk_a_target = g_egactor_slot_entries;
    out_idx = 0;

    for (group = 0; group < 2; group++) {
        for (slot = 0; slot < 5; slot++) {
            offset = egai_w6_group_slot_offset(g_egactor_group_table, group, slot);
            cursor = g_egactor_group_table + offset;
            while (*cursor != 0xFF) {
                item_id = *cursor;
                cfg = g_egscript_inventory_blocks[((slot * 100 + (s32)item_id) * 2) + group];
                if (cfg == NULL) {
                    continue;
                }
                entry = &g_egactor_slot_entries[out_idx];
                equipped_id = g_eganim_overlay_bank_slots[(group * 8) + slot];
                out_idx++;

                w = entry->word0;
                w = (w & ~0x4U) | ((u32)(group & 1) << 2);
                w = (w & ~0x78U) | ((u32)(slot & 0xF) << 3);
                entry->word0 = w;

                egai_w6_set_slot_byte2(entry, *cursor);

                cfg = g_egscript_inventory_blocks[((slot * 100 + (s32)(*cursor)) * 2) + group];
                w = entry->word0 & ~0x1800U;
                w |= ((u32)cfg->drop_bounce_mode_25 & 3U) << 11;
                entry->word0 = w;

                w &= ~0xC000U;
                cfg = g_egscript_inventory_blocks[((slot * 100 + (s32)(*cursor)) * 2) + group];
                entry->equip_slot_04 = cfg->equip_slot_26;

                cfg = g_egscript_inventory_blocks[((slot * 100 + (s32)(*cursor)) * 2) + group];
                w |= ((u32)cfg->item_kind_03 & 3U) << 14;
                entry->word0 = w;

                w = (w & ~3U) | 1U;
                w = (w & ~0x780U) | 0x80U;
                cfg = g_egscript_inventory_blocks[((slot * 100 + (s32)(*cursor)) * 2) + group];
                entry->val_06 = cfg->equip_val_1c;

                item_id = *cursor;
                cursor++;
                if (equipped_id == item_id) {
                    entry->word0 = w;
                }
            }
        }

        offset = egai_w6_group_extra_offset(g_egactor_group_table);
        cursor = g_egactor_group_table + offset;
        while (*cursor != 0xFF) {
            item_id = *cursor;
            cfg = g_egscript_inventory_blocks[(0x320 + (s32)item_id) * 2];
            if (cfg == NULL) {
                continue;
            }
            entry = &g_egactor_slot_entries[out_idx];
            out_idx++;

            w = entry->word0;
            w = (w & ~0x4U) | ((u32)(group & 1) << 2);
            w = (w & ~0x78U) | 0x40U;
            entry->word0 = w;

            egai_w6_set_slot_byte2(entry, *cursor);

            item_id = *cursor;
            cursor++;
            cfg = g_egscript_inventory_blocks[(0x320 + (s32)item_id) * 2];
            w = entry->word0 & ~0x1800U;
            w |= ((u32)cfg->drop_bounce_mode_25 & 3U) << 11;
            entry->word0 = w;
        }
    }
}

void EgAi_CollectDropReward(EgAiEntity *entity) {
    s32 item_id;
    s32 group;
    s32 sub_id;
    s32 idx;
    s32 blocked;
    u32 w;
    u32 cat;
    s32 count;

    item_id = (s32)entity->model_data_110->item_id_02;
    group = item_id / 1000;
    sub_id = (item_id / 10) % 100;

    EgWorld_PlaySoundEffectAtTarget(&g_egfield_spawn_pos, g_egfield_warp_sound_handle, 7, -1, 0, 0x3F, -1, -1, 0);

    if (group == 9) {
        EgCore_AddOverlayPoints((s32)entity->model_data_110->item_id_02 % 1000);
        entity->state_byte_1a2 = 1;
        return;
    }

    if (entity->sfx_id_157 != 0) {
        atof((s32)entity->sfx_id_157);
    }

    idx = PackedLookup_FindValueIndex((s32)(g_egcore_party_status.flags & 1U), group, sub_id);
    if (idx == -1) {
        Memory_ZeroWords(egai_w6_entity_words(entity), 0x6CU);
        return;
    }

    blocked = 0;
    if (group < 4) {
        w = g_egactor_slot_entries[idx].word0;
        if (((w >> 14) & 3U) == 1U) {
            blocked = 1;
            if ((g_egactor_slot_entries[idx + 1].word0 & 3U) == 0U) {
                blocked = 0;
            }
            if ((g_egactor_slot_entries[idx + 2].word0 & 3U) != 0U) {
                blocked = 1;
            }
        }
    }

    if (blocked == 0) {
        w = (g_egactor_slot_entries[idx].word0 & ~3U) | 1U;
        cat = (w >> 3) & 0xFU;
        g_egactor_slot_entries[idx].word0 = w;
        if (cat == 8U && ((w >> 11) & 3U) == 0U) {
            count = (s32)((w >> 7) & 0xFU);
            if (count < 9) {
                count++;
                g_egactor_slot_entries[idx].word0 = (w & ~0x780U) | ((u32)(count & 0xF) << 7);
            }
        } else {
            g_egactor_slot_entries[idx].word0 = (g_egactor_slot_entries[idx].word0 & ~0x780U) | 0x80U;
        }
    }

    if (entity->reward_flag_158 >= 0xC8) {
        FlagTable_SetBit(g_egequip_reward_table, (s32)entity->reward_flag_158, 1);
    }

    if (entity->timer_1a1 == 0) {
        entity->state_byte_1a2 = 1;
    }
}

static f32 egai_w6_compute_model_height_offset(EgAiModelData *model_data) {
    s32 grp = (s32)model_data->item_id_02 / 1000;
    if (grp == 8 || (grp & 1) != 0) {
        return model_data->bounds_08->max_y_14;
    }
    return model_data->bounds_08->alt_y_1c;
}

void EgAi_UpdateAllDynamicEntities(void) {
    s32 i;
    EgAiEntity *ent;
    EgAiModelData *model_data;
    EgAiModelConfig *cfg;
    u8 timer;
    u8 state_b;
    u8 bounce;
    f32 ratio;
    f32 target_y;
    s16 v_vel;

    for (i = 0; i < EG_AI_W6_DYNAMIC_ENTITY_COUNT; i++) {
        ent = egai_w6_slot_to_entity(&g_egboot_static_nodes_1b0[i]);
        if (ent->model_data_110 == NULL) {
            continue;
        }

        timer = ent->timer_1a1;
        if (timer >= 2) {
            timer--;
            ent->timer_1a1 = timer;
            if (timer == 0x50) {
                EgField_OpenEntityText(ent);
            }
            timer = ent->timer_1a1;
            if ((u32)(timer - 0x4B) < 5U) {
                ent->pos_00.y -= 120.0f;
            }
            if (timer != 1) {
                continue;
            }
            ent->state_byte_1a2 = timer;
        }

        state_b = ent->state_byte_1a2;
        if (state_b != 0) {
            if (timer == 1) {
                ratio = (f32)state_b / 60.0f;
                ent->scale_30.x = (f32)(1.0 - (f64)ratio);
                ratio = (f32)state_b / 60.0f;
                ent->scale_30.y = (f32)(1.0 - (f64)ratio);
                ratio = (f32)state_b / 60.0f;
                ent->scale_30.z = (f32)(1.0 - (f64)ratio);

                EgWorld_StepFloatTowards(&ent->pos_00.x, g_egfield_spawn_pos.x, 80.0f);
                EgWorld_StepFloatTowards(
                    &ent->pos_00.y,
                    g_egfield_spawn_pos.y - g_egfield_spawn_pos.hover_offset_2b4,
                    40.0f);
                EgWorld_StepFloatTowards(&ent->pos_00.z, g_egfield_spawn_pos.z, 80.0f);

                ent->state_byte_1a2++;
                if (ent->state_byte_1a2 == 0x3C) {
                    EgScript_ResetActorStatePreserveId(ent);
                }
                if (ent->state_byte_1a2 == 0x1E) {
                    EgAi_CollectDropReward(ent);
                }
                continue;
            }

            ratio = (f32)state_b / 12.0f;
            ent->scale_30.x = (f32)(1.0 - (f64)ratio);
            if ((s32)ent->rot_20.x == 0) {
                ent->scale_30.y = (f32)((f64)ratio + 1.0);
                ent->scale_30.z = (f32)(1.0 - (f64)((f32)ent->state_byte_1a2 / 12.0f));
            } else {
                ent->scale_30.y = (f32)(1.0 - (f64)ratio);
                ent->scale_30.z = (f32)((f64)((f32)ent->state_byte_1a2 / 12.0f) + 1.0);
            }
            ent->state_byte_1a2++;
            if (ent->state_byte_1a2 == 0x0C) {
                EgScript_ResetActorStatePreserveId(ent);
            }
            continue;
        }

        if (ent->active_1a0 == 0) {
            continue;
        }

        if (ent->spawn_flag_142 != 0) {
            model_data = ent->model_data_110;
            cfg = model_data->config_24;
            if (cfg != NULL && cfg->skip_bounds_reset_3c != 0) {
                continue;
            }
            ent->pos_00.y = ent->base_y_164 - (egai_w6_compute_model_height_offset(model_data) + 32.0f);
            continue;
        }

        if (ent->model_data_110->item_id_02 >= 0x1F40) {
            ent->rot_20.y = EgUtil_WrapAngle(ent->rot_20.y + g_egai_w6_spin_yaw_step);
        }
        EgScript_UpdateActorBoundsAndCollision(ent);

        bounce = ent->bounce_1a3;
        if (bounce == 0) {
            model_data = ent->model_data_110;
            cfg = model_data->config_24;
            if (cfg != NULL && cfg->skip_bounds_reset_3c != 0) {
                continue;
            }
            ent->pos_00.y = ent->base_y_164 - (egai_w6_compute_model_height_offset(model_data) + 32.0f);
            continue;
        }

        if (bounce >= 2) {
            if (ent->pos_00.x != ent->prev_pos_10.x || ent->pos_00.z != ent->prev_pos_10.z) {
                ent->rot_20.y = EgUtil_WrapAngle(ent->rot_20.y + g_egai_w6_bounce_yaw_step);
                ent->bounce_1a3 += 2;
            }
            ent->pos_00.x += sinf(ent->step_angle_1a8) * (f32)(0x1000 >> ent->u_1a4.bounce.bounce_shift_1a4);
            ent->pos_00.z += CRT__cosf(ent->step_angle_1a8) * (f32)(0x1000 >> ent->u_1a4.bounce.bounce_shift_1a4);
            bounce = ent->bounce_1a3;
        }

        if (bounce == 1) {
            model_data = ent->model_data_110;
            ent->pos_00.y = ent->base_y_164 - (egai_w6_compute_model_height_offset(model_data) + 32.0f);
            cfg = model_data->config_24;
            if (cfg != NULL && cfg->drop_bounce_mode_25 != 0) {
                ent->bounce_1a3 = 0;
                continue;
            }
            if (g_egcore_overlay_locked != 0) {
                continue;
            }
            if ((g_egequip_default_state_id & 3U) == 0U) {
                f32 c = ent->color_100 - 1.0f;
                ent->color_100 = c;
                ent->color_10c = c;
                ent->color_108 = c;
                ent->color_104 = c;
            }
            if (ent->color_100 == 48.0f) {
                ent->alpha_flag_13f = 1;
            }
            if (ent->color_100 == 24.0f) {
                EgScript_ResetActorStatePreserveId(ent);
            }
        } else if ((bounce & 1U) != 0U) {
            v_vel = ent->u_1a4.bounce.bounce_vel_1a6;
            if (10 - (s32)bounce < (s32)v_vel) {
                ent->u_1a4.bounce.bounce_vel_1a6 = (s16)((s32)(u16)v_vel + (s32)bounce - 10);
            } else {
                ent->bounce_1a3 = (u8)(bounce - 1U);
            }
            if (ent->pos_00.y < ent->prev_pos_10.y) {
                ent->pos_00.y -= (f32)ent->u_1a4.bounce.bounce_vel_1a6;
            } else {
                if ((ent->bounce_1a3 & 1U) != 0U) {
                    ent->bounce_1a3--;
                }
                ent->u_1a4.bounce.bounce_vel_1a6 = 0;
            }
        } else {
            v_vel = (s16)((s32)(u16)ent->u_1a4.bounce.bounce_vel_1a6 - ((s32)bounce - 9));
            ent->u_1a4.bounce.bounce_vel_1a6 = v_vel;
            if (ent->ground_bounce_check_170 != 0) {
                cfg = ent->model_data_110->config_24;
                if (cfg != NULL && cfg->drop_bounce_mode_25 != 0) {
                    ent->bounce_1a3 = 0;
                } else {
                    EgScript_ResetActorStatePreserveId(ent);
                }
                continue;
            }
            if (ent->prev_pos_10.y < ent->pos_00.y) {
                ent->bounce_1a3 = (u8)(bounce - 1U);
                continue;
            }
            if ((ent->pos_00.y - g_egactor_player_pos_y) > 2000.0f) {
                cfg = ent->model_data_110->config_24;
                if (cfg != NULL && cfg->drop_bounce_mode_25 != 0) {
                    ent->bounce_1a3 = 0;
                } else {
                    EgScript_ResetActorStatePreserveId(ent);
                }
                continue;
            }
            ent->pos_00.y += (f32)v_vel;
            target_y = ent->base_y_164 - (egai_w6_compute_model_height_offset(ent->model_data_110) + 32.0f);
            if (target_y < ent->pos_00.y) {
                ent->pos_00.y = ent->base_y_164 - (egai_w6_compute_model_height_offset(ent->model_data_110) + 32.0f);
                ent->bounce_1a3 = (u8)(bounce - 1U);
            }
        }
    }
}

s32 EgAi_SpawnDynamicEntity(EgAiEntity *owner, s32 entity_id, s32 force_replace) {
    s32 slot_idx;
    s32 tmpl_idx;
    EgAiEntity *ent;
    void *saved_cursor;
    u32 rnd;
    f32 wrapped;
    f32 angle;

    if (entity_id / 1000 == 8) {
        entity_id = (entity_id / 10) * 10;
    }

    for (slot_idx = 0; slot_idx < EG_AI_W6_DYNAMIC_ENTITY_COUNT; slot_idx++) {
        if (g_egboot_static_nodes_1b0[slot_idx].model_data_110 == NULL) {
            break;
        }
    }

    if (slot_idx == EG_AI_W6_DYNAMIC_ENTITY_COUNT && force_replace != 0) {
        for (slot_idx = 0; slot_idx < EG_AI_W6_DYNAMIC_ENTITY_COUNT; slot_idx++) {
            if (g_egboot_static_nodes_1b0[slot_idx].model_data_110->item_id_02 >= 0x2328) {
                Memory_ZeroWords(egai_w6_slot_words(&g_egboot_static_nodes_1b0[slot_idx]), 0x6CU);
                break;
            }
        }
    }

    if (slot_idx == EG_AI_W6_DYNAMIC_ENTITY_COUNT) {
        return 0;
    }

    if (entity_id / 1000 == 9) {
        for (tmpl_idx = 0; tmpl_idx < 16; tmpl_idx++) {
            if (g_egai_w6_entity_tmpl_hi[tmpl_idx].item_id_02 == entity_id) {
                break;
            }
        }
        if (tmpl_idx == 16) {
            return 0;
        }
    } else {
        for (tmpl_idx = 0; tmpl_idx < 4; tmpl_idx++) {
            if (g_egai_w6_entity_tmpl_lo[tmpl_idx].item_id_02 == entity_id) {
                break;
            }
        }
    }

    ent = egai_w6_slot_to_entity(&g_egboot_static_nodes_1b0[slot_idx]);
    Memory_ZeroWords(egai_w6_entity_words(ent), 0x6CU);

    saved_cursor = g_egcore_draw_slice_cursor;
    egai_w6_set_draw_slice_slot_pool(slot_idx);

    if (entity_id / 1000 == 9) {
        EgCore_InitEntitySlot(ent, &g_egai_w6_entity_tmpl_hi[tmpl_idx], 4, owner, 0, 0);
        if (owner->type_141 == 2) {
            ent->sfx_id_157 = owner->drop_sfx_a_1e7;
            ent->reward_flag_158 = owner->drop_flag_a_1e8;
        } else if (owner->type_141 == 3) {
            ent->sfx_id_157 = owner->drop_sfx_b_1f7;
            ent->reward_flag_158 = owner->drop_flag_b_1f8;
        }
    } else {
        EgCore_InitEntitySlot(ent, &g_egai_w6_entity_tmpl_lo[tmpl_idx], 4, owner, 0, 0);
        ent->scale_30.x = 512.0f;
        ent->scale_30.z = 512.0f;
        ent->scale_30.y = 512.0f;
    }

    g_egcore_draw_slice_cursor = saved_cursor;

    ent->pos_00.w = 1.0f;
    ent->scale_30.w = 1.0f;
    ent->scale_30.z = 1.0f;
    ent->scale_30.y = 1.0f;
    ent->scale_30.x = 1.0f;
    ent->rot_20.w = 1.0f;

    rnd = (u32)rand() & 0xFFFU;
    if (owner->type_141 == 3) {
        ent->pos_00.y -= owner->drop_y_off_20c;
        ent->u_1a4.bounce.bounce_vel_1a6 = (s16)(((s32)owner->drop_y_off_20c >> 5) + ((s32)rnd / 0x2C3));
    } else {
        ent->pos_00.y -= 256.0f;
        ent->u_1a4.bounce.bounce_vel_1a6 = (s16)(((s32)rnd / 0x2C3) + 8);
    }

    if (entity_id < 0x1F40 && ((entity_id / 1000) & 1) == 0) {
        ent->rot_20.x = g_egai_w6_drop_vel_x_a;
    } else {
        ent->rot_20.x = 0.0f;
    }

    wrapped = EgUtil_WrapAngle(owner->rot_20.y + ((f32)(s32)rnd / 1000.0f));
    ent->bounce_1a3 = 7;
    ent->rot_20.y = wrapped;
    ent->rot_20.z = 0.0f;
    ent->spawn_flag_144 = 1;
    ent->state_byte_1a2 = 0;
    ent->active_1a0 = 1;
    ent->timer_1a1 = 0;
    ent->step_angle_1a8 = wrapped;
    ent->u_1a4.bounce.bounce_shift_1a4 = (u8)((rnd % 3U) + 8U);
    ent->slot_index_13c = (s16)slot_idx;
    ent->saved_ptr_148 = owner->saved_ptr_148;

    if (g_egequip_reward_table == 8) {
        if (ent->model_data_110->item_id_02 != 0x2012) {
            return 1;
        }
        angle = atan2f(g_egai_w6_target_x - ent->pos_00.x, g_egai_w6_target_z - ent->pos_00.z);
        ent->rot_20.y = angle;
        ent->step_angle_1a8 = angle;
    }

    return 1;
}

s32 EgAi_TrySpawnChestOrDrop(EgAiEntity *owner, s32 entity_id) {
    s32 res;
    s32 slot_idx;
    s32 tmpl_idx;
    EgAiEntity *ent;
    void *saved_cursor;
    EgAiModelConfig *cfg;
    u8 kind;

    if (owner->drop_flag_a_1e8 >= 0xC8) {
        FlagTable_SetBit(g_egequip_reward_table, (s32)owner->drop_flag_a_1e8, 1);
    }

    if (entity_id / 1000 == 8) {
        cfg = g_egscript_inventory_blocks[((entity_id / 10) * 2) + (entity_id % 10)];
        if (cfg->drop_bounce_mode_25 == 0) {
            res = EgAi_UpdateSlotEntryCount(entity_id, 0, 2);
            if (res != 0) {
                return res;
            }
        }
    }

    if (entity_id / 1000 < 4) {
        cfg = g_egscript_inventory_blocks[((entity_id / 10) * 2) + (entity_id % 10)];
        kind = cfg->item_kind_03;
        if (kind == 1) {
            res = EgAi_UpdateSlotEntryCount(entity_id + 10, 0, 2);
            if (res != 0) {
                return res;
            }
            res = EgAi_UpdateSlotEntryCount(entity_id + 20, 0, 2);
            if (res != 0) {
                return res;
            }
        } else if (kind == 2) {
            res = EgAi_UpdateSlotEntryCount(entity_id - 10, 0, 2);
            if (res != 0) {
                return res;
            }
            res = EgAi_UpdateSlotEntryCount(entity_id + 10, 0, 2);
            if (res != 0) {
                return res;
            }
        } else if (kind == 3) {
            res = EgAi_UpdateSlotEntryCount(entity_id - 20, 0, 2);
            if (res != 0) {
                return res;
            }
            res = EgAi_UpdateSlotEntryCount(entity_id - 10, 0, 2);
            if (res != 0) {
                return res;
            }
        }
    }

    if (entity_id / 1000 == 8) {
        entity_id = (entity_id / 10) * 10;
    }

    for (slot_idx = 0; slot_idx < EG_AI_W6_DYNAMIC_ENTITY_COUNT; slot_idx++) {
        if (g_egboot_static_nodes_1b0[slot_idx].model_data_110 == NULL) {
            break;
        }
    }

    if (slot_idx == EG_AI_W6_DYNAMIC_ENTITY_COUNT) {
        for (slot_idx = 0; slot_idx < EG_AI_W6_DYNAMIC_ENTITY_COUNT; slot_idx++) {
            if (g_egboot_static_nodes_1b0[slot_idx].model_data_110->item_id_02 >= 0x2328) {
                Memory_ZeroWords(egai_w6_slot_words(&g_egboot_static_nodes_1b0[slot_idx]), 0x6CU);
                break;
            }
        }
    }

    if (slot_idx == EG_AI_W6_DYNAMIC_ENTITY_COUNT) {
        return 0;
    }

    for (tmpl_idx = 0; tmpl_idx < 16; tmpl_idx++) {
        if (g_egai_w6_entity_tmpl_hi[tmpl_idx].item_id_02 == entity_id) {
            break;
        }
    }

    if (tmpl_idx == 16) {
        return 0;
    }

    ent = egai_w6_slot_to_entity(&g_egboot_static_nodes_1b0[slot_idx]);
    Memory_ZeroWords(egai_w6_entity_words(ent), 0x6CU);

    saved_cursor = g_egcore_draw_slice_cursor;
    egai_w6_set_draw_slice_slot_pool(slot_idx);
    EgCore_InitEntitySlot(ent, &g_egai_w6_entity_tmpl_hi[tmpl_idx], 4, owner, 0, 0);

    if (owner->type_141 == 2) {
        ent->sfx_id_157 = owner->drop_sfx_a_1e7;
        ent->reward_flag_158 = owner->drop_flag_a_1e8;
    } else if (owner->type_141 == 3) {
        ent->sfx_id_157 = owner->drop_sfx_b_1f7;
        ent->reward_flag_158 = owner->drop_flag_b_1f8;
    }

    g_egcore_draw_slice_cursor = saved_cursor;

    ent->pos_00.w = 1.0f;
    ent->scale_30.w = 1.0f;
    ent->scale_30.z = 1.0f;
    ent->scale_30.y = 1.0f;
    ent->scale_30.x = 1.0f;
    ent->rot_20.w = 1.0f;

    (void)rand();

    ent->pos_00.y -= 376.0f;
    if (entity_id < 0x1F40 && ((entity_id / 1000) & 1) == 0) {
        ent->rot_20.x = g_egai_w6_drop_vel_x_b;
    } else {
        ent->rot_20.x = 0.0f;
    }

    ent->timer_1a1 = 0xB4;
    ent->active_1a0 = 1;
    ent->spawn_flag_144 = 1;
    ent->state_byte_1a2 = 0;
    ent->bounce_1a3 = 0;
    ent->rot_20.y = owner->rot_20.y;
    ent->saved_ptr_148 = owner->saved_ptr_148;
    ent->slot_index_13c = (s16)slot_idx;
    ent->rot_20.z = 0.0f;

    return 1;
}

void EgAi_LoadPartyStageResources(void) {
    s32 tag_by_kind[EG_AI_W6_KIND_ARRAY_LEN];
    u32 data_by_kind[EG_AI_W6_KIND_ARRAY_LEN];
    u32 alt_by_kind[EG_AI_W6_ALT_ARRAY_LEN];
    s32 i;
    u8 *aligned;
    u32 *pack1;
    u32 *pkt;
    s32 count;
    u32 pkt_type;
    u32 kind;
    u32 width_param;
    s32 tag;
    void *next_p;
    u8 *tex_dst;
    s32 used;
    u32 *pool_buf;
    u8 *asset_p;
    EgAiRenderSlot *slot_ptr;
    u32 *hdr;
    u32 bank_size;

    for (i = 0; i < EG_AI_W6_KIND_ARRAY_LEN; i++) {
        tag_by_kind[i] = -1;
        data_by_kind[i] = 0;
    }

    aligned = egai_w6_align_slice_cursor(0U);
    g_egscript_render_slot_pool = aligned;
    Memory_ZeroWords((u32 *)(void *)aligned, 0x500U);

    aligned = egai_w6_align_slice_cursor(0x1400U);
    pack1 = (u32 *)(void *)aligned;
    EgUtil_StartCdRead(3, pack1, 0, 0x200);
    EgUtil_PollCdStream(1);

    pkt = (u32 *)EgField_AdvancePacketChainA(pack1 + 4, pack1[0]);
    count = (s32)pkt[0];
    pkt += 4;

    for (i = 0; i < count; i++) {
        egai_w6_align_slice_cursor(0U);
        pkt_type = pkt[0];
        kind = pkt[1];
        width_param = pkt[2];
        pkt += 4;

        if (pkt_type == 5U) {
            tag = EgScript_AllocSlotTag(0);
            next_p = EgField_OffsetTexPacketChain(pkt + 4, 0U, (u32)((tag << 2) - 0x20), pkt[0]);
            if (tag < 0x38) {
                pkt = (u32 *)EgField_AdvancePacketChainA(next_p, pkt[0]);
            } else {
                pkt = (u32 *)EgField_AdvancePacketChainB(next_p, pkt[0]);
            }
            tag_by_kind[kind] = tag;
            tex_dst = egai_w6_align_slice_cursor(0U);
            data_by_kind[kind] = (u32)(uintptr_t)tex_dst;
            used = EgBoot_DownloadGsTexture(tex_dst, 0x1E40, 0, 0, (s32)(width_param << 6), 0x20, 0);
            egai_w6_advance_slice_cursor(used);
        } else if (pkt_type == 9U) {
            pkt = (u32 *)EgField_AdvancePacketChainA(pkt + 4, pkt[0]);
            alt_by_kind[kind] = (u32)(uintptr_t)g_egcore_draw_slice_cursor;
            used = EgBoot_DownloadGsTexture(g_egcore_draw_slice_cursor, 0x1E40, 0, 0, (s32)(width_param << 6), 0x20, 0);
            egai_w6_advance_slice_cursor(used);
        }
    }

    pool_buf = egai_w6_align_pool_cursor();
    EgUtil_StartCdRead(3, pool_buf, 0x200, 0x160);
    EgUtil_PollCdStream(1);

    asset_p = EgMenu_InitAssetTables(egai_w6_pool_cursor_bytes(), 0);
    egai_w6_set_pool_cursor_from_bytes(asset_p);
    asset_p = EgMenu_InitAssetTables(asset_p, 1);
    egai_w6_set_pool_cursor_from_bytes(asset_p);
    asset_p = EgMenu_InitAssetTables(asset_p, 2);

    count = (s32)(*(u32 *)(void *)asset_p);
    egai_w6_set_pool_cursor_from_bytes(asset_p + 0x10);

    for (i = 0; i < count; i++) {
        hdr = g_egcore_draw_pool_cursor;
        kind = hdr[0];
        g_egcore_draw_pool_cursor = hdr + 4;

        tag = tag_by_kind[kind];
        if (tag == -1) {
            tag = EgScript_AllocSlotTag(0);
        }
        slot_ptr = egai_w6_render_slot_at(tag);
        EgCore_InitDrawSlot(slot_ptr, 5, (s32)kind, tag);
        EgCore_ScrollModelUvCoords(slot_ptr, 0, (tag << 2) - 0x20);
        g_egactor_lookup_table_a[kind] = (u8)tag;
        slot_ptr->tex_ptr_30 = data_by_kind[kind];
        slot_ptr->pool_ptr_24 = (u32)(uintptr_t)g_egcore_draw_pool_cursor;
        g_egcore_draw_pool_cursor += 4;
    }

    EgCore_InitDrawSlot(&g_egai_w6_render_ctx_base[0], 7, 0, 0);

    hdr = g_egcore_draw_pool_cursor;
    count = (s32)hdr[0];
    g_egcore_draw_pool_cursor = hdr + 4;
    Memory_ZeroWords(egai_w6_tmpl_u32_ptr(&g_egai_w6_entity_tmpl_lo[0]), 0x40U);
    for (i = 0; i < count; i++) {
        EgCore_InitDrawSlot(&g_egai_w6_entity_tmpl_lo[i], 4, i + 0x2328, 0);
    }

    hdr = g_egcore_draw_pool_cursor;
    count = (s32)hdr[0];
    g_egcore_draw_pool_cursor = hdr + 4;
    Memory_ZeroWords(egai_w6_tmpl_u32_ptr(&g_egai_w6_particle_tmpl[0]), 0x40U);
    for (i = 0; i < count; i++) {
        EgCore_InitDrawSlot(&g_egai_w6_particle_tmpl[i], 8, i, 0);
    }

    hdr = g_egcore_draw_pool_cursor;
    count = (s32)hdr[0];
    g_egcore_draw_pool_cursor = hdr + 4;
    Memory_ZeroWords(egai_w6_presets_u32_ptr(&g_egrender_effect_presets[0]), 0x20U);
    for (i = 0; i < count; i++) {
        EgCore_InitDrawSlot(&g_egrender_effect_presets[i], 9, i, 0);
        g_egrender_effect_presets[i].tex_data_30 = alt_by_kind[i];
        g_egrender_effect_presets[i].anim_slot_24 = g_eganim_slot_list[i + 0x45];
        hdr = g_egcore_draw_pool_cursor;
        if (hdr[0] == 0U) {
            g_egrender_effect_presets[i].data_ptr_28 = 0U;
        } else {
            g_egrender_effect_presets[i].data_ptr_28 = (u32)(uintptr_t)(hdr + 4);
        }
        g_egcore_draw_pool_cursor = hdr + 4 + hdr[0];
    }

    hdr = g_egcore_draw_pool_cursor;
    bank_size = hdr[3];
    g_eganim_texture_bank = hdr;
    egai_w6_set_pool_cursor_from_bytes(((u8 *)(void *)hdr) + bank_size);
}

void EgAi_InitPartyRenderPipeline(s32 mode) {
    u32 party_idx;
    u32 alt_idx;

    if (mode == 0) {
        party_idx = g_egcore_party_status.flags & 1U;
        EgCombat_InitRenderMemoryPools(0);
        Memory_ZeroWords(g_egfield_player_rigs, 0xA0U);
        Memory_ZeroWords(g_egfield_equip_slots, 0x348U);

        EgCombat_AllocRenderSlot(9U, 0U, (u8)party_idx);
        EgCombat_AllocRenderSlot(0U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][0], (u8)party_idx);
        EgCombat_AllocRenderSlot(1U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][1], (u8)party_idx);
        EgCombat_AllocRenderSlot(2U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][2], (u8)party_idx);
        EgCombat_AllocRenderSlot(3U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][3], (u8)party_idx);
        EgCombat_AllocRenderSlot(4U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][4], (u8)party_idx);
        EgCombat_AllocRenderSlot(5U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][5], (u8)party_idx);
        EgCombat_AllocRenderSlot(7U, g_egcore_party_status.slot_ids[g_egcore_party_status.flags & 1U][7], (u8)party_idx);

        while (EgCombat_UpdateAllRenderSlots(0) != 1) {
            EgMenu_DrawTransitionScreen(2);
        }

        EgMenu_RebuildPlayer0BaseEquipSlots();
        EgAnim_RecalcPartyEquipStats();
        g_egai_w6_render_pipeline_ready = 1;
    } else if (mode == 1) {
        alt_idx = (g_egcore_party_status.flags & 1U) ^ 1U;
        EgCombat_InitRenderMemoryPools(1);
        Memory_ZeroWords(g_egrender_secondary_templates, 0xA0U);
        Memory_ZeroWords(g_egmenu_alt_sub_entities, 0x348U);

        EgCombat_AllocAltRenderSlot(9U, 0U, (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(0U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][0], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(1U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][1], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(2U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][2], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(3U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][3], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(4U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][4], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(5U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][5], (u8)alt_idx);
        EgCombat_AllocAltRenderSlot(7U, g_egcore_party_status.slot_ids[1U - (g_egcore_party_status.flags & 1U)][7], (u8)alt_idx);

        while (EgCombat_UpdateAllRenderSlots(0) != 1) {
            EgMenu_DrawTransitionScreen(0);
        }

        EgMenu_RebuildPlayer1BaseEquipSlots();
    }
}
