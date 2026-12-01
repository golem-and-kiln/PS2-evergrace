#include "common.h"
#include "anim/cmd_hud_layout.h"

static void EgAnim_StorePadFloat(u8 *target_bytes, f32 scalar_value) {
    EgAnimFloatBytes converter;

    converter.value = scalar_value;
    target_bytes[0] = converter.bytes[0];
    target_bytes[1] = converter.bytes[1];
    target_bytes[2] = converter.bytes[2];
    target_bytes[3] = converter.bytes[3];
}

void EgAnim_LayoutHudMenuGrid(void) {
    EgAnimHudMenuLayout *layout = g_eganim_hud_menu_layout;
    s32 i;

    layout->cursor_state = 0;
    for (i = 0; i < 12; i++) {
        s32 col = i % 2;
        s32 row = i / 2;
        f32 base_x = (f32)col * 280.0f + 80.0f;
        f32 shifted_x = base_x;
        f32 base_y = (f32)row * 24.0f + 48.0f;

        layout->x_coords[i].base_x = base_x;
        if (i != (s32)layout->selected_slot) {
            shifted_x += 24.0f;
        } else {
            shifted_x += 2.0f;
        }
        layout->x_coords[i].shifted_x = shifted_x;
        layout->y_coords[i].base_y = base_y;
        layout->y_coords[i].highlight_y = base_y + 1.0f;
    }
}

s32 EgAnim_CmdLoadPrimaryVec3(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 slot_zero = command->args[0].as_s32;
    s32 slot_one = command->args[1].as_s32;
    s32 slot_two = command->args[2].as_s32;

    channel->float_slots[slot_zero] = g_egfield_env_matrices.primary_vec[0];
    channel->float_slots[slot_one] = g_egfield_env_matrices.primary_vec[1];
    command->active = 0;
    channel->float_slots[slot_two] = g_egfield_env_matrices.primary_vec[2];
    return 0;
}

s32 EgAnim_CmdLoadSecondaryVec3(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 slot_zero = command->args[0].as_s32;
    s32 slot_one = command->args[1].as_s32;
    s32 slot_two = command->args[2].as_s32;

    channel->float_slots[slot_zero] = g_egfield_env_matrices.secondary_vec[0];
    channel->float_slots[slot_one] = g_egfield_env_matrices.secondary_vec[1];
    command->active = 0;
    channel->float_slots[slot_two] = g_egfield_env_matrices.secondary_vec[2];
    return 0;
}

s32 EgAnim_CmdCheckStreamStatus(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 mode = command->args[0].as_s32;

    (void)channel;
    if (mode == 0) {
        if ((g_eganim_stream_monitor.flags & 0x4U) != 0U) {
            command->active = 0;
        }
    } else if (mode == 1) {
        if (g_eganim_stream_monitor.pending_count == 0 &&
            g_eganim_stream_monitor.active_track == 0) {
            command->active = 0;
        }
    }
    return (s32)g_eganim_stream_monitor.status_code;
}

void EgAnim_DismissHudWidget(EgAnimHudWidget *widget) {
    EgAnimHudWidget *panel = widget->view.handle.panel;

    if (panel->view.group.child_list[0] != NULL) {
        panel->view.group.child_list[0]->stop_flag = 1;
    }
    if (panel->view.group.child_list[1] != NULL) {
        panel->view.group.child_list[1]->stop_flag = 1;
    }
    if (panel->view.group.child_list[2] != NULL) {
        panel->view.group.child_list[2]->stop_flag = 1;
    }
    if (widget->view.handle.panel != NULL) {
        widget->view.handle.panel->stop_flag = 1;
    }
    widget->view.handle.dismissed = 1;
    widget->step_fn = NULL;
}

s32 EgAnim_CmdQueryOverlayBankSlot(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 slot_mode = command->args[0].as_s32;
    s32 bank_index;
    s32 slot_index;

    (void)channel;
    if (slot_mode == -1) {
        bank_index = (s32)(g_egcore_party_status.flags & 1U);
    } else {
        bank_index = slot_mode;
    }
    command->active = 0;
    slot_index = command->args[1].as_s32;
    if (slot_mode == -1 && slot_index == -1) {
        return (s32)(g_egcore_party_status.flags & 1U);
    }
    return (s32)g_eganim_overlay_bank_slots[bank_index][slot_index];
}

s32 EgAnim_CmdConfigureCameraPresetA(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    g_eganim_camera_rig_tail.eye_vec[0] = command->args[0].as_f32;
    g_eganim_camera_rig_tail.eye_vec[1] = command->args[1].as_f32;
    g_eganim_camera_rig_tail.eye_vec[2] = command->args[2].as_f32;
    g_eganim_camera_rig_tail.look_vec[0] = command->args[3].as_f32;
    g_eganim_camera_rig_tail.look_vec[1] = command->args[4].as_f32;
    g_eganim_camera_rig_tail.look_vec[2] = command->args[5].as_f32;
    EgAnim_StorePadFloat(&g_egfield_stage_work_b.pad_01[0x17], command->args[6].as_f32);
    EgAnim_StorePadFloat(&g_egfield_stage_work_b.pad_01[0x1B], command->args[7].as_f32);
    g_egfield_stage_work_b.middle_pair[0] = command->args[8].as_f32;
    g_egfield_stage_work_b.middle_pair[1] = command->args[9].as_f32;
    g_egfield_stage_work_b.pad_01[0] = 1;
    g_egfield_stage_work_b.enabled = command->args[10].as_u8;
    g_egfield_stage_work_b.pad_01[1] = 0;
    command->active = 0;
    return 0;
}

s32 EgAnim_CmdConfigureCameraPresetB(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    g_eganim_camera_rig_tail.eye_vec[0] = command->args[0].as_f32;
    g_eganim_camera_rig_tail.eye_vec[1] = command->args[1].as_f32;
    g_eganim_camera_rig_tail.target_vec[0] = 0.0f;
    g_eganim_camera_rig_tail.eye_vec[2] = command->args[2].as_f32;
    g_eganim_camera_rig_tail.target_vec[1] = 0.0f;
    g_eganim_camera_rig_tail.target_vec[2] = 0.0f;
    EgAnim_StorePadFloat(&g_egfield_stage_work_b.pad_01[0x13], command->args[3].as_f32);
    g_eganim_camera_rig_tail.look_vec[0] = command->args[4].as_f32;
    g_eganim_camera_rig_tail.look_vec[1] = command->args[5].as_f32;
    g_eganim_camera_rig_tail.look_vec[2] = command->args[6].as_f32;
    EgAnim_StorePadFloat(&g_egfield_stage_work_b.pad_01[0x17], command->args[7].as_f32);
    EgAnim_StorePadFloat(&g_egfield_stage_work_b.pad_01[0x1B], command->args[8].as_f32);
    g_egfield_stage_work_b.middle_pair[0] = command->args[9].as_f32;
    g_egfield_stage_work_b.middle_pair[1] = command->args[10].as_f32;
    g_egfield_stage_work_b.pad_01[0] = 3;
    g_egfield_stage_work_b.enabled = command->args[11].as_u8;
    g_egfield_stage_work_b.pad_01[1] = 0;
    command->active = 0;
    return 0;
}

s32 EgAnim_CmdSetSceneArea(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 area_arg;
    s32 slot_arg = command->args[1].as_s32;

    (void)channel;
    if (slot_arg == 2) {
        g_egequip_reward_table = 0x23;
        g_egcombat_prev_menu_state = (s32)g_egcore_hud_overlay.area_id;
        g_egequip_locked_target_id = (s32)g_egcore_hud_overlay.sub_area_id;
        g_eganim_scene_slot = -1;
        command->active = 0;
        return 0;
    }
    area_arg = command->args[0].as_s32;
    if (area_arg != -1) {
        g_egcombat_prev_menu_state = area_arg;
    } else {
        g_egcombat_prev_menu_state = g_eganim_default_area;
    }
    if (slot_arg != -1) {
        g_eganim_scene_slot = slot_arg;
    } else if ((s32)(g_egcore_party_status.flags & 1U) != slot_arg) {
        g_eganim_scene_slot = slot_arg;
    }
    command->active = 0;
    return 0;
}

void EgAnim_UpdateHudWidgetLayout(EgAnimHudWidget *widget) {
    if (widget->closing != 0) {
        widget->step_fn = NULL;
        if (widget->view.group.child_list[0] != NULL) {
            widget->view.group.child_list[0]->stop_flag = 1;
        }
        if (widget->view.group.child_list[1] != NULL) {
            widget->view.group.child_list[1]->stop_flag = 1;
        }
        if (widget->view.group.child_list[2] != NULL) {
            widget->view.group.child_list[2]->stop_flag = 1;
        }
        if (widget->view.group.child_list[3] != NULL) {
            widget->view.group.child_list[3]->stop_flag = 1;
        }
        widget->stop_flag = 1;
        return;
    }

    {
        s32 base_coord = widget->view.metrics.scroll_x;
        s32 shifted_coord = base_coord - 2;
        EgAnimHudWidget *child_two;
        EgAnimHudWidget *child_three;

        widget->view.group.child_list[0]->view.metrics.pos_x = shifted_coord;
        widget->view.group.child_list[0]->view.metrics.target_x = shifted_coord;
        if (widget->view.group.child_list[1] != NULL) {
            widget->view.group.child_list[1]->view.metrics.scroll_x =
                (s32)((u32)base_coord << 4);
        }
        widget->view.group.child_list[2]->view.metrics.scroll_x =
            (s32)((u32)shifted_coord << 4);
        widget->view.group.child_list[3]->view.metrics.scroll_x =
            (s32)((u32)(base_coord + 0x34) << 4);

        child_two = widget->view.group.child_list[2];
        child_three = widget->view.group.child_list[3];
        if (widget->show_children != 0) {
            child_two->visible_flag = 1;
            child_three->visible_flag = 1;
        } else {
            child_two->visible_flag = 0;
            child_three->visible_flag = 0;
        }
    }
}

s32 EgAnim_CmdSpawnEffectInstance(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 free_index;
    EgAnimSpawnSlot *slot;
    EgAnimEffectInstance *instance;

    (void)channel;
    command->active = 0;
    g_eganim_effect_descriptor.param_f0 = command->args[1].as_f32;
    g_eganim_effect_descriptor.param_f1 = command->args[2].as_f32;
    g_eganim_effect_descriptor.param_i0 = command->args[0].as_s32;
    g_eganim_effect_descriptor.param_i1 = command->args[3].as_s32;
    g_eganim_effect_descriptor.param_f2 = (f32)command->args[4].as_s32;
    g_eganim_effect_descriptor.param_i2 = command->args[5].as_s32;

    for (free_index = 0; free_index < 0x15E; free_index++) {
        if (g_egmenu_task_entities[free_index].in_use == 0) {
            break;
        }
    }
    if (free_index >= 0x15E) {
        return -1;
    }

    slot = &g_egmenu_task_entities[free_index];
    instance = &g_egmenu_tasks[free_index];
    instance->descriptor = &g_eganim_effect_descriptor;
    instance->slot_index = (u16)free_index;
    slot->in_use = 1;
    slot->entry_index = instance->slot_index;
    instance->active = 1;
    instance->elapsed = 0.0f;
    instance->owner_tag = g_egequip_default_state_id;
    instance->dispatch_ptr = g_egmenu_default_task_cb;
    instance->context_ptr = g_egfield_spawn_pos;
    instance->phase = 0;
    instance->state_flag = 0;
    instance->duration = 0.0f;
    return 0;
}
