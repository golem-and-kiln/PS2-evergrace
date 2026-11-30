#include "common.h"
#include "script/slot_state_tag.h"

void EgScript_InitOverlayState(s32 show_alpha) {
    g_egscript_overlay_config.primary_blue = 255.0f;
    g_egscript_overlay_config.primary_red = 255.0f;
    g_egscript_overlay_config.primary_green = 255.0f;
    if (show_alpha != 0) {
        g_egscript_overlay_config.primary_alpha = 128.0f;
    } else {
        g_egscript_overlay_config.primary_alpha = 0.0f;
    }

    g_egscript_overlay_config.secondary_blue = 255.0f;
    g_egscript_overlay_config.secondary_red = 255.0f;
    g_egscript_overlay_config.secondary_green = 255.0f;
    if (show_alpha != 0) {
        g_egscript_overlay_config.secondary_alpha = 0.0f;
    }

    g_egscript_overlay_config.frame_capacity = 0x48ULL;
    g_egscript_overlay_config.is_active = 1U;
    g_egscript_overlay_config.scale_w = 4.0f;
    g_egscript_overlay_config.pos_x = 0.0f;
    g_egscript_overlay_config.pos_y = 0.0f;
    g_egscript_overlay_config.pos_z = 0.0f;
}

s32 EgScript_AllocSlotTag(s32 tag) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if (g_egscript_slot_tags[i] == -1) {
            g_egscript_slot_tags[i] = (s8)tag;
            return i;
        }
    }
    return 0;
}

void EgScript_ResetCombatEffectSlots(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        g_egscript_combat_effect_slots[i].active = 0U;
    }
}

void EgScript_ResetGsUploadState(void) {
    g_egscript_gs_upload_pending = 0;
    g_egscript_gs_upload_state = 0U;
}

void EgScript_InitRenderBuffers(s32 is_enabled) {
    u32 primary_addr;
    u32 secondary_addr;

    g_egscript_render_buffer_config.active_slot = -1;
    g_egscript_render_buffer_config.is_enabled = (u8)is_enabled;
    if (is_enabled == 0) {
        return;
    }

    g_egscript_primary_heap_cursor = func_001B05D8(g_egscript_primary_heap_cursor, 0x80);
    secondary_addr = func_001B05D8(g_egscript_secondary_heap_cursor, 0x80);
    primary_addr = g_egscript_primary_heap_cursor;

    g_egscript_primary_heap_cursor = primary_addr + 0x200000U;
    g_egscript_render_buffer_config.secondary_buffer_addr = secondary_addr;
    g_egscript_secondary_heap_cursor = secondary_addr + 0x64000U;
    g_egscript_render_buffer_config.primary_buffer_addr = primary_addr;
}

void EgScript_FreeSlotTag(s32 tag) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if (g_egscript_slot_tags[i] == tag) {
            g_egscript_slot_tags[i] = -1;
            func_001B0418(&g_egscript_render_slot_pool[i], 16);
        }
    }
}

void EgScript_ScanMinimumSlot(EgScriptTargetEntity *entity) {
    EgScriptTargetCursor *cursor = &entity->target_cursor;
    s32 current_index;
    s32 next_index;

    cursor->reset_flag = 0U;
    cursor->step_count = 0U;
    current_index = func_0014DD00((s32)(g_egscript_system_control.active_side_flags & 1U), 8);
    if (current_index == -1) {
        return;
    }

    cursor->step_count = 1U;
    for (;;) {
        next_index = func_0014DDA8(
            (s32)(g_egscript_system_control.active_side_flags & 1U),
            8,
            current_index,
            0
        );
        if (next_index >= current_index) {
            break;
        }
        current_index = next_index;
        cursor->current_index = (u8)next_index;
        cursor->step_count++;
    }
}

void EgScript_TriggerSideCompletion(void) {
    u32 initial_side = g_egscript_system_control.active_side_flags & 1U;
    u32 updated_side;

    if (g_egscript_system_control.side_slots[initial_side].status == 99U) {
        return;
    }
    if (g_egscript_party_status.side_lock[initial_side] != 0U) {
        return;
    }

    func_00163620();
    func_0016D210(7, 99, (s32)(g_egscript_system_control.active_side_flags & 1U));
    func_0016D528(1);

    updated_side = g_egscript_system_control.active_side_flags & 1U;
    g_egscript_system_control.side_slots[updated_side].status = 99U;
}

void EgScript_WaitUntilReady(s32 wait_mode) {
    while (func_001B0790(0) == 0) {
        func_001524A0(wait_mode);
    }
}
