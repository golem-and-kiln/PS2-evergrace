#ifndef EG_WORLD_SOUND_SLOT_STREAM_H
#define EG_WORLD_SOUND_SLOT_STREAM_H

#include "common.h"

typedef struct EgWorldW15TaskHeader {
    void *callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07;
    u8 reserved_08[8];
} EgWorldW15TaskHeader;

typedef struct EgWorldW15FadeTask EgWorldW15FadeTask;
typedef void (*EgWorldW15FadeCallback)(EgWorldW15FadeTask *task);

struct EgWorldW15FadeTask {
    EgWorldW15FadeCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07;
    u8 reserved_08[8];
    s32 color[8];
    u8 reserved_30[0x10];
    s32 state;
};

typedef struct EgWorldW15ParentTask EgWorldW15ParentTask;
typedef void (*EgWorldW15ParentCallback)(EgWorldW15ParentTask *task);

struct EgWorldW15ParentTask {
    EgWorldW15ParentCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07;
    u8 reserved_08[8];
    EgWorldW15FadeTask *child;
    EgWorldW15TaskHeader *secondary_child;
    s8 ready_flag;
    u8 reserved_19[3];
};

typedef struct EgWorldW15SoundBank {
    s32 entry_count;
    void *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 fade_state_0c;
    u8 pad_0e;
    u8 pad_0f;
} EgWorldW15SoundBank;

typedef struct EgWorldW15ChannelSlot {
    f32 pos[4];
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
} EgWorldW15ChannelSlot;

typedef struct EgWorldSaveBuffer {
    u8 pad_000[0x240];
    u32 chunk_a[0x400];
    u8 pad_1240[0xE0];
    u32 script_flags[8];
} EgWorldSaveBuffer;

STATIC_ASSERT(offsetof(EgWorldSaveBuffer, chunk_a) == 0x240, "EgWorldSaveBuffer chunk_a offset");
STATIC_ASSERT(offsetof(EgWorldSaveBuffer, script_flags) == 0x1320, "EgWorldSaveBuffer script_flags offset");

extern EgWorldW15SoundBank g_egworld_sound_banks[17];
extern EgWorldW15ChannelSlot g_egworld_channel_slots[64];
extern void *g_egworld_save_chunk_a_target;
extern s32 g_egequip_alert_entry_count;
extern u32 g_egworld_w15_script_flag_block[8];

extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void EgWorld_StartFadeOut(EgWorldW15FadeTask *task);
extern void EgWorld_FinishParentFadeTask(EgWorldW15ParentTask *task);
extern void EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern void EgWorld_AdvanceChannelFlag(u32 channel_index);
extern s32 EgWorld_IsChannelFlagSet(u32 channel_index);
extern void EgWorld_RestoreSoundBankFadeStates(void);
extern void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern void EgUtil_PauseSoundSlots(void);
extern void EgUtil_ResumeSoundSlots(void);
extern s32 EgUtil_SetAuxSoundSlotParam(s32 aux_slot, s32 param);
extern s32 EgUtil_SendVoiceCmd(s32 cmd, s32 ch, s32 val);
extern s32 EgUtil_AllocSoundStreamSlot(
    s32 channel_flags,
    s16 vol_left,
    s16 vol_right,
    s16 rate_mode,
    s16 loop_mode,
    s16 bank_left,
    s16 bank_right);
extern s32 EgUtil_FreeSoundStreamSlot(s32 stream_idx);
extern void EgUtil_SendSoundStreamSlot(s32 stream_idx);

void EgWorld_NoopStubA(void);
void EgWorld_SetGsTestRgbOnly(void);
void EgWorld_SetGsTestAlphaEqual(void);
void EgWorld_ParentTaskNextStep(EgWorldW15ParentTask *task);
void EgWorld_NoopStubB(void);
void EgWorld_RestoreBanksAndStopSoundHandle(s32 *handle);
void EgWorld_AdvanceAllActiveChannelFlags(void);
void EgWorld_ClearEquipAlertCount(void);
void EgWorld_SetChannelSlotVolume(u32 channel_index, s32 volume);
void EgWorld_SetChannelSlotPitch(u32 channel_index, s32 pitch);
s32 EgWorld_SendSdStreamCmd(s32 param_a, s32 param_b);
void EgWorld_SetSoundBankAuxParam(s32 bank_index, s32 param);
s32 EgWorld_AllocSoundStreamSlot(
    s32 channel_flags,
    s32 vol_left,
    s32 vol_right,
    s32 rate_mode,
    s32 loop_mode,
    s32 bank_left,
    s32 bank_right);
s32 EgWorld_FreeSoundStreamSlot(s32 stream_idx);
void EgWorld_SendSoundStreamSlot(s32 stream_idx);
void EgWorld_ResumeSoundSlots(void);
void EgWorld_PauseSoundSlots(void);
void EgWorld_ApplyAutoLoadChunks(const u8 *save_buffer);

#endif /* EG_WORLD_SOUND_SLOT_STREAM_H */
