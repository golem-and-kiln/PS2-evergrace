#include "equip/action_angle_entity.h"

s32 EgEquip_ReturnZero(void) {
    return 0;
}

void EgEquip_ClearModelSpecSlot(EgEquipWave5Actor *actor) {
    const EgEquipW6ActorView *view = (const EgEquipW6ActorView *)actor;

    EgEquip_ResetActorModelState(actor);
    g_egcore_model_specs[view->record_index].state_reset_b4 = 0U;
}

void EgEquip_MarkActorRewardClear(EgEquipWave5Actor *actor) {
    const EgEquipW6ActorView *view = (const EgEquipW6ActorView *)actor;

    EgEquip_ResetActorModelState(actor);
    if (view->slot_link->kind_02 != 8) {
        return;
    }
    if ((u32)(size_t)g_egequip_reward_table != 10U) {
        return;
    }
    if (view->state_1f0 != 6U) {
        return;
    }

    g_egcore_model_specs[view->record_index].reset_active_6b = 1U;
}

void EgEquip_ResetFinishedEntityAnim(EgEquipActor *actor, EgEquipMotionState *motion) {
    const EgEquipW6ActorView *actor_view = (const EgEquipW6ActorView *)actor;
    EgEquipW6MotionView *motion_view = (EgEquipW6MotionView *)motion;
    const EgEquipW6AnimCtrl *anim_ctrl;

    EgField_UpdateEntityAnim((struct EgFieldEntity *)actor, (s32)motion_view->anim_id_09, 1);
    anim_ctrl = actor_view->anim_ctrl;
    if (anim_ctrl->anim_id != motion_view->anim_id_09) {
        return;
    }
    if (anim_ctrl->current_frame < anim_ctrl->target_frame) {
        return;
    }

    motion_view->timer_66 = 0U;
    motion_view->mode_08 = 0xFEU;
}

s32 EgEquip_TryFinishEntityAction(EgEquipWave3Actor *actor, EgEquipWave3ActionState *action, f32 turn_rate) {
    EgEquipEntity *entity = (EgEquipEntity *)actor;
    const EgEquipW6ActorView *actor_view = (const EgEquipW6ActorView *)actor;
    EgEquipW6MotionView *motion_view = (EgEquipW6MotionView *)action;
    const EgEquipW6AnimCtrl *anim_ctrl;

    if (motion_view->turn_enabled_0e != 0U) {
        EgWorld_StepWrappedAngle(&entity->transform.angle, motion_view->angle_14, turn_rate);
    }

    motion_view->anim_id_09 = 0U;
    EgField_UpdateEntityAnim((struct EgFieldEntity *)actor, 0, 1);
    anim_ctrl = actor_view->anim_ctrl;
    if (anim_ctrl->anim_id != motion_view->anim_id_09) {
        return 0;
    }

    return (anim_ctrl->current_frame >= anim_ctrl->target_frame) ? 1 : 0;
}

void EgEquip_StepActionTowardsAngle(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate) {
    const EgEquipW6MotionView *motion_view = (const EgEquipW6MotionView *)motion;

    if (motion->status == 2U || motion->status == 3U) {
        motion->status = (u8)EgEquip_ResolveMotionDirection(entity, motion, motion->step_amount);
    }

    EgEquip_ApplyActionRootMotionAndAdvance((EgEquipActor *)entity, (EgEquipWave3ActionState *)motion, 1);
    EgWorld_StepWrappedAngle(&entity->transform.angle, motion_view->angle_30, turn_rate);
}

s32 EgEquip_StepSubActionAngleAndAdvance(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate) {
    const EgEquipW6MotionView *motion_view = (const EgEquipW6MotionView *)motion;

    EgWorld_StepWrappedAngle(&entity->transform.angle, motion_view->angle_14, turn_rate);
    if (EgEquip_ApplyActionRootMotionAndAdvance((EgEquipActor *)entity, (EgEquipWave3ActionState *)motion, 1) == 0) {
        return 0;
    }

    return (motion_view->sub_flag_6a < 1U) ? 1 : 0;
}

void EgEquip_StepPrimaryActionAngleAndAdvance(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate) {
    const EgEquipW6MotionView *motion_view = (const EgEquipW6MotionView *)motion;

    EgWorld_StepWrappedAngle(&entity->transform.angle, motion_view->angle_30, turn_rate);
    EgEquip_ApplyActionRootMotionAndAdvance((EgEquipActor *)entity, (EgEquipWave3ActionState *)motion, 1);
}

void EgEquip_DispatchSubActionPhase(EgEquipWave5Actor *actor, EgEquipWave5ActionState *action) {
    const EgEquipW6ActorView *actor_view = (const EgEquipW6ActorView *)actor;
    EgEquipW6MotionView *motion_view = (EgEquipW6MotionView *)action;
    f32 turn_rate;

    motion_view->anim_id_09 = (motion_view->move_speed_b8 == 1.0f) ? 2U : 3U;
    turn_rate = actor_view->slot_link->descriptor->rot_rate_78 * g_egequip_deg_to_rad_ca10;
    if (EgEquip_StepSubActionAngleAndAdvance((EgEquipEntity *)actor, (EgEquipMotionState *)action, turn_rate) != 0) {
        motion_view->timer_66 = 0U;
        motion_view->mode_08 = 0xFEU;
    }
}
