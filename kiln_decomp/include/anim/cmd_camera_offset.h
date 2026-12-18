#ifndef EG_ANIM_CMD_CAMERA_OFFSET_H
#define EG_ANIM_CMD_CAMERA_OFFSET_H

#include "common.h"

typedef struct EgAnimIdMapping {
    u16 result_id;
    u16 keys[2];
} EgAnimIdMapping;

typedef struct EgAnimOverlayStyle {
    u8 flags;
    u8 channel_r;
    u8 channel_g;
    u8 channel_b;
} EgAnimOverlayStyle;

typedef union EgAnimCommandArg {
    s32 as_s32;
    u32 as_u32;
    f32 as_f32;
    u8 as_u8;
} EgAnimCommandArg;

typedef struct EgAnimScriptCommand {
    EgAnimCommandArg args[16];
    s32 active;
} EgAnimScriptCommand;

typedef struct EgAnimMotionChannel {
    u8 prefix_bytes[0x60];
    f32 float_slots[16];
} EgAnimMotionChannel;

typedef struct EgAnimCameraOffset {
    u8 enabled;
    u8 pad_01[0x1F];
    f32 primary_value;
    f32 middle_pair[2];
    f32 secondary_value;
} EgAnimCameraOffset;

typedef struct EgAnimMotionTask EgAnimMotionTask;
typedef void (*EgAnimTaskStepFn)(EgAnimMotionTask *task);

typedef union EgAnimTaskPayload {
    EgAnimScriptCommand *command;
    EgAnimMotionTask *linked_task;
} EgAnimTaskPayload;

struct EgAnimMotionTask {
    EgAnimTaskStepFn step_fn;
    u32 reserved_04[3];
    EgAnimTaskPayload payload;
};

extern s32 g_eganim_frame_limit;
extern EgAnimIdMapping *g_eganim_id_map_table;
extern EgAnimOverlayStyle g_egcore_party_status;
extern u8 g_eganim_script_paused;
extern s32 g_eganim_play_mode;
extern u8 g_egscript_gs_upload_state;
extern u16 g_eganim_event_mask;
extern EgAnimCameraOffset g_egfield_stage_work_b;
extern f32 g_eganim_shared_scalar;

extern void EgAnim_UpdateCommandWaitFade(EgAnimMotionTask *task);
extern void EgWorld_FinishWindowTaskB(EgAnimMotionTask *task);

void EgAnim_SetFrameLimit(s32 frame_limit);
u32 EgAnim_LookupMappingId(const u16 *target_key, s32 slot_index);
void EgAnim_ApplyDefaultOverlayStyle(void);
s32 EgAnim_CmdClearPauseFlag(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdSetPlayModeTwo(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdStoreByteParam(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdTestEventMask(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdResetCameraOffset(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdSetCameraOffset(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdSetChannelFloatFromInt(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdSwapSharedFloat(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
void EgAnim_BindCommandWaitStep(EgAnimMotionTask *task);
void EgAnim_ClearStepIfChildFinished(EgAnimMotionTask *task);

#endif /* EG_ANIM_CMD_CAMERA_OFFSET_H */
