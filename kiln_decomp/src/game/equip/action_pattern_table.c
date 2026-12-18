#include "common.h"
#include "equip/action_pattern_table.h"

static s32 EgEquip_StepActionWithTable(
    EgEquipWave4Actor *actor,
    EgEquipWave4ActionState *action,
    const EgEquipActionHandler *handlers) {
    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }

    if (action->mode == 0xFF) {
        return 0;
    }

    if (action->mode == 0x0D) {
        actor->hit_info.hit_state_150 = 0;
        actor->hit_info.damage_154 = 0;
    } else {
        do {
            EgEquip_UpdateActionDecision(actor, action);
            if (action->sub_flag == 0) {
                action->submode = 0;
                action->sub_flag = 1;
            }
        } while (action->mode == 0xFE);
    }

    handlers[action->mode](actor, action);

    if (action->mode == 0x0D) {
        EgEquipAnimState *anim = actor->anim_state;
        if (anim->anim_id == 9 && (s32)anim->frame_count < (s32)anim->frame + 2) {
            EgEquip_ResetActorEquipState((EgEquipActor *)actor, (EgEquipActionState *)action, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(actor, &actor->turn_state, actor->target_angle_208, actor->turn_speed_204);
    EgEquip_UpdateActorVerticalAndCollision(actor);
    if (EgEquip_CheckActionRangeAndAnim((const EgEquipActor *)actor, (EgEquipActionState *)action) != 0) {
        action->sub_flag = 0;
    }
    return 1;
}

void EgEquip_CheckActorInteraction(EgEquipWave4Actor *actor) {
    EgEquipWave4SlotLink *slot_link = actor->slot_link;
    EgEquipWave4ActorDescriptor *desc = slot_link->descriptor;
    EgEquipVec4 target_pos;
    EgEquipWave4Vec3 delta;
    f32 dist_sq;
    f32 dist;
    s32 prompt_state;

    if (EgCore_HasMatchingSubEntry(actor, slot_link, 0) != -1) {
        EgCore_EvalEntityPartTransformA(actor, actor->slot_link, 0, &target_pos, 0);
        delta.x = target_pos.x - g_egfield_spawn_pos.position.x;
        delta.y = target_pos.y - g_egfield_spawn_pos.position.y;
        delta.z = target_pos.z - g_egfield_spawn_pos.position.z;
    } else {
        delta.x = actor->position.x - g_egfield_spawn_pos.position.x;
        delta.y = actor->position.y - g_egfield_spawn_pos.position.y;
        delta.z = actor->position.z - g_egfield_spawn_pos.position.z;
    }

    dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
    dist = sqrtf(dist_sq);
    if (desc->interact_range <= dist) {
        return;
    }

    if ((desc->interact_angle_flags_2c & 0x01) != 0) {
        f32 target_angle = atan2f(delta.x, delta.z);
        if (g_egequip_interact_view_angle_limit <= EgUtil_AngleAbsDiff(g_egfield_spawn_pos.transform.angle, target_angle)) {
            return;
        }
    }

    if ((desc->interact_angle_flags_2c & 0x06) != 0) {
        s32 angle_mismatch = 1;
        if ((desc->interact_angle_flags_2c & 0x02) != 0) {
            if (EgUtil_AngleAbsDiff(g_egfield_spawn_pos.transform.angle, actor->transform.angle) < g_egequip_interact_front_angle_limit) {
                angle_mismatch = 0;
            }
        }
        if ((desc->interact_angle_flags_2c & 0x04) != 0) {
            if (EgUtil_AngleAbsDiff(g_egfield_spawn_pos.transform.angle, actor->transform.angle + g_egequip_interact_back_angle_offset) < g_egequip_interact_back_angle_limit) {
                angle_mismatch = 0;
            }
        }
        if (angle_mismatch != 0) {
            return;
        }
    }

    if ((desc->behavior_flags_12 & 0x02) != 0) {
        g_egequip_locked_target_id = actor->record_index;
    }
    prompt_state = g_egequip_interact_prompt_state;
    if (prompt_state == (s32)g_egequip_default_state_id) {
        return;
    }

    EgField_OpenEntityText(actor);
    if (actor->interact_sfx_id_1ea != 0 && ActiveVoice_IsPresent(actor->interact_sfx_id_1ea) == 0) {
        atof(actor->interact_sfx_id_1ea);
    }
    g_egequip_interact_prompt_state = (s32)g_egequip_default_state_id;
}

s32 EgEquip_EvaluateAttackHit(EgEquipWave4HitContext *hit_ctx, EgEquipWave4Actor *target_actor) {
    EgEquipWave4SlotLink *target_slot = target_actor->slot_link;
    EgEquipWave4ActorDescriptor *target_desc = target_slot->descriptor;
    EgEquipWave4Actor *attacker = hit_ctx->owner;
    u16 target_mask = target_desc->target_attr_mask_90;
    u16 attacker_mask = 0;
    u8 attacker_kind = attacker->faction_kind_141;
    s32 can_hit_phys;
    s32 can_hit_elem;
    s32 hit_result = 0;

    if (attacker_kind == 0) {
        if (g_egfield_camera_ptr != NULL && g_egfield_camera_ptr->descriptor != NULL) {
            attacker_mask = g_egfield_camera_ptr->descriptor->attacker_attr_mask_44;
        }
    } else if (attacker_kind == 5) {
        if (g_egmenu_tasks[attacker->record_index].active_flag_2c != 0) {
            return 0;
        }
        if (g_egfield_equip_slots.slot_link != NULL && g_egfield_equip_slots.slot_link->descriptor != NULL) {
            attacker_mask = g_egfield_equip_slots.slot_link->descriptor->attacker_attr_mask_44;
        }
    } else {
        return 0;
    }

    can_hit_phys = ((attacker_mask & 0x8000) == 0);
    if ((target_mask & 0x8000) != 0) {
        u8 equip_state = g_egcore_party_status.members[g_egcore_party_status.active_index & 1].equip_state;
        can_hit_phys = 0;
        if (equip_state == 0x1E && g_egequip_equip_match_mode == 2) {
            u16 common_mask = target_mask & attacker_mask;
            if ((common_mask & 0x7000) != 0) {
                can_hit_phys = 1;
            }
        }
    }

    can_hit_elem = 1;
    if ((target_mask & 0x0F00) != 0) {
        if ((target_mask & 0x0800) != 0) {
            can_hit_elem = (attacker_mask & 0x0400) != 0;
        } else if ((target_mask & 0x0400) != 0) {
            can_hit_elem = (attacker_mask & 0x0800) != 0;
        } else if ((target_mask & 0x0200) != 0) {
            can_hit_elem = (attacker_mask & 0x0100) != 0;
        } else if ((target_mask & 0x0100) != 0) {
            can_hit_elem = (attacker_mask & 0x0200) != 0;
        }
    }

    EgMenu_BuildRenderCommand(hit_ctx, target_actor, &target_actor->hit_info);
    if (can_hit_phys == 0 || can_hit_elem == 0) {
        target_actor->hit_info.damage_154 = 0;
    } else {
        hit_result = 1;
    }

    if (target_mask == 0 || target_actor->slot_link->descriptor->hit_enable_mask_92 == 0) {
        hit_result = 0;
    }

    if (target_actor->hit_sfx_id_1ed != 0 && ActiveVoice_IsPresent(target_actor->hit_sfx_id_1ed) == 0) {
        atof(target_actor->hit_sfx_id_1ed);
    }

    if ((target_actor->slot_link->descriptor->behavior_flags_12 & 0x08) != 0) {
        s32 roll = rand() & 0xFFFF;
        if (((roll * 5) >> 16) == 0) {
            EgActor_SpawnPartnerEntity(target_actor);
        }
    }

    return hit_result;
}

void EgEquip_ApplyDamageAndEffects(EgEquipWave4Actor *actor, s32 damage, const EgEquipWave4Vec3 *hit_pos) {
    EgEquipWave4SlotLink *slot_link;
    EgEquipWave4ActorDescriptor *desc;
    EgEquipWave4Vec3 effect_pos;

    actor->hit_info.hit_state_150 = 0;
    if (actor->dead_flag_143 != 0) {
        return;
    }

    if (damage == -1) {
        actor->hp_1f0 = 0;
    } else {
        s16 current_hp = actor->hp_1f0;
        if (current_hp == 0) {
            desc = actor->slot_link->descriptor;
            if (desc->hit_fx_id_1d != 0) {
                EgRender_SpawnEffectParticles(
                    actor,
                    hit_pos,
                    desc->hit_fx_id_1d,
                    (s32)desc->fx_flag_1b - 1,
                    desc->fx_param_1c,
                    (f32)desc->fx_scale_1e * g_egequip_hit_fx_scale_factor,
                    0.0f);
            }
            return;
        }
        if (damage < current_hp) {
            actor->hp_1f0 = (s16)((u16)current_hp - damage);
        } else {
            actor->hp_1f0 = 0;
        }
    }

    if (actor->hp_1f0 > 0) {
        desc = actor->slot_link->descriptor;
        if (desc->hit_fx_id_1d != 0) {
            EgRender_SpawnEffectParticles(
                actor,
                hit_pos,
                desc->hit_fx_id_1d,
                (s32)desc->fx_flag_1b - 1,
                desc->fx_param_1c,
                (f32)desc->fx_scale_1e * g_egequip_hit_fx_scale_factor,
                0.0f);
        }
        return;
    }

    slot_link = actor->slot_link;
    desc = slot_link->descriptor;
    actor->hp_1f0 = 0;
    effect_pos.x = actor->position.x;
    effect_pos.y = actor->position.y + (slot_link->model_metrics_1c->height_offset_14 * actor->transform.scale_y);
    effect_pos.z = actor->position.z;

    if (desc->death_fx_id_1a != 0) {
        EgRender_SpawnEffectParticles(
            actor,
            &effect_pos,
            desc->death_fx_id_1a,
            (s32)desc->fx_flag_1b - 1,
            desc->fx_param_1c,
            (f32)desc->fx_scale_1e * g_egequip_death_fx_scale_factor,
            (f32)desc->fx_param_18);
        slot_link = actor->slot_link;
    }

    if (slot_link->descriptor->death_sub_fx_14 != 0) {
        EgEquip_AllocEffectSlot((EgEquipEntity *)actor, (const EgEquipVec4 *)&effect_pos);
    }

    if (actor->death_sfx_id_1e1 != 0) {
        atof(actor->death_sfx_id_1e1);
    }

    if ((actor->slot_link->descriptor->behavior_flags_12 & 0x01) == 0 && actor->drop_item_id != 0) {
        actor->dead_flag_143 = 1;
        EgAi_TrySpawnChestOrDrop((EgEquipWave3Actor *)actor, actor->drop_item_id);
    }
}

void EgEquip_UpdateActionAnimationEnd(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action) {
    EgField_UpdateEntityAnim((EgEquipActor *)actor, action->status, 0);
    if (action->timer_6a != 0) {
        action->timer_6a--;
        return;
    }

    if (action->submode == 0) {
        EgEquipAnimState *anim = actor->anim_state;
        if (anim->anim_id != action->status) {
            return;
        }
        if (anim->frame < anim->frame_count) {
            return;
        }
        if (anim->frame == 1) {
            action->submode = 1;
            return;
        }
    } else if (g_egequip_global_action_mode == 7) {
        return;
    }

    action->sub_flag = 0;
    action->mode = 0xFE;
    actor->hit_info.hit_state_150 = 0;
}

void EgEquip_TryEnterEngageAction(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action) {
    EgEquipWave4ActorDescriptor *desc;
    s16 step_state;

    if (action->accum_y < actor->position.y) {
        action->accum_y = actor->position.y;
    }

    desc = actor->slot_link->descriptor;
    (void)desc;
    if (EgEquip_StepAttackChargeAction(actor, action) == 0) {
        return;
    }

    EgCore_TriggerEntityAttachment(actor, 6);
    step_state = action->step_state_64;
    if (step_state <= 0) {
        action->status = 9;
        action->mode = 0x0D;
        return;
    }

    if (action->status < 0x18) {
        action->mode = 5;
        action->status = (u8)EgEquip_ResolveMotionDirection((EgEquipEntity *)actor, (const EgEquipMotionState *)action, action->step_amount);
    } else {
        action->status += 1;
        action->mode = 0x0B;
    }
}

s32 EgEquip_StepActionPatternA(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action) {
    return EgEquip_StepActionWithTable(actor, action, g_egequip_action_handlers_a);
}

s32 EgEquip_StepActionPatternB(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action) {
    return EgEquip_StepActionWithTable(actor, action, g_egequip_action_handlers_b);
}

void EgEquip_UpdateMaterializeEffect(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action) {
    EgEquipAnimState *anim;
    u8 status = (u8)((action->anim_variant & 1) << 3);

    action->status = status;
    EgField_UpdateEntityAnimAlt((EgEquipActor *)actor, status, 1);

    anim = actor->anim_state;
    if (anim->frame_count == 0x78) {
        if (anim->anim_id == 0x7F || anim->frame < (u16)(anim->frame_count - 0x0C)) {
            actor->visual_flag = 1;
            actor->transform.scale_z = 0.0f;
            actor->transform.scale_x = 0.0f;
            actor->color_rgba[3] = 0.0f;
            actor->color_rgba[0] = 128.0f;
            actor->color_rgba[2] = 128.0f;
            actor->transform.scale_y = action->target_scale * 5.0f;
            actor->color_rgba[1] = 128.0f;
        } else {
            s32 remaining = (s32)anim->frame_count - (s32)anim->frame;
            f32 ratio = (f32)remaining / 12.0f;
            f32 progress = 1.0f - ratio;
            f32 scale_xz = progress * action->target_scale;
            f32 height_reduce = progress * 4.0f;
            f32 alpha = progress * 127.0f;

            actor->transform.scale_x = scale_xz;
            actor->transform.scale_z = scale_xz;
            actor->color_rgba[3] = alpha;
            actor->transform.scale_y = (5.0f - height_reduce) * action->target_scale;
        }
    } else {
        f32 target_scale = action->target_scale;

        actor->transform.scale_x = target_scale;
        actor->visual_flag = 1;
        actor->color_rgba[0] = 128.0f;
        actor->transform.scale_y = target_scale;
        actor->transform.scale_z = target_scale;
        actor->color_rgba[2] = 128.0f;
        actor->color_rgba[1] = 128.0f;
        if (anim->anim_id == 0x7F) {
            actor->color_rgba[3] = 0.0f;
        } else {
            actor->color_rgba[3] = ((f32)anim->frame * 127.0f) / (f32)anim->frame_count;
        }
    }

    if (anim->anim_id == action->status && anim->frame >= anim->frame_count) {
        f32 target_scale = action->target_scale;

        actor->visual_flag = 0;
        actor->transform.scale_x = target_scale;
        actor->transform.scale_y = target_scale;
        actor->transform.scale_z = target_scale;
        action->submode = 0;
        actor->color_rgba[3] = 127.0f;
        action->action_tag_b4 = 0x17;
        action->mode = 3;
        action->phase_flag_62 = 2;
        action->sub_flag = 0;
    }
}
