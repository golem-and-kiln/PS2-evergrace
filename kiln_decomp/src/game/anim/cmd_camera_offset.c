#include "common.h"
#include "anim/cmd_camera_offset.h"

void EgAnim_SetFrameLimit(s32 frame_limit) {
    if (frame_limit == -1) {
        frame_limit = 0x90;
    }
    g_eganim_frame_limit = frame_limit;
}

u32 EgAnim_LookupMappingId(const u16 *target_key, s32 slot_index) {
    u16 target_value = *target_key;
    const EgAnimIdMapping *mapping_table = g_eganim_id_map_table;
    s32 i;

    for (i = 0; i < 0xC40; i++) {
        if (mapping_table[i].keys[slot_index] == target_value) {
            return mapping_table[i].result_id;
        }
    }
    return 0;
}

void EgAnim_ApplyDefaultOverlayStyle(void) {
    u32 updated_flags = g_egcore_party_status.flags;

    updated_flags |= 0x0EU;
    updated_flags &= ~0x30U;
    updated_flags |= 0x50U;
    g_egcore_party_status.flags = (u8)updated_flags;
    g_egcore_party_status.channel_b = 0xFFU;
    g_egcore_party_status.channel_g = 0xC8U;
    g_egcore_party_status.channel_r = 0xFFU;
}

s32 EgAnim_CmdClearPauseFlag(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    g_eganim_script_paused = 0;
    command->active = 0;
    return 0;
}

s32 EgAnim_CmdSetPlayModeTwo(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    command->active = 0;
    g_eganim_play_mode = 2;
    return 0;
}

s32 EgAnim_CmdStoreByteParam(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    g_egscript_gs_upload_state = command->args[0].as_u8;
    command->active = 0;
    return 0;
}

s32 EgAnim_CmdTestEventMask(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    u32 mask = command->args[0].as_u32;
    u32 event_flags = g_eganim_event_mask;

    (void)channel;
    command->active = 0;
    return (event_flags & mask) != 0;
}

s32 EgAnim_CmdResetCameraOffset(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    g_egfield_stage_work_b.enabled = 0;
    command->active = 0;
    g_egfield_stage_work_b.secondary_value = 0.0f;
    g_egfield_stage_work_b.primary_value = 0.0f;
    return 0;
}

s32 EgAnim_CmdSetCameraOffset(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    (void)channel;
    command->active = 0;
    g_egfield_stage_work_b.primary_value = command->args[0].as_f32;
    g_egfield_stage_work_b.secondary_value = command->args[1].as_f32;
    return 0;
}

s32 EgAnim_CmdSetChannelFloatFromInt(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 slot_index = command->args[1].as_s32;
    f32 converted_value = (f32)command->args[0].as_s32;

    command->active = 0;
    channel->float_slots[slot_index] = converted_value;
    return 0;
}

s32 EgAnim_CmdSwapSharedFloat(EgAnimMotionChannel *channel, EgAnimScriptCommand *command) {
    s32 slot_index = command->args[1].as_s32;
    f32 previous_scalar = g_eganim_shared_scalar;

    command->active = 0;
    channel->float_slots[slot_index] = previous_scalar;
    g_eganim_shared_scalar = command->args[0].as_f32;
    return 0;
}

void EgAnim_BindCommandWaitStep(EgAnimMotionTask *task) {
    if (task->payload.command->active != 0) {
        task->step_fn = EgAnim_UpdateCommandWaitFade;
    }
}

void EgAnim_ClearStepIfChildFinished(EgAnimMotionTask *task) {
    if (task->payload.linked_task->step_fn == EgWorld_FinishWindowTaskB) {
        task->step_fn = NULL;
    }
}
