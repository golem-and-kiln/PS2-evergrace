#include "ai/state_attack_move.h"

void EgAi_UpdateDashAttackState(EgAiW7Actor *actor, EgAiW7State *state) {
    u8 step;

    state->action_timer = 0;
    step = state->step;
    if (step == 0) {
        EgWorld_StepWrappedAngle(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_dash_turn_scale_a);
        actor->pos_x += sinf(actor->yaw) * 80.0f;
        actor->pos_z += CRT__cosf(actor->yaw) * 80.0f;
        state->anim_id = 0x1D;
        EgField_UpdateEntityAnimAlt(actor, 0x1D, 0);
        state->step_sub = 1;
        state->step_height = 0.0f;
        state->step = (u8)(state->step + 1);
    } else if (step == 1) {
        EgWorld_StepWrappedAngle(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_dash_turn_scale_b);
        actor->pos_x += sinf(actor->yaw) * 80.0f;
        actor->pos_z += CRT__cosf(actor->yaw) * 80.0f;
        state->anim_id = 0x1D;
        EgField_UpdateEntityAnim(actor, 0x1D, 0);
        state->step_height += 5.0f;
        if (EgWorld_StepFloatTowards(&actor->pos_y, actor->u_1a4.ground_y, state->step_height) != 0) {
            state->step = (u8)(state->step + 1);
        }
    } else if (step == 2) {
        EgAiW7AnimState *anim;

        state->anim_id = 0x1E;
        EgField_UpdateEntityAnimAlt(actor, 0x1E, 0);
        anim = actor->anim;
        if (anim->anim_id == 0x1E && anim->frame >= anim->end_frame) {
            state->step = 100;
        }
    } else if (step == 100) {
        state->anim_id = 1;
        EgField_UpdateEntityAnim(actor, 1, 1);
    }
}

void EgAi_UpdateChargeAttackState(EgAiW7Actor *actor, EgAiW7State *state) {
    u8 step;

    state->action_timer = 0;
    step = state->step;
    if (step == 0) {
        actor->pos_x += sinf(actor->yaw) * 50.0f;
        actor->pos_z += CRT__cosf(actor->yaw) * 50.0f;
        state->anim_id = 0x1E;
        EgField_UpdateEntityAnim(actor, 0x1E, 0);
        state->step_sub = 1;
        state->step_height = 0.0f;
        state->step = (u8)(state->step + 1);
    } else if (step == 1) {
        actor->pos_x += sinf(actor->yaw) * 50.0f;
        actor->pos_z += CRT__cosf(actor->yaw) * 50.0f;
        state->anim_id = 0x1E;
        EgField_UpdateEntityAnim(actor, 0x1E, 0);
        state->step_height += 3.0f;
        if (EgWorld_StepFloatTowards(&actor->pos_y, actor->u_1a4.ground_y, state->step_height) != 0) {
            state->step = (u8)(state->step + 1);
        }
    } else if (step == 2) {
        EgAiW7AnimState *anim;

        state->anim_id = 0x1E;
        EgField_UpdateEntityAnimAlt(actor, 0x1E, 0);
        anim = actor->anim;
        if (anim->anim_id == 0x1E && anim->frame >= anim->end_frame) {
            state->step = 100;
        }
    } else if (step == 100) {
        state->anim_id = 1;
        EgField_UpdateEntityAnim(actor, 1, 1);
    }
}

void EgAi_UpdateStrafeMoveState(EgAiW7Actor *actor, EgAiW7State *state) {
    f32 scale;
    f32 max_step;
    f32 min_step;
    f32 diff;

    scale = g_egai_w7_strafe_turn_scale;
    max_step = g_egai_w7_strafe_turn_max;
    min_step = g_egai_w7_strafe_turn_min;
    EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * scale, min_step, max_step);
    diff = EgUtil_AngleSignedDiff(g_egcore_hud_default_scale, state->target_yaw + max_step);
    if (0.0f < diff) {
        EgWorld_LerpStepWrappedAngleClamped(&state->move_angle, state->target_yaw + g_egai_w7_strafe_angle_left, actor->params->config->turn_rate * scale, min_step, max_step);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 2;
        EgField_UpdateEntityAnim(actor, 2, 1);
    } else {
        EgWorld_LerpStepWrappedAngleClamped(&state->move_angle, state->target_yaw - g_egai_w7_strafe_angle_right, actor->params->config->turn_rate * scale, min_step, max_step);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 3;
        EgField_UpdateEntityAnim(actor, 3, 1);
    }
}

void EgAi_UpdateJumpAttackState(EgAiW7Actor *actor, EgAiW7State *state) {
    u8 step;

    step = state->step;
    if (step == 0) {
        EgAiW7AnimState *anim;

        state->anim_id = 0x1C;
        EgField_UpdateEntityAnim(actor, 0x1C, 0);
        anim = actor->anim;
        if (anim->anim_id == 0x1C && anim->frame >= anim->end_frame) {
            state->action_timer = 0x1E0;
            state->step_height = 150.0f;
            state->step = (u8)(state->step + 1);
        }
        state->step_sub = 1;
    } else if (step == 1) {
        EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_jump_turn_scale_a, g_egai_w7_jump_turn_min_a, g_egai_w7_jump_turn_max_a);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 0x1C;
        EgField_UpdateEntityAnim(actor, 0x1C, 0);
        state->step_height -= 5.0f;
        actor->pos_y -= state->step_height;
        if (state->step_height < 0.0f) {
            state->step = 100;
        }
    } else if (step == 100) {
        EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_jump_turn_scale_b, g_egai_w7_jump_turn_min_b, g_egai_w7_jump_turn_max_b);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 0;
        EgField_UpdateEntityAnim(actor, 0, 1);
    }
}

void EgAi_UpdateLungeAttackState(EgAiW7Actor *actor, EgAiW7State *state) {
    u8 step;

    state->action_timer = 0;
    step = state->step;
    if (step == 0) {
        EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_lunge_turn_scale_a, g_egai_w7_lunge_turn_min_a, g_egai_w7_lunge_turn_max_a);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 0x1D;
        EgField_UpdateEntityAnim(actor, 0x1D, 0);
        state->step_sub = 1;
        state->step_height = 0.0f;
        state->step = (u8)(state->step + 1);
    } else if (step == 1) {
        EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw, actor->params->config->turn_rate * g_egai_w7_lunge_turn_scale_b, g_egai_w7_lunge_turn_min_b, g_egai_w7_lunge_turn_max_b);
        actor->pos_x += sinf(state->move_angle) * 50.0f;
        actor->pos_z += CRT__cosf(state->move_angle) * 50.0f;
        state->anim_id = 0x1D;
        EgField_UpdateEntityAnim(actor, 0x1D, 0);
        state->step_height += 3.0f;
        if (EgWorld_StepFloatTowards(&actor->pos_y, actor->u_1a4.ground_y, state->step_height) != 0) {
            state->step = (u8)(state->step + 1);
        }
    } else if (step == 2) {
        EgAiW7AnimState *anim;

        state->anim_id = 0x1E;
        EgField_UpdateEntityAnimAlt(actor, 0x1E, 0);
        anim = actor->anim;
        if (anim->anim_id == 0x1E && anim->frame >= anim->end_frame) {
            state->step = 100;
        }
    } else if (step == 100) {
        state->anim_id = 1;
        EgField_UpdateEntityAnim(actor, 1, 1);
    }
}

void EgAi_UpdateCircleMoveState(EgAiW7Actor *actor, EgAiW7State *state) {
    f32 bias;
    f32 prev_yaw;
    f32 diff;
    f32 yaw_delta;
    f32 turn_rate;
    u8 anim_id;

    bias = g_egai_w7_circle_angle_bias;
    prev_yaw = actor->yaw;
    diff = EgUtil_AngleSignedDiff(g_egfield_spawn_pos.yaw, state->target_yaw + bias);
    if (g_egai_w7_circle_pos_thresh < diff) {
        f32 scale_a;

        scale_a = g_egai_w7_circle_turn_scale_a;
        EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw + g_egai_w7_circle_angle_off_a, actor->params->config->turn_rate * scale_a, scale_a, bias);
    } else {
        f32 diff_neg;

        diff_neg = EgUtil_AngleSignedDiff(g_egfield_spawn_pos.yaw, state->target_yaw + bias);
        if (diff_neg < g_egai_w7_circle_neg_thresh) {
            f32 scale_b;

            scale_b = g_egai_w7_circle_turn_scale_b;
            EgWorld_LerpStepWrappedAngleClamped(&actor->yaw, state->target_yaw - g_egai_w7_circle_angle_off_b, actor->params->config->turn_rate * scale_b, scale_b, bias);
        }
    }

    actor->pos_x += sinf(actor->yaw) * 100.0f;
    actor->pos_z += CRT__cosf(actor->yaw) * 100.0f;
    yaw_delta = EgUtil_AngleSignedDiff(actor->yaw, prev_yaw);
    turn_rate = actor->params->config->turn_rate;
    if ((turn_rate * 0.5f) < yaw_delta) {
        anim_id = 2;
    } else if (yaw_delta < ((-turn_rate) * 0.5f)) {
        anim_id = 3;
    } else {
        anim_id = 4;
    }
    state->anim_id = anim_id;
    EgField_UpdateEntityAnim(actor, (s32)state->anim_id, 1);
}

s32 EgAi_UpdateSlotEntryCount(s32 item_id, s32 value, s32 mode) {
    s32 slot_idx;
    u32 flags;
    u32 count;
    u32 field3_6;
    u32 low_bits;

    slot_idx = PackedLookup_FindValueIndex(item_id % 10, item_id / 1000, (item_id / 10) % 100);
    if (slot_idx == -1) {
        return -1;
    }

    if (mode == 0) {
        u32 masked;

        masked = g_egactor_slot_entries[slot_idx].flags & ~0x780U;
        g_egactor_slot_entries[slot_idx].flags = masked | (((u32)value & 0xFU) << 7);
    } else if (mode == 1) {
        u32 cur_flags;
        u32 next_count;

        cur_flags = g_egactor_slot_entries[slot_idx].flags;
        next_count = (((cur_flags >> 7) & 0xFU) + (u32)value) & 0xFU;
        g_egactor_slot_entries[slot_idx].flags = (cur_flags & ~0x780U) | (next_count << 7);
    }

    flags = g_egactor_slot_entries[slot_idx].flags;
    count = (flags >> 7) & 0xFU;
    if ((s32)count >= 10) {
        flags = (flags & ~0x780U) | 0x480U;
        g_egactor_slot_entries[slot_idx].flags = flags;
        count = (flags >> 7) & 0xFU;
    }

    if ((s32)count > 0) {
        g_egactor_slot_entries[slot_idx].flags = (flags & ~3U) | 1U;
    } else {
        g_egactor_slot_entries[slot_idx].flags = flags & ~3U;
    }

    flags = g_egactor_slot_entries[slot_idx].flags;
    field3_6 = (flags >> 3) & 0xFU;
    low_bits = flags & 3U;
    if (field3_6 != 8U || ((flags >> 11) & 3U) != 0U) {
        g_egactor_slot_entries[slot_idx].flags = (flags & ~0x780U) | (low_bits << 7);
    }

    return (s32)((g_egactor_slot_entries[slot_idx].flags >> 7) & 0xFU);
}

void EgAi_InitEquipItemInstance(EgAiW7Actor *actor) {
    EgAiW7Params *params;
    s32 item_id;
    f32 scale;

    params = actor->params;
    item_id = (s32)params->item_id;
    if (item_id != 2010) {
        if ((item_id / 1000) == 8) {
            EgAiW7InvBlock *blk;

            blk = g_egscript_inventory_blocks[((item_id / 10) * 2) + (item_id % 10)];
            if (blk->unlock_flag == 0) {
                if (EgAi_UpdateSlotEntryCount(item_id, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                params = actor->params;
            }
        }

        item_id = (s32)params->item_id;
        if ((item_id / 1000) < 4) {
            EgAiW7InvBlock *blk;
            u8 variant_kind;

            blk = g_egscript_inventory_blocks[((item_id / 10) * 2) + (item_id % 10)];
            variant_kind = blk->variant_kind;
            if (variant_kind == 1) {
                if (EgAi_UpdateSlotEntryCount(item_id + 10, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                if (EgAi_UpdateSlotEntryCount((s32)actor->params->item_id + 20, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                params = actor->params;
            } else if (variant_kind == 2) {
                if (EgAi_UpdateSlotEntryCount(item_id - 10, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                if (EgAi_UpdateSlotEntryCount((s32)actor->params->item_id + 10, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                params = actor->params;
            } else if (variant_kind == 3) {
                if (EgAi_UpdateSlotEntryCount(item_id - 20, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                if (EgAi_UpdateSlotEntryCount((s32)actor->params->item_id - 10, 0, 2) != 0) {
                    actor->params = NULL;
                    return;
                }
                params = actor->params;
            }
        }
        item_id = (s32)params->item_id;
    }

    scale = 0.0f;
    if (item_id < 8000 && (((item_id / 1000) & 1) == 0)) {
        scale = g_egai_w7_equip_default_scale;
    }

    actor->equip_scale = scale;
    actor->active_1a0 = 1;
    actor->bounce_1a3 = 0;
    actor->u_1a4.slot_flag_1a4 = 0;
    actor->val_1a8 = 0;
    actor->state_byte_1a2 = 0;
}

void EgAi_LoadAndInitStageTables(void) {
    u8 *stage_buf;
    u8 *cursor;
    u32 count0;
    u32 anim_count;
    u8 *anim_base;
    u32 blob_words;
    u8 *item_blob;
    u32 inv_count;
    u8 *inv_base;
    u32 table_a_words;
    u32 table_b_words;
    s32 i;
    s32 slot_idx;

    stage_buf = g_egai_w7_stage_data_buf_ptr;
    EgUtil_StartCdRead(0, stage_buf, 0, 0x1D0);
    EgUtil_PollCdStream(1);

    g_egfield_w7_equip_mesh_table_ptr = stage_buf;
    cursor = stage_buf + 0x2A900;
    count0 = egai_w7_read_u32(cursor);
    g_egactor_group_table = cursor + 0x60;
    cursor += (count0 << 2) + 0x10;

    anim_count = egai_w7_read_u32(cursor);
    anim_base = cursor + 0x10;
    for (i = 0x7F; i >= 0; i--) {
        g_eganim_slot_list[i] = 0;
    }

    cursor = anim_base;
    if (anim_count != 0) {
        u32 idx;

        for (idx = 0; idx < anim_count; idx++) {
            s16 slot_id;

            slot_id = egai_w7_read_s16(cursor);
            g_eganim_slot_list[slot_id] = (u32)(uintptr_t)cursor;
            cursor += 0x150;
        }
    }

    blob_words = egai_w7_read_u32(cursor);
    item_blob = cursor + 0x10;
    g_egai_w7_stage_item_blob_ptr = item_blob;
    cursor += (blob_words << 2) + 0x10;

    inv_count = egai_w7_read_u32(cursor);
    inv_base = cursor + 0x10;
    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        for (i = 0x383; i >= 0; i--) {
            g_egscript_inventory_blocks[(i * 2) + slot_idx] = NULL;
        }
    }

    cursor = inv_base;
    if (inv_count != 0) {
        u32 idx;

        for (idx = 0; idx < inv_count; idx++) {
            EgAiW7InvBlock *blk;
            s32 linear;
            s32 slot_group;

            blk = egai_w7_to_inv_block(cursor);
            linear = ((s32)blk->cat_a * 100) + (s32)blk->cat_b;
            slot_group = (s32)blk->slot_group;
            if (PackedLookup_FindValueIndex(slot_group, linear / 100, linear % 100) != -1) {
                g_egscript_inventory_blocks[(linear * 2) + slot_group] = blk;
                blk->ptr_a_addr = (u32)(uintptr_t)(item_blob + blk->offset_a);
                blk->ptr_b_addr = (u32)(uintptr_t)(item_blob + blk->offset_b);
            }
            cursor += 0x60;
        }
    }

    table_a_words = egai_w7_read_u32(cursor);
    g_egai_w7_stage_table_a_ptr = cursor + 0x10;
    cursor += (table_a_words << 2) + 0x10;

    table_b_words = egai_w7_read_u32(cursor);
    g_egai_w7_stage_table_b_ptr = cursor + 0x10;
    cursor += (table_b_words << 2) + 0x10;

    g_eganim_id_map_table = cursor;
    cursor += 0x4980;
    EgField_UploadTexClut(egai_w7_to_tex_header(cursor));
    g_eganim_w6_grid_sprite_bank = cursor + 0x20;
}
