#include "equip/pattern_damage_reaction.h"

static s32 eg_equip_w14_check_guard_block(EgEquipW14Actor *actor, const EgEquipW14ActionState *action) {
    s8 player_state;

    if (g_egfield_player_status.state_73 == 2) {
        u32 active_char = g_egcore_party_status.parity & 1U;
        u8 slot_id = g_egcore_party_status.slot_83[active_char][0];

        if ((slot_id == 0x19U && action->status_09 == 0xAU) ||
            (slot_id == 0x1AU && action->status_09 == 0xBU)) {
            EgCore_UpdateActorAttachStatus(actor, 0xF);
            return 0;
        }
    }

    player_state = g_egfield_player_status.state_73;
    if (player_state == 2) {
        u32 active_char = g_egcore_party_status.parity & 1U;
        u8 slot_id = g_egcore_party_status.slot_83[active_char][0];
        const EgEquipW14InvItem *item = g_egscript_inventory_blocks[((u32)slot_id + 0x2BCU) * 2U + active_char];

        if (item->equip_tier_40 == 1U) {
            const EgEquipW14ActorDescriptor *desc = actor->slot_link->descriptor;

            if (desc->counter_zone_f7 == 1U) {
                f32 yaw_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->angle);

                if (g_egequip_w14_counter_angle_a < yaw_diff) {
                    return 0;
                }
            }
            if ((s32)actor->slot_link->descriptor->counter_zone_f7 == (s32)player_state) {
                f32 yaw_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->angle);

                if (yaw_diff < g_egequip_w14_counter_angle_b) {
                    return 0;
                }
            }
        }
    }

    if (g_egfield_player_status.mode_40 == 7U) {
        const EgEquipW14ActorDescriptor *desc = actor->slot_link->descriptor;

        if (desc->evade_cooldown_flag_f6 == 1U) {
            f32 yaw_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->angle);

            if (g_egequip_w14_counter_angle_c < yaw_diff) {
                return 0;
            }
            desc = actor->slot_link->descriptor;
        }
        if (desc->evade_cooldown_flag_f6 == 2U) {
            f32 yaw_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->angle);

            if (yaw_diff < g_egequip_w14_counter_angle_d) {
                return 0;
            }
        }
    }

    return 1;
}

static void eg_equip_w14_apply_hit_color(EgEquipW14Actor *actor, u16 hit_flags) {
    if ((hit_flags & 0x800U) != 0U) {
        actor->color_rgba[0] = 255.0f;
        actor->color_rgba[1] = 236.0f;
        actor->color_rgba[2] = 103.0f;
    } else if ((hit_flags & 0x400U) != 0U) {
        actor->color_rgba[0] = 101.0f;
        actor->color_rgba[1] = 193.0f;
        actor->color_rgba[2] = 146.0f;
    } else if ((hit_flags & 0x100U) != 0U) {
        actor->color_rgba[0] = 88.0f;
        actor->color_rgba[1] = 165.0f;
        actor->color_rgba[2] = 230.0f;
    } else {
        actor->color_rgba[0] = 144.0f;
        actor->color_rgba[1] = 96.0f;
        actor->color_rgba[2] = 112.0f;
    }
}

void EgEquip_InitActorByPattern(EgEquipW14Actor *actor) {
    g_egequip_w13_pattern_table[actor->slot_link->kind_id_02].init_fn(actor);
}

s32 EgEquip_ProcessActorDamageReaction(EgEquipW14Actor *actor, EgEquipW14ActionState *action, u8 aggro_flag) {
    s32 reaction_mode = (s32)aggro_flag;
    s32 saved_damage;

    if (action->clear_hit_on_react_6b != 0U) {
        actor->hit_150.parts.flags_150 = 0U;
        actor->hit_150.parts.damage_154 = 0;
        return 0;
    }

    if (action->hp_64 <= 0) {
        actor->hit_150.parts.flags_150 = 0U;
        actor->hit_150.parts.damage_154 = 0;
        action->status_09 = 9U;
        action->mode_08 = 0xDU;
        return 1;
    }

    if (actor->hit_150.parts.damage_154 < 0) {
        reaction_mode = 2;
    } else {
        if (reaction_mode == 1) {
            actor->hit_150.parts.damage_154 = 0;
        }

        if ((actor->hit_150.raw64 & 0x00FE0000ULL) == 0x000C0000ULL) {
            action->status_09 = 9U;
            action->mode_08 = 0xDU;
            action->hp_64 = 0;
            return 1;
        }

        if (action->guard_timer_62 != 0U) {
            actor->hit_150.parts.damage_154 = 0;
            actor->hit_150.parts.flags_150 = 0U;
            action->guard_timer_62 = (u8)(action->guard_timer_62 - 1U);
        }

        if (action->mode_08 == 9U && eg_equip_w14_check_guard_block(actor, action) != 0) {
            if (actor->hit_150.parts.damage_154 != 0) {
                EgCore_UpdateActorAttachStatus(actor, 9);
            }
            actor->hit_150.parts.flags_150 = 0U;
            actor->hit_150.parts.damage_154 = 0;
            return 0;
        }

        if (actor->hit_150.parts.flags_150 == 0U) {
            actor->hit_150.parts.damage_154 = 0;
            return 0;
        }
    }

    EgCore_RegisterActorAttachment(actor, (s32)actor->hit_150.parts.damage_154);
    if (actor->hit_150.parts.damage_154 == 0) {
        actor->hit_150.parts.flags_150 = 0U;
        return 0;
    }

    action->color_timer_63 = 6U;
    eg_equip_w14_apply_hit_color(actor, actor->hit_150.parts.flags_150);

    if (reaction_mode == 5) {
        action->hp_64 = -1;
        action->status_09 = 9U;
        action->mode_08 = 0xDU;
        return 1;
    }

    action->hit_reacted_0a = 1U;
    if (reaction_mode != 1) {
        action->hp_64 = (s16)((u16)action->hp_64 - (u16)actor->hit_150.parts.damage_154);
        if (actor->max_hp_200 < action->hp_64) {
            action->hp_64 = actor->max_hp_200;
        }
    }

    if ((actor->hit_150.raw64 & 0x00FE8000ULL) == 0x00008000ULL) {
        EgAnim_HealPlayerPercent((s32)actor->hit_150.parts.damage_154);
    }

    saved_damage = (s32)actor->hit_150.parts.damage_154;
    actor->hit_150.parts.damage_154 = 0;
    actor->hit_150.parts.flags_150 = 0U;

    if (reaction_mode == 6 && (actor->hit_150.raw64 & 0x00FE0000ULL) != 0x00080000ULL) {
        actor->hit_150.raw64 &= ~0x00FE0000ULL;
    }

    if (reaction_mode >= 3) {
        u64 hit_type = actor->hit_150.raw64 & 0x00FE0000ULL;

        if (hit_type == 0x00020000ULL || hit_type == 0x000A0000ULL) {
            action->hp_64 = -1;
        }
    }

    if (actor->slot_link->descriptor->no_break_steal_135 == 0U) {
        EgEquip_TryBreakOrStealTarget(actor, action, 0, saved_damage);
    }

    if (action->hp_64 <= 0 && reaction_mode != 1) {
        action->status_09 = 9U;
        action->mode_08 = 0xDU;
        return 1;
    }

    if (reaction_mode == 2 || reaction_mode == 4) {
        return 0;
    }

    return EgEquip_SetupChargeMovePhase(actor, action, saved_damage);
}
