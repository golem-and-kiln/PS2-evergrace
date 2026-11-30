#include "common.h"
#include "world/clone_voice_bank.h"

s32 EgWorld_CloneVoiceBankSlot(s32 stream_param_a, s32 stream_param_b, s32 src_slot) {
    s32 slot_index;
    const EgWorldVoiceBankSlot *src_entry;
    EgWorldVoiceBankSlot *dst_entry;
    s32 stream_handle;

    if ((u32)src_slot >= 17U) {
        return -1;
    }

    src_entry = &g_egworld_voice_bank_slots[src_slot];
    for (slot_index = 0; slot_index < 2; slot_index++) {
        if (g_egworld_voice_bank_slots[slot_index].active == 0) {
            break;
        }
    }

    dst_entry = &g_egworld_voice_bank_slots[slot_index];
    dst_entry->bank_param_a = src_entry->bank_param_a;
    dst_entry->bank_table_addr = src_entry->bank_table_addr;
    dst_entry->bank_id = src_entry->bank_id;

    stream_handle = EgWorld_StartVoiceStream(slot_index, src_entry->bank_id, stream_param_a, stream_param_b);
    dst_entry->volume = 0x7F;
    dst_entry->voice_handle = (s16)stream_handle;
    dst_entry->active = 1;
    FlushCache(0);

    return slot_index;
}

f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step) {
    f32 wrapped_target = EgWorld_WrapAngle(target_angle);
    f32 wrapped_current = EgWorld_WrapAngle(*angle_out);
    f32 delta = wrapped_target - wrapped_current;
    s32 needs_wrap = (delta > 0.0f) ? (g_egworld_angle_half_pos < delta)
                                    : (g_egworld_angle_half_neg < -delta);

    if (needs_wrap) {
        if (wrapped_current < wrapped_target) {
            wrapped_target -= g_egworld_angle_full_sub;
        } else {
            wrapped_target += g_egworld_angle_full_add;
        }
    }

    *angle_out = wrapped_current;
    return EgWorld_StepAngleTowards(angle_out, wrapped_target, step);
}

EgWorldMenuArrowTask *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right) {
    EgWorldMenuArrowTask *task = EgWorld_AllocMenuTask();

    if (task == NULL) {
        return NULL;
    }

    task->state = 0;

    if (show_left != 0) {
        task->left_primary = EgWorld_CreateMenuSpriteTask(
            &g_egworld_left_arrow_presets[0].header_desc,
            g_egworld_left_arrow_presets[0].uv_params,
            0x17C0,
            0x1900,
            0x7F,
            0x808080U,
            0xF44400U);
        task->left_secondary = EgWorld_CreateMenuSpriteTask(
            &g_egworld_left_arrow_presets[1].header_desc,
            g_egworld_left_arrow_presets[1].uv_params,
            0x1960,
            0x1920,
            0x7F,
            0x808080U,
            0xF44400U);
    } else {
        task->left_primary = NULL;
        task->left_secondary = NULL;
    }

    if (show_right != 0) {
        task->right_primary = EgWorld_CreateMenuSpriteTask(
            &g_egworld_right_arrow_presets[0].header_desc,
            g_egworld_right_arrow_presets[0].uv_params,
            0x1E00,
            0x1900,
            0x7F,
            0x808080U,
            0xF44400U);
        task->right_secondary = EgWorld_CreateMenuSpriteTask(
            &g_egworld_right_arrow_presets[3].header_desc,
            g_egworld_right_arrow_presets[3].uv_params,
            0x1FA0,
            0x1920,
            0x7F,
            0x808080U,
            0xF44400U);
    } else {
        task->right_primary = NULL;
        task->right_secondary = NULL;
    }

    task->cursor_active = 0;
    task->callback = EgWorld_UpdateMenuArrowsTask;
    return task;
}
