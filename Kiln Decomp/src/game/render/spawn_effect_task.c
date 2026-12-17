#include "common.h"
#include "render/spawn_effect_task.h"

s32 EgRender_SpawnEffectTask(
    void *unused0,
    void *unused1,
    const EgRenderW7SpawnParam *param,
    EgRenderW7Entity *source_entity) {
    EgRenderW7Vec4 pos;
    EgRenderW7Vec4 rot;
    EgRenderW7Vec4 scale_a;
    EgRenderW7Vec4 scale_b;
    EgRenderW7Entity *entity = NULL;
    EgRenderW7Task *task = NULL;
    s32 slot_idx = -1;
    s32 pool_idx = -1;
    void *saved_cursor = NULL;
    f32 rand_inv_scale = eg_render_w7_bits_to_f32(0x30800000U);
    u8 rot_mode;

    (void)unused0;
    (void)unused1;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;

    scale_a = g_egrender_w7_default_scale_vec;
    scale_b = g_egrender_w7_default_scale_vec;
    (void)scale_b;

    for (s32 i = 0; i < EGRENDER_W7_ENTITY_COUNT; i++) {
        if (g_egmenu_task_entities[i].data_ptr == NULL &&
            g_egmenu_tasks[i].active_id != g_egequip_default_state_id) {
            slot_idx = i;
            entity = &g_egmenu_task_entities[i];
            task = &g_egmenu_tasks[i];
            break;
        }
    }

    if (slot_idx < 0) {
        return -1;
    }

    task->slot_index = (s16)slot_idx;
    task->param_ptr = param;

    rot = g_egmenu_fx_zero_vec;
    rot.x = 0.0f;
    rot.z = 0.0f;

    if (source_entity->kind_141 != 3U) {
        Entity_ResetSlot((u32)(s32)task->slot_index);
        return -1;
    }

    task->kind_2c = source_entity->kind_141;
    task->source_ptr = source_entity;
    task->sub30.data_ptr = source_entity->data_ptr;
    task->sub30.val_14 = 0xFFU;
    task->sub30.val_24 = (s32)source_entity->data_ptr->id_02;

    pos = source_entity->pos;
    pos.w = 1.0f;
    rot.w = 1.0f;

    task->state_14 = 0U;
    task->reset_pending_341 = 0U;
    task->reset_flag_27 = 0U;
    task->state_20 = g_egequip_default_state_id;

    rot_mode = (u8)(param->flags_02 & 0x30U);
    if (rot_mode == 0x10U) {
        f32 limit = g_egrender_w7_angle_limit_a;
        f32 scaled = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle = ((360.0f - scaled) * limit) / 180.0f;
        if (limit < angle) {
            rot.y = angle - g_egrender_w7_angle_wrap_a;
        } else {
            rot.y = angle;
        }
    } else if (rot_mode == 0x20U) {
        f32 limit = g_egrender_w7_angle_limit_b;
        f32 scaled = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle = ((360.0f - scaled) * limit) / 180.0f;
        rot.z = angle;
        if (limit < angle) {
            rot.z = angle - g_egrender_w7_angle_wrap_c;
        }
    } else if (rot_mode == 0x30U) {
        f32 limit = g_egrender_w7_angle_limit_c;
        f32 scaled_y = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle_y = ((360.0f - scaled_y) * limit) / 180.0f;
        f32 scaled_z;
        f32 angle_z;
        rot.y = angle_y;
        scaled_z = ((f32)rand() * 360.0f) * rand_inv_scale;
        angle_z = ((360.0f - scaled_z) * limit) / 180.0f;
        rot.z = angle_z;
        if (limit < angle_y) {
            rot.y = angle_y - g_egrender_w7_angle_wrap_b;
        }
        if (limit < angle_z) {
            rot.z = angle_z - g_egrender_w7_angle_wrap_c;
        }
    }

    if (task->kind_2c == 0U) {
        for (s32 i = 0; i < EGRENDER_W7_RENDER_SLOT_COUNT; i++) {
            if (g_egactor_lookup_table_b[i] != -1 &&
                g_egscript_render_slot_pool[i].slot_id == (s16)param->target_id) {
                pool_idx = i;
                break;
            }
        }
    } else {
        for (s32 i = 0; i < EGRENDER_W7_RENDER_SLOT_COUNT; i++) {
            s8 lookup = g_egactor_lookup_table_b[i];
            if (lookup != -1 &&
                g_egscript_render_slot_pool[i].slot_id == (s16)param->target_id &&
                (u8)lookup < 2U) {
                pool_idx = i;
                break;
            }
        }
    }

    if (pool_idx < 0) {
        Entity_ResetSlot((u32)(s32)task->slot_index);
        return -1;
    }

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1U) != 0U) {
        s32 work_idx = -1;
        for (s32 i = 0; i < EGRENDER_W7_WORK_BUFFER_COUNT; i++) {
            if (g_egmenu_work_buffers[i].in_use == 0U) {
                work_idx = i;
                break;
            }
        }
        if (work_idx < 0) {
            Entity_ResetSlot((u32)(s32)entity->record_index);
            return -1;
        }
        g_egmenu_work_buffers[work_idx].in_use = 1U;
        task->work_buf_index = work_idx;
        saved_cursor = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor = &g_egmenu_work_buffers[work_idx];
    }

    EgCore_InitEntitySlot(entity, &g_egscript_render_slot_pool[pool_idx], 5, &pos, &rot, &scale_a);

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1U) != 0U) {
        EgCore_UpdateModelMatrixAndQuad(entity);
        g_egcore_draw_slice_cursor = saved_cursor;
    } else {
        entity->header_byte_146 = entity->data_ptr->header_byte;
    }

    entity->record_index = task->slot_index;
    task->state_14 = 0U;
    task->callback = EgActor_UpdateAttachedBeamEffect;
    task->chained_active_340 = 0U;
    task->trail_pending_25 = 0U;

    if ((param->flags_02 & 4U) != 0U) {
        f32 val = (f32)param->count_a_0c;
        task->sub30.dur_a = (val >= 0.0f) ? (u32)val : (u32)(-val);
    } else {
        task->sub30.dur_a = 0U;
    }

    if ((param->flags_02 & 2U) != 0U) {
        f32 val = (f32)param->count_b_2c;
        task->sub30.dur_b = (val >= 0.0f) ? (u32)val : (u32)(-val);
    } else {
        task->sub30.dur_b = 0U;
    }

    if ((param->flags_02 & 1U) != 0U) {
        s32 val = param->count_c_4c;
        task->sub30.dur_c = (u32)(val < 0 ? -val : val);
    } else {
        task->sub30.dur_c = 0U;
    }

    task->sub30.dur_b += task->sub30.dur_a;
    task->sub30.dur_c += task->sub30.dur_b;
    task->sub30.saved_pos = task->source_ptr->pos;
    task->sub30.val_20 = 0U;
    task->sub30.state_0c = 0U;
    task->phase_stopped_24 = 0;
    entity->pos.y = source_entity->pos.y;

    if (g_egcore_model_specs[source_entity->record_index].skip_record_flag_b5 == 0U) {
        EgEquip_SetEntityRecordFlags(source_entity, 2U, (u8)param->record_flag_68);
        return (s32)task->slot_index;
    }

    Entity_ResetSlot((u32)(s32)task->slot_index);
    return -1;
}

void EgRender_UpdateAmbientParticle(EgRenderW7AmbientParticle *particle) {
    f32 max_speed;
    f32 angle_delta;
    f32 speed;
    f32 env_sin;
    f32 env_cos;
    EgRenderW7Vec3 target;
    s32 timer;

    if (g_egequip_reward_table != 1) {
        return;
    }

    max_speed = g_egrender_w7_ambient_max_speed;
    angle_delta = ((f32)(rand() & 1) / 10.0f) - g_egrender_w7_ambient_angle_bias;
    particle->angle_14 = EgUtil_WrapAngle(particle->angle_14 + angle_delta);

    speed = particle->speed_20 + ((f32)(rand() % 200) - 100.0f);
    if (max_speed < speed) {
        particle->speed_20 = max_speed;
    } else {
        particle->speed_20 = speed;
    }
    if (particle->speed_20 < 0.0f) {
        particle->speed_20 = 0.0f;
    }

    particle->pos.x += particle->speed_20 * sinf(particle->angle_14);
    particle->pos.z += particle->speed_20 * CRT__cosf(particle->angle_14);

    env_sin = sinf(g_egfield_env_matrices.yaw_d4);
    target.x = g_egfield_env_matrices.pos_x_c0 + (env_sin * max_speed);
    env_cos = CRT__cosf(g_egfield_env_matrices.yaw_d4);
    target.y = g_egfield_env_matrices.pos_y_c4;
    target.z = g_egfield_env_matrices.pos_z_c8 + (env_cos * max_speed);

    EgWorld_StepVec3Towards(&target, &particle->pos, 1000.0f);

    timer = particle->timer_24;
    if (timer != 0) {
        particle->timer_24 = timer - 1;
        return;
    }

    if ((rand() % 0x708) == 0) {
        particle->timer_24 = 0xF0;
    }
}

void EgRender_SpawnEffectParticles(
    EgRenderW7Entity *actor,
    const EgRenderW7Vec3 *pos,
    s32 count,
    s32 effect_idx,
    s32 mode_param,
    f32 scale,
    f32 param) {
    f32 spread;
    f32 rand_scale_30 = eg_render_w7_bits_to_f32(0x30800000U);
    f32 rand_scale_31 = eg_render_w7_bits_to_f32(0x30000000U);
    EgRenderW7EffectEntry *effect = &g_egrender_w7_effect_table[effect_idx];

    if (2000.0f < param) {
        spread = 110.0f;
    } else {
        spread = (param * g_egrender_w7_particle_param_scale) + 50.0f;
    }

    do {
        EgRenderW7ParticleSlot *slot = &g_egrender_particles[0];
        EgRenderW7ParticleSlot *end = &g_egrender_particles[EGRENDER_W7_PARTICLE_COUNT];
        f32 size_jitter;
        f32 size_val;

        while (slot != end && slot->active_164 != 0) {
            slot++;
        }
        if (slot == end) {
            return;
        }

        slot->active_164 = 60;
        slot->vel_x = spread - (((f32)rand() * spread) * rand_scale_30);
        slot->vel_y = -50.0f - (((f32)rand() * spread) * rand_scale_31);
        slot->effect_ptr = effect;
        slot->vel_z = spread - (((f32)rand() * spread) * rand_scale_30);

        size_jitter = scale * g_egrender_w7_particle_size_jitter;
        size_val = scale + (size_jitter - (((f32)rand() * size_jitter) * rand_scale_30));
        slot->scale_x = size_val;
        slot->scale_z = size_val;
        slot->scale_y = size_val;

        if (param == 0.0f) {
            slot->pos_x = pos->x + (slot->vel_x + slot->vel_x);
            slot->pos_y = pos->y + (slot->vel_y + slot->vel_y);
            slot->pos_z = pos->z + (slot->vel_z + slot->vel_z);
        } else {
            slot->pos_x = pos->x + ((slot->vel_x * g_egrender_w7_particle_vel_scale) * param);
            slot->pos_y = pos->y + ((slot->vel_y * g_egrender_w7_particle_vel_scale) * param);
            slot->pos_z = pos->z + ((slot->vel_z * g_egrender_w7_particle_vel_scale) * param);
        }

        slot->owner_data = actor->data_ptr;
        slot->mode_param_13f = (u8)mode_param;
        if (mode_param != 0) {
            slot->alpha_10c = 64.0f;
        }

        count--;
    } while (count != 0);
}
