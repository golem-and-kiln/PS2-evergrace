#include "common.h"
#include "ai/effect_spawn_follow.h"

s32 EgAi_SpawnFollowEffect(s32 effect_id, s32 part_id, EgAiW12FollowParam *param, EgAiW12Entity *parent_entity) {
    EgAiW12Vec4 scale = g_egmenu_fx_default_scale;
    EgAiW12Vec4 pos;
    EgAiW12Vec4 rot;
    EgAiW12Entity *slot_entity;
    EgAiW12Task *task;
    u8 *sub_param;
    s32 slot_idx;
    s32 found = 0;
    s32 i;

    for (slot_idx = 0; slot_idx < EG_AI_W12_TASK_COUNT; slot_idx++) {
        if (g_egmenu_task_entities[slot_idx].data_ptr == NULL &&
            g_egmenu_tasks[slot_idx].last_active_id != g_egequip_default_state_id) {
            break;
        }
    }
    if (slot_idx >= EG_AI_W12_TASK_COUNT) {
        return -1;
    }

    if (param == NULL) {
        return -1;
    }

    slot_entity = &g_egmenu_task_entities[slot_idx];
    task = &g_egmenu_tasks[slot_idx];
    task->slot_id = (s16)slot_idx;
    task->param = param;

    if (parent_entity->entity_type == 0U) {
        task->parent_entity = eg_ai_w12_spawn_pos_as_entity();
        for (i = 0; i < EG_AI_W12_EQUIP_SLOT_COUNT; i++) {
            if (g_egfield_equip_slots[i].data_ptr == parent_entity->data_ptr) {
                task->sub_index = (s16)i;
                break;
            }
        }
    } else {
        task->parent_entity = parent_entity;
    }

    if (part_id == 0xFF) {
        pos = task->parent_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(task->parent_entity, parent_entity->data_ptr, part_id, &pos, NULL);
    }

    switch (param->rot_mode) {
        case 1:
            rot = g_egmenu_fx_zero_vec;
            rot.z = 0.0f;
            break;
        case 2:
            rot = parent_entity->rot;
            rot.x = 0.0f;
            rot.z = 0.0f;
            break;
        default:
            rot = g_egmenu_fx_zero_vec;
            rot.x = 0.0f;
            rot.z = 0.0f;
            break;
    }

    scale.w = 1.0f;
    pos.w = 1.0f;
    rot.w = 1.0f;

    if (parent_entity->entity_type == 0U) {
        for (i = 0; i < EG_AI_W12_LOOKUP_COUNT; i++) {
            if (g_egactor_lookup_table_b[i] != -1 &&
                g_egscript_render_slot_pool[i].effect_id == (s16)effect_id) {
                EgCore_InitEntitySlot(slot_entity, &g_egscript_render_slot_pool[i], 5, &pos, &rot, &scale);
                found = 1;
                break;
            }
        }
    } else {
        for (i = 0; i < EG_AI_W12_LOOKUP_COUNT; i++) {
            s8 lookup_val = g_egactor_lookup_table_b[i];
            if (lookup_val != -1 &&
                g_egscript_render_slot_pool[i].effect_id == (s16)effect_id &&
                (u8)lookup_val < 2U) {
                EgCore_InitEntitySlot(slot_entity, &g_egscript_render_slot_pool[i], 5, &pos, &rot, &scale);
                found = 1;
                break;
            }
        }
    }

    if (found == 0) {
        Entity_ResetSlot((u32)slot_idx);
        return -1;
    }

    /* Original GCC leaves $s7 uninitialized when parent_entity->entity_type != 3. */
    sub_param = NULL;
    if (parent_entity->entity_type == 3U) {
        switch (parent_entity->model_info->kind_byte) {
            case 12:
                sub_param = parent_entity->data_ptr->info->sub_param_80;
                break;
            case 13:
                sub_param = parent_entity->data_ptr->info->sub_param_98;
                break;
            case 14:
                sub_param = parent_entity->data_ptr->info->sub_param_b0;
                break;
            case 15:
                sub_param = parent_entity->data_ptr->info->sub_param_c8;
                break;
            default:
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return -1;
        }
    }

    task->sub_param = sub_param;
    slot_entity->alpha_raw = 0U;
    slot_entity->slot_id = task->slot_id;
    slot_entity->first_data_byte = slot_entity->data_ptr->header_byte;
    task->alloc_tag = g_egequip_default_state_id;
    task->reset_pending_341 = 0U;
    task->callback = g_egai_w12_callback_2ebe0c;
    task->locked = (param->locked_flag == 1) ? 1U : 0U;
    task->payload.follow.mode_5c = 0;

    if (parent_entity->entity_type == 0U) {
        s32 host_idx = EgRender_FindNthNearestStaticHost(&slot_entity->pos, 0);
        task->payload.follow.host_idx = host_idx;
        if (host_idx != -1) {
            task->payload.follow.target_pos = g_egboot_static_nodes_220[host_idx].pos;
            task->payload.follow.height_offset = g_egboot_static_nodes_220[host_idx].height_offset;
        }
    } else {
        task->payload.follow.target_pos = g_egfield_spawn_pos.pos;
        task->payload.follow.height_offset = g_egfield_spawn_pos.height_offset;
    }

    task->payload.follow.base_rot = task->parent_entity->rot;
    task->payload.follow.speed_50 = param->speed_14;
    task->payload.follow.const_58 = 500.0f;
    task->payload.follow.vel_x = 0.0f;
    task->payload.follow.vel_y = 0.0f;
    task->payload.follow.vel_z = 0.0f;

    return (s32)task->slot_id;
}

void EgAi_UpdateScreenShakeEffect(EgAiW12Entity *entity, EgAiW12Task *task) {
    EgAiW12ShakeParam *param = eg_ai_w12_shake_param(task);
    s32 frame;
    s32 period;
    /* Original GCC leaves $f20/$f21 uninitialized when !(0.0f < param->min_x/min_y). */
    f32 ox = 0.0f;
    f32 oy = 0.0f;

    (void)entity;

    if (task->payload.shake.frame == 0) {
        u8 kind = (param->entry_kind >= 0x100U) ? 0xFFU : (u8)param->entry_kind;
        EgWorld_EnqueuePendingEntry(kind, (s16)param->duration);
    }

    frame = task->payload.shake.frame;
    if (frame >= param->duration) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        g_egboot_screen_offset_x = 0.0f;
        g_egboot_screen_offset_y = 0.0f;
        return;
    }

    period = param->period;
    if (period < 4) {
        if (0.0f < param->min_x) {
            do {
                ox = param->max_amp - (((f32)rand() * param->max_amp) * EG_AI_W12_RAND_INV_SCALE);
            } while (!(ox < param->min_x));
        }
        if (0.0f < param->min_y) {
            do {
                oy = param->max_amp - (((f32)rand() * param->max_amp) * EG_AI_W12_RAND_INV_SCALE);
            } while (!(oy < param->min_y));
        }
        frame = task->payload.shake.frame;
    } else {
        s32 rem = frame % period;
        s32 quarter;

        if (rem == 0) {
            if (0.0f < param->min_x) {
                f32 val;
                do {
                    val = param->max_amp - (((f32)rand() * param->max_amp) * EG_AI_W12_RAND_INV_SCALE);
                    task->payload.shake.amp_x = val;
                } while (!(val < param->min_x));
            }
            if (0.0f < param->min_y) {
                f32 val;
                do {
                    val = param->max_amp - (((f32)rand() * param->max_amp) * EG_AI_W12_RAND_INV_SCALE);
                    task->payload.shake.amp_y = val;
                } while (!(val < param->min_y));
            }
            frame = task->payload.shake.frame;
            rem = frame % period;
        }

        quarter = period / 4;
        if (rem < quarter) {
            f32 period_f = (f32)period;
            f32 rem_f = (f32)rem;
            ox = ((task->payload.shake.amp_x / period_f) * 4.0f) * rem_f;
            oy = ((task->payload.shake.amp_y / period_f) * 4.0f) * rem_f;
        } else if (rem < quarter * 2) {
            f32 period_f = (f32)period;
            f32 rem_f = (f32)rem;
            f32 t = rem_f - (period_f * 0.25f);
            f32 amp_x = task->payload.shake.amp_x;
            f32 amp_y = task->payload.shake.amp_y;
            ox = amp_x - (((amp_x / period_f) * 4.0f) * t);
            oy = amp_y - (((amp_y / period_f) * 4.0f) * t);
        } else if (rem < quarter * 3) {
            f32 period_f = (f32)period;
            f32 rem_f = (f32)rem;
            f32 q_f = period_f * 0.25f;
            f32 t = rem_f - (q_f + q_f);
            ox = (-(task->payload.shake.amp_x / period_f) * 4.0f) * t;
            oy = (-(task->payload.shake.amp_y / period_f) * 4.0f) * t;
        } else if (rem < period) {
            f32 period_f = (f32)period;
            f32 rem_f = (f32)rem;
            f32 t = rem_f - ((period_f * 0.25f) * 3.0f);
            f32 amp_x = task->payload.shake.amp_x;
            f32 amp_y = task->payload.shake.amp_y;
            ox = (-amp_x) + (((amp_x / period_f) * 4.0f) * t);
            oy = (-amp_y) + (((amp_y / period_f) * 4.0f) * t);
        }
    }

    g_egboot_screen_offset_x = ox;
    task->payload.shake.frame = frame + 1;
    g_egboot_screen_offset_y = oy;
}

s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b) {
    EgAiW12Entity *entity = eg_ai_w12_entity_from_void(arg_b);
    EgAiW12EntityData *saved_data_ptr = entity->data_ptr;
    s32 result = -1;

    switch (entity->entity_type) {
        case 3:
            /* Original binary reads active_id without branching on it. */
            (void)g_egcore_model_specs[entity->slot_id].active_id;
            break;
        case 5:
            if (g_egmenu_tasks[entity->slot_id].last_active_id == g_egequip_default_state_id) {
                return -1;
            }
            break;
        default:
            break;
    }

    if (saved_data_ptr == NULL) {
        return -1;
    }

    if (param_b != 0xFE) {
        EgAiW12EffectSpawnCallback cb = g_egmenu_callback_table[param_a].spawn_cb;
        if (cb == NULL) {
            return -1;
        }
        result = cb(mode, param_b, arg_a, entity);
    } else {
        EgAiW12AssetDescList *desc_list = g_egmenu_asset_table_a[mode];
        u32 i;

        if (desc_list == NULL) {
            return -1;
        }

        for (i = 0U; i < desc_list->count; i++) {
            EgAiW12AssetEntry *entry;
            s32 entry_param_b;
            EgAiW12EffectSpawnCallback cb;

            g_egmenu_state_counter = arg_a;
            g_egmenu_fx_target_pos = *eg_ai_w12_vec4_from_s32(param_a);

            desc_list = g_egmenu_asset_table_a[mode];
            entry = &desc_list->entries[i];
            entry_param_b = entry->param_b;

            if (entity->entity_type == 0U && entry->callback_idx == 0xC && entry_param_b < 100) {
                entry_param_b = entry_param_b % 10;
            }

            cb = g_egmenu_callback_table[entry->callback_idx].spawn_cb;
            cb(entry->mode, entry_param_b, entry->payload, entity);
        }
    }

    entity->data_ptr = saved_data_ptr;
    return result;
}
