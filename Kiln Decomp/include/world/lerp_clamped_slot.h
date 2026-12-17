#ifndef EG_WORLD_LERP_CLAMPED_SLOT_H
#define EG_WORLD_LERP_CLAMPED_SLOT_H

#include "common.h"

typedef struct EgWorldW14Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW14Vec4;

typedef struct EgWorldW14EnvState {
    u8 reserved_00[0x100];
    u8 flags_100;
    u8 voice_bank_101;
    u8 reserved_102;
    u8 bgm_vol_scale_103;
    u8 reserved_104[0x1C];
} EgWorldW14EnvState;

typedef struct EgWorldW14PartyStatus {
    u8 reserved_00;
    u8 bgm_vol_scale;
    u8 reserved_02[2];
} EgWorldW14PartyStatus;

typedef struct EgWorldW14ChannelSlot {
    EgWorldW14Vec4 pos;
    void *pos_ptr;
    void *bank_ptr;
    s32 max_dist;
    s32 prev_dist;
    f32 phase;
    u32 flags;
    u16 base_pitch;
    s16 timer;
    s8 program;
    s8 note;
    s8 volume;
    s8 mode;
} EgWorldW14ChannelSlot;

STATIC_ASSERT(sizeof(EgWorldW14Vec4) == 0x10, "EgWorldW14Vec4 size");
STATIC_ASSERT(sizeof(EgWorldW14EnvState) == 0x120, "EgWorldW14EnvState size");
STATIC_ASSERT(sizeof(EgWorldW14PartyStatus) == 0x04, "EgWorldW14PartyStatus size");

/* Canonical globals */
extern EgWorldW14EnvState g_egequip_env_state;
extern EgWorldW14PartyStatus g_egcore_party_status;
extern s32 g_egscript_gs_packet_table[16];
extern EgWorldW14ChannelSlot g_egworld_channel_slots[64];
extern s32 g_egworld_w6_pending_voice_id;
extern s32 g_egworld_w6_bgm_active_flag;
extern u8 *g_egstage_w9_sound_bank_a;
extern u8 *g_egstage_w9_sound_bank_b;
extern s32 g_egworld_w6_sound_aux_flag;
extern s32 g_egworld_w6_sound_slot_backup;
extern s32 g_egworld_w6_sound_mode_flag;
extern s32 g_egworld_w6_active_bgm_id;

/* External callees */
extern void EgWorld_RestoreBanksAndStopSoundHandle(s32 *handle);
extern void EgWorld_StartStageBgm(s32 bgm_id);
extern void EgWorld_StopPendingVoice(void);
extern void EgWorld_ReloadSoundHandleBank(s32 *handle_out, const u8 *seq_data, s32 bank_param);
extern s32 EgWorld_TriggerDefaultUiSfx(void);
extern s32 EgWorld_PollAndReleaseActiveVoice(s32 wait_flag);
extern void EgWorld_SetSoundBankAuxParam(s32 bank_idx, s32 param);
extern void EgWorld_SetMainSoundBanksVolume(s32 volume);
extern s32 EgWorld_AllocSoundStreamSlot(s32 voice_id, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
extern void EgWorld_FreeSoundStreamSlot(s32 voice_id);
extern void EgWorld_SendSoundStreamSlot(s32 slot);
extern s32 Math_StepTowardS8(s32 target, s8 *current, s32 step);
extern s32 Math_StepTowardS16(s32 target, s16 *current, s32 step);
extern s32 Math_StepTowardS32(s32 target, s32 *current, s32 step);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_ReleaseSoundVoice(s32 channel);
extern void FlushCache(s32 mode);

static inline s32 eg_w14_step_toward_s8_from_u8(s32 target, u8 *current, s32 step) {
    return Math_StepTowardS8(target, (s8 *)current, step);
}

/* Wave 14 functions */
s32 EgWorld_FadeOutSoundHandleSlot(s32 slot_idx, s32 volume);
s32 EgWorld_StepStageAudioSync(void);
void EgWorld_PlayEnvVoice(s32 voice_id, s32 bank_id);
void EgWorld_ReleaseChannelSlot(s32 channel);
void EgWorld_InitSpuEffects(void);
s32 EgWorld_LerpStepS8(s32 target, s8 *current, s32 ratio, s32 min_step);
s32 EgWorld_LerpStepS8Clamped(s32 target, s8 *current, s32 ratio, s32 min_step, s32 max_step);
s32 EgWorld_LerpStepU8(s32 target, u8 *current, s32 ratio, s32 min_step);
s32 EgWorld_LerpStepU8Clamped(s32 target, u8 *current, s32 ratio, s32 min_step, s32 max_step);
s32 EgWorld_LerpStepS16(s32 target, s16 *current, s32 ratio, s32 min_step);
s32 EgWorld_LerpStepS16Clamped(s32 target, s16 *current, s32 ratio, s32 min_step, s32 max_step);
s32 EgWorld_LerpStepS32(s32 target, s32 *current, s32 ratio, s32 min_step);
s32 EgWorld_LerpStepS32Clamped(s32 target, s32 *current, s32 ratio, s32 min_step, s32 max_step);

#endif /* EG_WORLD_LERP_CLAMPED_SLOT_H */
