#include "common.h"
#include <string.h>
#include "world/lerp_create_task.h"

EgWorldMenuSpriteTask *EgWorld_CreateMenuSpriteTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags) {
    EgWorldW6MenuSpriteBody *slot = (EgWorldW6MenuSpriteBody *)PoolAlpha_AllocSlot();
    s32 i;

    if (slot == NULL) {
        return NULL;
    }

    slot->type_id = 1;
    slot->header_desc = *header_desc;
    for (i = 0; i < 5; i++) {
        slot->uv_params[i] = uv_params[i];
    }
    slot->pos_x = pos_x;
    slot->pos_y = pos_y;
    slot->alpha = alpha;
    slot->tint_rgb = tint_rgb;
    slot->layer_flags = layer_flags;
    slot->callback = NULL;
    return (EgWorldMenuSpriteTask *)slot;
}

void *EgWorld_CreateMenuBoxTask(
    s32 param_a,
    s32 param_b,
    s32 param_c,
    s32 param_d,
    s32 param_e,
    s32 param_f,
    s32 param_g) {
    EgWorldW6MenuBoxBody *slot = (EgWorldW6MenuBoxBody *)PoolAlpha_AllocSlot();

    if (slot == NULL) {
        return NULL;
    }

    slot->type_id = 3;
    slot->param_a = param_a;
    slot->param_b = param_b;
    slot->param_c = param_c;
    slot->param_d = param_d;
    slot->param_e = param_e;
    slot->param_f = param_f;
    slot->param_g = param_g;
    slot->callback = NULL;
    return slot;
}

void *EgWorld_CreateParticleQuadTask(
    s32 slot_param,
    const EgWorldW6Quad16 *tex_pair,
    const EgWorldW6Mesh32 *mesh_desc,
    const Vec3TowardsRemappedEgWorldVec3 *pos_a,
    const Vec3TowardsRemappedEgWorldVec3 *pos_b,
    f32 scale) {
    Vec3TowardsRemappedEgWorldVec3 local_vec;
    EgWorldW6ParticleQuadTask *slot;

    memset(&local_vec, 0, sizeof(local_vec));
    local_vec.w = 1.0f;
    slot = (EgWorldW6ParticleQuadTask *)PoolAlpha_AllocSlot();
    if (slot == NULL) {
        return NULL;
    }

    slot->slot_param = slot_param;
    slot->type_id = 5;
    slot->tex_pair = *tex_pair;
    slot->mesh_desc = *mesh_desc;
    slot->scale = scale;
    slot->zero_flag = 0U;
    slot->pos_a = *pos_a;
    slot->pos_b = *pos_b;
    slot->local_vec = local_vec;
    slot->callback = (void *)EgWorld_WrapMoverPosition;
    return slot;
}

void EgWorld_SetSoundModeFlag(s32 mode) {
    g_egworld_w6_sound_mode_flag = mode;
}

void EgWorld_StartStageBgm(s32 bgm_id) {
    EgWorld_SetMainSoundBanksVolume(bgm_id);
    g_egworld_w6_active_bgm_id = bgm_id;
}

void EgWorld_StopPendingVoice(void) {
    s32 voice_id = g_egworld_w6_pending_voice_id;

    if (voice_id >= 0) {
        EgWorld_FreeSoundStreamSlot(voice_id);
        g_egworld_w6_pending_voice_id = -1;
    }
}

void EgWorld_ReleaseEntitySound(EgWorldW6SoundOwner *owner) {
    if (owner->has_sound != 0) {
        EgWorld_ReleaseChannelSlot(owner->sound_handle);
        owner->has_sound = 0;
    }
}

void EgWorld_ClearActiveBgmState(void) {
    if (g_egworld_w6_bgm_active_flag != 0) {
        EgWorld_StopBgmStream();
        g_egworld_w6_bgm_active_flag = 0;
    }
}

void EgWorld_ResetAllSoundState(void) {
    EgWorld_ResetChannelSlots();
    g_egworld_w6_bgm_active_flag = 0;
    g_egworld_w6_sound_mode_flag = -1;
    g_egworld_w6_sound_slot_backup = -1;
    g_egworld_w6_sound_aux_flag = -1;
    g_egworld_w6_active_bgm_id = 0;
}

void EgWorld_TriggerDefaultUiSfx(void) {
    EgUtil_SendSoundRpcCmd(1, 0x3090, 1);
}

void EgWorld_PlayUiSfxId(u32 sfx_id) {
    EgUtil_SendSoundRpcCmd(1, 0x30, (s32)(sfx_id & 0xFFFFU));
}

void EgWorld_ResetChannelZero(void) {
    EgUtil_SetChannelMode(0, 0, 0);
}

void EgWorld_StepMcSlotDelete(EgWorldW6McSlotTask *task, u8 slot_index) {
    s32 rc;

    if (task->step_state == 1U) {
        if (EgUtil_QueueCardProbe((s32)slot_index, 0) != 0) {
            task->retry_count++;
            if (task->retry_count == 5U) {
                task->status = 0x10U;
            }
            return;
        }
        task->step_state = 2U;
        return;
    }

    if (task->step_state == 0U) {
        if (EgUtil_StepMemoryCard() <= 0) {
            task->step_state = 1U;
            task->retry_count = 0U;
        }
        return;
    }

    if (task->step_state == 2U) {
        rc = EgUtil_StepMemoryCard();
        if (rc > 0) {
            return;
        }
        if (rc >= 0) {
            task->sub_status = 0U;
            task->status = 0x0FU;
        } else {
            task->status = 0x10U;
        }
    }
}

void EgWorld_SnapshotSaveState(TaskStateCreateEgWorldSaveBuffer *save_buffer) {
    u32 active_char;
    EgWorldW6SaveChunkItem *items;
    s32 i;

    EgEquip_UpdateLockedTarget(0);
    active_char = g_egcore_party_status.flags & 1U;
    g_egcore_hud_overlay.equip_a[active_char] = (s16)g_egequip_reward_table;
    g_egcore_hud_overlay.equip_b[active_char] = (s16)g_eganim_default_area;
    g_egcore_hud_overlay.equip_c[active_char] = (s16)g_egequip_locked_target_id;
    g_egcore_hud_overlay.equip_d[active_char] = g_egcore_overlay_timer;
    g_egcore_hud_overlay.saved_counter_30 = g_egutil_counter;

    items = (EgWorldW6SaveChunkItem *)g_egworld_save_chunk_a_target;
    for (i = 0; i < 512; i++) {
        u16 flags = items[i].item_flags;
        u32 cat = ((u32)flags >> 3) & 0x0FU;
        if (cat < 5U && items[i].equipped_flag == 0) {
            items[i].item_flags = (u16)((flags & 0xF87CU) | 0x0081U);
        }
    }

    Memory_CopyWords(save_buffer->chunk_a, g_egworld_save_chunk_a_target, 0x400);
    Memory_CopyWords(save_buffer->chunk_b, g_egworld_save_chunk_b, 0x140);
    Memory_CopyWords(save_buffer->party_state_raw, &g_egcore_hud_overlay, 0x1C);
    Memory_CopyWords(save_buffer->player_status_raw, &g_egcore_party_status, 0x24);
}

void EgWorld_SpawnSavePromptSprites(s32 show_left, s32 show_right) {
    if (show_left != 0) {
        EgCore_EmitDmaTexSprite(
            &g_egworld_w6_prompt_desc_base,
            &g_egworld_w6_prompt_uv_left_a,
            0x13A,
            0x18E,
            0x7F,
            0x80,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egworld_w6_prompt_desc_sub,
            &g_egworld_w6_prompt_uv_left_b,
            0x156,
            0x192,
            0x7F,
            0x80,
            6);
    }

    if (show_right != 0) {
        EgCore_EmitDmaTexSprite(
            &g_egworld_w6_prompt_desc_base,
            &g_egworld_w6_prompt_uv_right_a,
            0x19E,
            0x18E,
            0x7F,
            0x80,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egworld_w6_prompt_desc_sub,
            &g_egworld_w6_prompt_uv_right_b,
            0x1BA,
            0x192,
            0x7F,
            0x80,
            6);
    }
}

s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step) {
    f32 step;

    if (*value == target) {
        return -1;
    }

    step = (target - *value) * ratio;
    if (step <= 0.0f) {
        step = -step;
    }
    if (step < min_step) {
        step = min_step;
    }

    return EgWorld_StepFloatTowards(value, target, step);
}

s32 EgWorld_LerpStepFloatClamped(f32 *value, f32 target, f32 ratio, f32 min_step, f32 max_step) {
    f32 step;

    if (*value == target) {
        return -1;
    }

    step = (target - *value) * ratio;
    if (step <= 0.0f) {
        step = -step;
    }
    if (step < min_step) {
        step = min_step;
    }
    if (max_step < step) {
        step = max_step;
    }

    return EgWorld_StepFloatTowards(value, target, step);
}

s32 EgWorld_LerpStepWrappedAngle(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step) {
    f32 wrapped_target = EgUtil_WrapAngle(target_angle);
    f32 wrapped_current = EgUtil_WrapAngle(*angle_out);
    f32 delta = wrapped_target - wrapped_current;
    s32 needs_wrap = (delta > 0.0f) ? (g_egworld_w6_lerp_angle_half_pos < delta)
                                    : (g_egworld_w6_lerp_angle_half_neg < -delta);

    if (needs_wrap) {
        if (wrapped_current < wrapped_target) {
            wrapped_target -= g_egworld_w6_lerp_angle_full_sub;
        } else {
            wrapped_target += g_egworld_w6_lerp_angle_full_add;
        }
    }

    *angle_out = wrapped_current;
    return EgWorld_LerpStepFloatTowards(angle_out, wrapped_target, ratio, min_step);
}

s32 EgWorld_LerpStepWrappedAngleClamped(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step, f32 max_step) {
    f32 wrapped_target = EgUtil_WrapAngle(target_angle);
    f32 wrapped_current = EgUtil_WrapAngle(*angle_out);
    f32 delta = wrapped_target - wrapped_current;
    s32 needs_wrap = (delta > 0.0f) ? (g_egworld_w6_clamp_angle_half_pos < delta)
                                    : (g_egworld_w6_clamp_angle_half_neg < -delta);

    if (needs_wrap) {
        if (wrapped_current < wrapped_target) {
            wrapped_target -= g_egworld_w6_clamp_angle_full_sub;
        } else {
            wrapped_target += g_egworld_w6_clamp_angle_full_add;
        }
    }

    *angle_out = wrapped_current;
    return EgWorld_LerpStepFloatClamped(angle_out, wrapped_target, ratio, min_step, max_step);
}
