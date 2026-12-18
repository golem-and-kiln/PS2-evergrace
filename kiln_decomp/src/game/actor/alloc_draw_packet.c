#include "common.h"
#include "actor/alloc_draw_packet.h"

s32 EgActor_ReturnZero(void) {
    return 0;
}

void EgActor_NoOp(void) {
    return;
}

EgActorW11DrawPacket *EgActor_AllocDrawPacket(
    EgActorW11Entity *entity,
    u32 flags_byte,
    u16 half_lo,
    u16 result_half,
    const EgActorW11Vec4 *pos_a,
    const EgActorW11Vec4 *pos_b,
    EgActorW11PacketCallback hit_cb,
    f32 depth
) {
    EgActorW11DrawPacket *packet = NULL;
    s32 i;

    for (i = 0; i < EG_ACTOR_W11_DRAW_PACKET_COUNT; i++) {
        if (g_egmenu_draw_packets[i].half_lo == 0U) {
            packet = &g_egmenu_draw_packets[i];
            break;
        }
    }

    if (packet == NULL) {
        return NULL;
    }

    packet->flags_byte = (u8)flags_byte;
    packet->half_lo = half_lo;
    packet->depth = depth;
    packet->vec_primary = *pos_a;
    packet->vec_secondary = *pos_b;
    packet->result_half = (s16)result_half;
    packet->callback = hit_cb;
    packet->entity = entity;
    packet->mode_flag_34 = 0U;
    packet->skip_stage1 = 0U;
    packet->attr_byte = (u8)(1U << (entity->entity_type & 0x1FU));

    return packet;
}

EgActorW11DrawPacket *EgActor_AllocRangeDrawPacket(
    EgActorW11Entity *entity,
    u32 flags_byte,
    u16 half_lo,
    u16 result_half,
    const EgActorW11Vec4 *pos_a,
    const EgActorW11Vec4 *pos_b,
    EgActorW11PacketCallback hit_cb,
    f32 param_a,
    f32 param_b
) {
    EgActorW11DrawPacket *packet = NULL;
    s32 i;

    for (i = 0; i < EG_ACTOR_W11_DRAW_PACKET_COUNT; i++) {
        if (g_egmenu_draw_packets[i].half_lo == 0U) {
            packet = &g_egmenu_draw_packets[i];
            break;
        }
    }

    if (packet == NULL) {
        return NULL;
    }

    packet->flags_byte = (u8)flags_byte;
    packet->half_lo = half_lo;
    packet->param_38 = param_a;
    packet->param_3c = param_b;
    packet->vec_primary = *pos_a;
    packet->vec_secondary = *pos_b;
    packet->result_half = (s16)result_half;
    packet->callback = hit_cb;
    packet->entity = entity;
    packet->mode_flag_34 = 1U;
    packet->attr_byte = (u8)(1U << (entity->entity_type & 0x1FU));

    return packet;
}

s32 EgActor_ComputeHitDamage(const EgActorW11DrawPacket *packet, const EgActorW11Entity *target) {
    const EgActorW11Entity *attacker = packet->entity;
    s32 val_a = 0;
    s32 val_b = 0;
    s32 src_mode;
    s32 atk_a = 0;
    s32 atk_b = 0;
    u32 def_mask;
    s32 def_a;
    s32 def_b;
    u8 target_type;
    s32 damage;

    if (attacker->entity_type == 5U) {
        src_mode = g_egmenu_tasks[attacker->slot_id].host_mode;
    } else {
        src_mode = (s32)attacker->entity_type;
    }

    if (src_mode == 0) {
        u16 half_lo = packet->half_lo;

        if ((half_lo & 0x8000U) != 0U) {
            s32 state_idx = (s32)g_egmenu_fx_player_state->state_flag - 0x20;

            def_mask = (u32)half_lo;
            switch (state_idx) {
                case 0:
                case 19:
                    atk_a = (s32)g_egcore_party_status.stat_2e;
                    break;
                case 2:
                case 20:
                    atk_a = (s32)g_egcore_party_status.stat_30;
                    break;
                case 21:
                    atk_a = (s32)g_egcore_party_status.stat_32;
                    break;
                default:
                    atk_a = (s32)g_egcore_party_status.stat_2c;
                    break;
            }

            if ((def_mask & 0x0F00U) != 0U) {
                atk_b = (s32)g_egcore_party_status.stat_34;
            } else {
                atk_b = 0;
            }
        } else {
            def_mask = (u32)half_lo & 0x0F00U;
            if (half_lo == g_egcore_party_status.stat_56) {
                atk_b = (s32)g_egcore_party_status.stat_34;
            } else {
                u32 side = g_egcore_party_status.flags & 1U;
                u8 id_b = g_egcore_party_status.bank_slots[side][7];
                u8 id_a = g_egcore_party_status.bank_slots[side][4];
                const EgActorW11InvItem *inv_b = g_egscript_inventory_blocks[((u32)id_b + 0x2BCU) * 2U + side];
                const EgActorW11InvItem *inv_a = g_egscript_inventory_blocks[((u32)id_a + 0x190U) * 2U + side];

                atk_b = ((s32)g_egcore_party_status.stat_1c / 2) + (s32)inv_b->stat_42 + (s32)inv_a->stat_42;
            }
            atk_a = 0;
        }
    } else if (src_mode == 3) {
        u16 half_lo = packet->half_lo;

        if ((half_lo & 0x8000U) != 0U) {
            def_mask = (u32)half_lo;
            atk_a = (s32)packet->result_half;
            atk_b = ((def_mask & 0x0F00U) != 0U) ? atk_a : 0;
        } else {
            def_mask = (u32)half_lo & 0x0F00U;
            atk_a = 0;
            atk_b = (s32)packet->result_half;
        }
    } else {
        def_mask = (u32)packet->half_lo;
        atk_a = 0;
        atk_b = 0;
        if ((def_mask & 0x7000U) != 0U) {
            atk_a = (s32)packet->result_half;
        }
        if ((def_mask & 0x0F00U) != 0U) {
            atk_b = (s32)packet->result_half;
        }
    }

    target_type = target->entity_type;
    if (target_type == 0U) {
        if ((def_mask & 0x4000U) != 0U) {
            def_a = (s32)g_egcore_party_status.stat_48;
        } else if ((def_mask & 0x2000U) != 0U) {
            def_a = (s32)g_egcore_party_status.stat_4a;
        } else if ((def_mask & 0x1000U) != 0U) {
            def_a = (s32)g_egcore_party_status.stat_4c;
        } else {
            def_a = 1;
        }

        if ((def_mask & 0x0800U) != 0U) {
            def_b = (s32)g_egcore_party_status.stat_4e;
        } else if ((def_mask & 0x0400U) != 0U) {
            def_b = (s32)g_egcore_party_status.stat_50;
        } else if ((def_mask & 0x0200U) != 0U) {
            def_b = (s32)g_egcore_party_status.stat_52;
        } else if ((def_mask & 0x0100U) != 0U) {
            def_b = (s32)g_egcore_party_status.stat_54;
        } else {
            def_b = 1;
        }
    } else if (target_type == 3U) {
        const EgActorW11EntityInfo *info = target->data_ptr->info;

        if ((def_mask & 0x4000U) != 0U) {
            def_a = (s32)info->def_a_0;
        } else if ((def_mask & 0x2000U) != 0U) {
            def_a = (s32)info->def_a_1;
        } else if ((def_mask & 0x1000U) != 0U) {
            def_a = (s32)info->def_a_2;
        } else {
            def_a = 1;
        }

        if ((def_mask & 0x0800U) != 0U) {
            def_b = (s32)info->def_b_0;
        } else if ((def_mask & 0x0400U) != 0U) {
            def_b = (s32)info->def_b_1;
        } else if ((def_mask & 0x0200U) != 0U) {
            def_b = (s32)info->def_b_2;
        } else if ((def_mask & 0x0100U) != 0U) {
            def_b = (s32)info->def_b_3;
        } else {
            def_b = 1;
        }
    } else if (target_type == 2U) {
        u16 resist = target->data_ptr->info->resist_92;

        if (resist == 0U) {
            def_a = 1;
            def_b = 1;
        } else {
            def_b = (s32)resist;
            def_a = def_b;
        }
    } else {
        def_a = 1;
        def_b = 1;
    }

    if (def_a == 0) {
        def_a = 1;
    }

    if (atk_a != 0) {
        s32 base_a = (atk_a * atk_a) / (def_a * 2);

        if (atk_a < def_a) {
            val_a = base_a;
        } else {
            val_a = (atk_a - def_a) + base_a;
        }
    }

    if (atk_b != 0) {
        s32 base_b = (atk_b * atk_b) / (def_b * 2);

        if (atk_b < def_b) {
            val_b = base_b;
        } else {
            val_b = (atk_b - def_b) + base_b;
        }
    }

    if (val_b < 0) {
        val_b = 0;
    }
    if (val_a < 0) {
        val_a = 0;
    }

    damage = val_a + val_b;

    if (src_mode == 0 && (packet->half_lo & 0x8000U) != 0U) {
        if (g_egcore_party_status.max_disp_hp == 0) {
            damage = 0;
        } else {
            f32 scaled = ((f32)damage * (f32)g_egfield_player_status.short_9a) / (f32)g_egcore_overlay_timer;

            damage = (s32)(s16)(s32)scaled;
            if (((g_egcore_party_status.flags >> 2) & 1U) != 0U) {
                f32 thresh = g_egfield_player_status.float_94 * 255.0f;
                f32 cap_f = (f32)((g_egcore_party_status.flags >> 24) & 0xFFU);

                if (thresh < cap_f) {
                    damage = (s32)(s16)(s32)(((f32)damage * g_egfield_player_status.float_94 * 255.0f) / cap_f);
                }
            }
        }
    }

    if (g_egcore_party_status.flags_68[g_egcore_party_status.flags & 1U] != 0U) {
        if (src_mode != 0) {
            damage *= 2;
        } else {
            damage /= 2;
        }
    }

    if (target_type == 0U) {
        damage = EgScript_UpdateEquipDurability(0, 4, damage);
    }

    if (damage >= 0x2710) {
        damage = 0x270F;
    }
    if (damage <= 0) {
        damage = 1;
    }

    if (target->entity_type == 0U) {
        if (target->model_info->kind_byte == 0x58U) {
            if (src_mode != 3) {
                damage = 0;
            } else if (packet->sub_flag_35 == 1U) {
                damage /= 10;
            } else if (packet->sub_flag_35 == 2U) {
                damage = 0;
            }
            EgScript_UpdateEquipDurability(0, 1, 0);
        }
    } else if (target->entity_type == 3U) {
        s8 attr_07 = packet->pad_07;

        if (attr_07 == 1) {
            damage = 0;
        } else if (attr_07 == 3) {
            if (damage < 0) {
                damage = -damage;
            }
            damage = -damage;
        } else {
            damage = EgEquip_ScaleSlotDamageByAnim(target, damage);
        }
    }

    if (src_mode == 3 && target->entity_type == 0U) {
        s32 hp_cap = (s32)g_egcore_party_status.cur_hp / 5;

        damage *= 5;
        if (hp_cap < damage) {
            damage = hp_cap;
        }
    }

    return damage;
}

void EgActor_TriggerGuardSparkEffect(EgActorW11Entity *entity, EgActorW11Entity *target, EgActorW11DrawPacket *packet) {
    (void)entity;
    (void)target;
    EgWorld_PlaySoundEffectAtPos(&packet->vec_primary, g_egfield_guard_effect_id, 4, -1, 0, 0x3F, -1, -1, 0);
}
