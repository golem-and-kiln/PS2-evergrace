#ifndef EG_WORLD_CLONE_VOICE_BANK_H
#define EG_WORLD_CLONE_VOICE_BANK_H

#include "common.h"
#include "world/vec3_towards_remapped.h"

typedef struct EgWorldVoiceBankSlot {
    u32 bank_param_a;
    u32 bank_table_addr;
    s16 bank_id;
    s16 voice_handle;
    u8 reserved_0c[2];
    u8 volume;
    u8 active;
} EgWorldVoiceBankSlot;

typedef struct EgWorldMenuSpritePreset {
    u64 header_desc;
    s32 uv_params[5];
    u32 reserved_1c;
} EgWorldMenuSpritePreset;

typedef struct EgWorldMenuSpriteTask EgWorldMenuSpriteTask;
typedef struct EgWorldMenuArrowTask EgWorldMenuArrowTask;
typedef void (*EgWorldMenuArrowCallback)(EgWorldMenuArrowTask *task);

struct EgWorldMenuArrowTask {
    EgWorldMenuArrowCallback callback;
    u8 state;
    u8 reserved_05[0x0B];
    EgWorldMenuSpriteTask *left_primary;
    EgWorldMenuSpriteTask *left_secondary;
    EgWorldMenuSpriteTask *right_primary;
    EgWorldMenuSpriteTask *right_secondary;
    u8 cursor_active;
};

extern EgWorldVoiceBankSlot g_egworld_voice_bank_slots[17];
extern EgWorldMenuSpritePreset g_egworld_right_arrow_presets[4];
extern EgWorldMenuSpritePreset g_egworld_left_arrow_presets[2];
extern f32 g_egworld_angle_half_pos;
extern f32 g_egworld_angle_half_neg;
extern f32 g_egworld_angle_full_sub;
extern f32 g_egworld_angle_full_add;

extern s32 EgWorld_StartVoiceStream(s32 slot_index, s32 bank_id, s32 stream_param_a, s32 stream_param_b);
extern void FlushCache(s32 mode);
extern f32 EgWorld_WrapAngle(f32 angle);
extern f32 EgWorld_StepAngleTowards(f32 *angle_out, f32 target_angle, f32 step);
extern EgWorldMenuArrowTask *EgWorld_AllocMenuTask(void);
extern EgWorldMenuSpriteTask *EgWorld_CreateMenuSpriteTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags);
extern void EgWorld_UpdateMenuArrowsTask(EgWorldMenuArrowTask *task);

s32 EgWorld_CloneVoiceBankSlot(s32 stream_param_a, s32 stream_param_b, s32 src_slot);
f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
EgWorldMenuArrowTask *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);

#endif /* EG_WORLD_CLONE_VOICE_BANK_H */
