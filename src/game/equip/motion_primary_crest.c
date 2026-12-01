#include "common.h"
#include "equip/motion_primary_crest.h"

void EgEquip_UpdateEntityVisualScale(EgEquipEntity *entity, const EgEquipScaleConfig *config) {
    f32 scale;
    f32 target_scale;

    entity->visual_flag = entity->slot_link->descriptor->visual_flag;
    if (config->skip_color_reset == 0) {
        entity->color_rgba[0] = 128.0f;
        entity->color_rgba[3] = 128.0f;
        entity->color_rgba[2] = 128.0f;
        entity->color_rgba[1] = 128.0f;
    }

    scale = entity->transform.scale_x;
    target_scale = config->target_scale;
    if (scale < target_scale) {
        scale += g_egequip_scale_step;
        entity->transform.scale_z = scale;
        entity->transform.scale_y = scale;
        entity->transform.scale_x = scale;
        target_scale = config->target_scale;
    }
    if (target_scale < scale) {
        entity->transform.scale_x = target_scale;
        entity->transform.scale_z = target_scale;
        entity->transform.scale_y = target_scale;
    }
}

s32 EgEquip_CheckPrimaryMotionBounds(EgEquipEntity *entity, EgEquipMotionState *motion) {
    s8 direction = motion->phase.direction;
    f32 current_value;
    u8 bound_index;

    (void)entity;
    if (direction == -1) {
        bound_index = motion->phase.bound_index;
        current_value = motion->primary_value;
        if (motion->bounds[bound_index].max_value < current_value) {
            return 3;
        }
    }
    if (direction == 1) {
        bound_index = motion->phase.bound_index;
        current_value = motion->primary_value;
        if (current_value < motion->bounds[bound_index].min_value) {
            return 3;
        }
    }
    return 2;
}

void EgEquip_SetEntityRecordFlags(EgEquipEntity *entity, u8 primary_flag, u8 secondary_flag) {
    s16 record_index = entity->record_index;

    g_egcore_model_specs[record_index].primary_flag = primary_flag;
    g_egcore_model_specs[record_index].secondary_flag = secondary_flag;
}

void EgEquip_IncrementActiveCount(EgEquipEntity *entity) {
    if (entity->slot_link->descriptor->inactive_flag == 0 && entity->ready_state == 0) {
        g_egequip_active_count += 1;
    }
}

void EgEquip_SetPrimaryCrestFlag(s32 flag_index) {
    s32 word_index = flag_index / 32;
    u32 bit_mask = 1U << (flag_index & 31);

    g_egcore_hud_overlay.primary_flags[word_index] |= bit_mask;
    if (flag_index == 60) {
        g_egcore_hud_overlay.primary_flags[2] |= 0x8000U;
    }
}

u32 EgEquip_TestPrimaryCrestFlag(s32 flag_index) {
    s32 word_index = flag_index / 32;
    u32 bit_mask = 1U << (flag_index & 31);

    return g_egcore_hud_overlay.primary_flags[word_index] & bit_mask;
}

void EgEquip_SetSecondaryCrestFlag(s32 flag_index) {
    s32 word_index = flag_index / 32;
    u32 bit_mask = 1U << (flag_index & 31);

    g_egcore_hud_overlay.secondary_flags[word_index] |= bit_mask;
}

void EgEquip_AllocEffectSlot(EgEquipEntity *entity, const EgEquipVec4 *position) {
    s32 i;

    for (i = 0; i < 16; i += 1) {
        EgEquipEffectSlot *slot = &g_egequip_effect_slots[i];

        if (slot->active == 0) {
            slot->state = 0;
            slot->active = 1;
            slot->sub_state = 0;
            slot->owner = entity;
            slot->param_ptr = &entity->slot_link->descriptor->motion_param;
            slot->position = *position;
            return;
        }
    }
}

s32 EgEquip_CheckSecondaryMotionBounds(EgEquipEntity *entity, EgEquipMotionState *motion) {
    s8 direction = motion->phase.direction;
    f32 current_value;
    u16 bound_index;

    if (direction == -1) {
        current_value = motion->secondary_value;
        bound_index = entity->slot_link->descriptor->bound_index;
        if (motion->bounds[bound_index].max_value < current_value) {
            return 3;
        }
    }
    if (direction == 1) {
        current_value = motion->secondary_value;
        bound_index = entity->slot_link->descriptor->bound_index;
        if (current_value < motion->bounds[bound_index].min_value) {
            return 3;
        }
    }
    return 2;
}

s32 EgEquip_SelectMotionParity(const EgEquipMotionState *motion) {
    u32 motion_mode = motion->flags & 3U;

    if (motion_mode == 1U) {
        return 0;
    }
    if (motion_mode == 2U) {
        return 1;
    }
    return rand() & 1;
}

s32 EgEquip_UpdateTimedMotion(EgEquipEntity *entity, EgEquipMotionState *motion, s32 apply_transform) {
    f32 timer;

    if (apply_transform != 0) {
        EgWorld_StepWrappedAngle(
            &entity->transform,
            motion->step_amount,
            entity->slot_link->descriptor->speed_scale * g_egequip_speed_multiplier
        );
    }
    timer = motion->phase.timer;
    if (0.0f < timer) {
        EgEquip_ApplyActionRootMotionAndAdvance(entity, motion, 1);
        timer = motion->phase.timer - motion->decay_rate;
        motion->phase.timer = timer;
    }
    if (timer <= 0.0f) {
        return 1;
    }
    return 0;
}

void EgEquip_StepPrimaryMotion(EgEquipEntity *entity, EgEquipMotionState *motion, f32 rate) {
    if (motion->status == 2 || motion->status == 3) {
        motion->status = (u8)EgEquip_ResolveMotionDirection(entity, motion, motion->step_amount);
    }
    EgEquip_ApplyActionRootMotionAndAdvance(entity, motion, 1);
    EgWorld_StepWrappedAngle(&entity->transform, motion->step_amount, rate);
}

void EgEquip_ApplyDefaultMotionStep(EgEquipEntity *entity, EgEquipMotionState *motion) {
    EgEquip_ApplyActionRootMotionAndAdvance(entity, motion, 1);
}

s32 EgEquip_ResolveMotionDirection(EgEquipEntity *entity, const EgEquipMotionState *motion, f32 target_angle) {
    u32 motion_mode = motion->flags & 0xCU;

    if (motion_mode == 4U) {
        return 2;
    }
    if (motion_mode == 8U) {
        return 3;
    }
    if (0.0f < EgUtil_WrapAngle(target_angle - entity->transform.angle)) {
        return 2;
    }
    return 3;
}

void EgEquip_StepPhaseMotion(EgEquipEntity *entity, EgEquipMotionState *motion, f32 rate) {
    if (motion->status == 2 || motion->status == 3) {
        motion->status = (u8)EgEquip_ResolveMotionDirection(entity, motion, motion->step_amount);
    }
    EgEquip_ApplyActionRootMotionAndAdvance(entity, motion, 1);
    EgWorld_StepWrappedAngle(&entity->transform, motion->phase.target_angle, rate);
}
