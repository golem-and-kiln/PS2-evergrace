#ifndef EG_WORLD_LERP_CREATE_TASK_H
#define EG_WORLD_LERP_CREATE_TASK_H

#include "common.h"
#include "world/task_state_create.h"

typedef struct EgWorldW6MenuSpriteBody {
    void *callback;
    u8 type_id;
    u8 reserved_05[3];
    u32 reserved_08[2];
    u64 header_desc;
    s32 uv_params[5];
    s32 pos_x;
    s32 pos_y;
    s32 alpha;
    u32 tint_rgb;
    u32 layer_flags;
} EgWorldW6MenuSpriteBody;

typedef struct EgWorldW6MenuBoxBody {
    void *callback;
    u8 type_id;
    u8 reserved_05[3];
    u32 reserved_08[2];
    s32 param_a;
    s32 param_b;
    s32 param_c;
    s32 param_e;
    s32 param_d;
    s32 param_f;
    s32 param_g;
} EgWorldW6MenuBoxBody;

typedef struct EgWorldW6Quad16 {
    u64 lo;
    u64 hi;
} EgWorldW6Quad16;

typedef struct EgWorldW6Mesh32 {
    u64 words[4];
} EgWorldW6Mesh32;

typedef struct EgWorldW6ParticleQuadTask {
    void *callback;
    u8 type_id;
    u8 reserved_05[3];
    u32 reserved_08[2];
    EgWorldVec3 pos_a;
    EgWorldVec3 pos_b;
    EgWorldVec3 local_vec;
    EgWorldW6Quad16 tex_pair;
    EgWorldW6Mesh32 mesh_desc;
    f32 scale;
    u32 zero_flag;
    s32 slot_param;
} EgWorldW6ParticleQuadTask;

typedef struct EgWorldW6SoundOwner {
    u8 reserved_00[0x180];
    s32 has_sound;
    s32 sound_handle;
} EgWorldW6SoundOwner;

typedef struct EgWorldW6McSlotTask {
    u8 status;
    u8 reserved_01[7];
    u8 sub_status;
    u8 reserved_09[5];
    u8 retry_count;
    u8 step_state;
} EgWorldW6McSlotTask;

typedef struct EgWorldW6SaveChunkItem {
    u16 item_flags;
    s8 equipped_flag;
    s8 reserved_03;
    u32 extra_word;
} EgWorldW6SaveChunkItem;

STATIC_ASSERT(sizeof(EgWorldW6Quad16) == 16, "EgWorldW6Quad16 must be 16 bytes");
STATIC_ASSERT(sizeof(EgWorldW6Mesh32) == 32, "EgWorldW6Mesh32 must be 32 bytes");
STATIC_ASSERT(sizeof(EgWorldW6SaveChunkItem) == 8, "EgWorldW6SaveChunkItem must be 8 bytes");

typedef struct EgWorldW6PromptDesc {
    u64 qword;
} EgWorldW6PromptDesc;

typedef struct EgWorldW6PromptUv {
    s32 values[5];
} EgWorldW6PromptUv;

extern s32 g_egworld_w6_sound_mode_flag;
extern s32 g_egworld_w6_active_bgm_id;
extern s32 g_egworld_w6_pending_voice_id;
extern s32 g_egworld_w6_bgm_active_flag;
extern s32 g_egworld_w6_sound_slot_backup;
extern s32 g_egworld_w6_sound_aux_flag;

extern f32 g_egworld_w6_lerp_angle_half_pos;
extern f32 g_egworld_w6_lerp_angle_half_neg;
extern f32 g_egworld_w6_lerp_angle_full_sub;
extern f32 g_egworld_w6_lerp_angle_full_add;
extern f32 g_egworld_w6_clamp_angle_half_pos;
extern f32 g_egworld_w6_clamp_angle_half_neg;
extern f32 g_egworld_w6_clamp_angle_full_sub;
extern f32 g_egworld_w6_clamp_angle_full_add;

extern EgWorldW6PromptDesc g_egworld_w6_prompt_desc_base;
extern EgWorldW6PromptDesc g_egworld_w6_prompt_desc_sub;
extern EgWorldW6PromptUv g_egworld_w6_prompt_uv_left_a;
extern EgWorldW6PromptUv g_egworld_w6_prompt_uv_left_b;
extern EgWorldW6PromptUv g_egworld_w6_prompt_uv_right_a;
extern EgWorldW6PromptUv g_egworld_w6_prompt_uv_right_b;

extern void *PoolAlpha_AllocSlot(void);
extern void EgWorld_UpdateParticleQuadTask(EgWorldW6ParticleQuadTask *task);
extern void EgWorld_AudioResetAux(s32 bgm_id);
extern void EgWorld_StopAllMcAudio(s32 voice_id);
extern void EgWorld_FreeVoiceHandle(s32 sound_handle);
extern void EgWorld_StopActiveBgm(void);
extern void EgWorld_ClearSoundChannels(void);
extern void EgWorld_PlaySfx(s32 category, s32 sfx_id, s32 volume);
extern void EgUtil_SetChannelMode(s32 ch, s32 mode, s32 arg);
extern s32 EgWorld_McGetCommandResult(void);
extern s32 EgUtil_QueueCardProbe(s32 slot_index, s32 mode);
extern void EgWorld_SpawnTextStrip(
    const EgWorldW6PromptDesc *desc,
    const EgWorldW6PromptUv *uv,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 tint,
    s32 layer);

EgWorldMenuSpriteTask *EgWorld_CreateMenuSpriteTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags);
void *EgWorld_CreateMenuBoxTask(
    s32 param_a,
    s32 param_b,
    s32 param_c,
    s32 param_d,
    s32 param_e,
    s32 param_f,
    s32 param_g);
void *EgWorld_CreateParticleQuadTask(
    s32 slot_param,
    const EgWorldW6Quad16 *tex_pair,
    const EgWorldW6Mesh32 *mesh_desc,
    const EgWorldVec3 *pos_a,
    const EgWorldVec3 *pos_b,
    f32 scale);
void EgWorld_SetSoundModeFlag(s32 mode);
void EgWorld_StartStageBgm(s32 bgm_id);
void EgWorld_StopPendingVoice(void);
void EgWorld_ReleaseEntitySound(EgWorldW6SoundOwner *owner);
void EgWorld_ClearActiveBgmState(void);
void EgWorld_ResetAllSoundState(void);
void EgWorld_TriggerDefaultUiSfx(void);
void EgWorld_PlayUiSfxId(u32 sfx_id);
void EgWorld_ResetChannelZero(void);
void EgWorld_StepMcSlotDelete(EgWorldW6McSlotTask *task, u8 slot_index);
void EgWorld_SnapshotSaveState(EgWorldSaveBuffer *save_buffer);
void EgWorld_SpawnSavePromptSprites(s32 show_left, s32 show_right);
s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step);
s32 EgWorld_LerpStepFloatClamped(f32 *value, f32 target, f32 ratio, f32 min_step, f32 max_step);
s32 EgWorld_LerpStepWrappedAngle(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step);
s32 EgWorld_LerpStepWrappedAngleClamped(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step, f32 max_step);

#endif /* EG_WORLD_LERP_CREATE_TASK_H */
