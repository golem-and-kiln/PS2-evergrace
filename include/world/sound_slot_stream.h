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
    s16 field_0c;
    u8 field_0e;
    u8 field_0f;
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

static inline const u32 *eg_w15_byte_offset_u32(const u8 *base, u32 offset) {
    return (const u32 *)(const void *)(base + offset);
}

static inline u32 *eg_w15_void_to_u32(void *ptr) {
    return (u32 *)ptr;
}

extern EgWorldW15SoundBank g_egworld_sound_banks[17];
extern EgWorldW15ChannelSlot g_egworld_channel_slots[64];
extern void *g_egworld_save_chunk_a_target;
extern s32 g_egequip_alert_entry_count;
extern u32 g_egworld_w15_script_flag_block[8];

extern void func_001020E0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void EgWorld_StartFadeOut(EgWorldW15FadeTask *task);
extern void EgWorld_FinishParentFadeTask(EgWorldW15ParentTask *task);
extern void EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern void EgWorld_AdvanceChannelFlag(u32 channel_index);
extern s32 EgWorld_IsChannelFlagSet(u32 channel_index);
extern void EgWorld_RestoreSoundBankFadeStates(void);
extern void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count);
extern s32 func_001B6698(s32 mode, s32 cmd, ...);
extern void EgUtil_PauseSoundSlots(void);
extern void EgUtil_ResumeSoundSlots(void);
extern s32 EgUtil_SetAuxSoundSlotParam(s32 aux_slot, s32 param);
extern s32 EgUtil_SendVoiceCmd(s32 cmd, s32 ch, s32 val);
extern s32 EgUtil_AllocSoundStreamSlot(
    s32 channel_flags,
    s16 param_08,
    s16 param_0a,
    s16 param_0c,
    s16 param_10,
    s16 param_14,
    s16 param_16);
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
    s32 param_08,
    s32 param_0a,
    s32 param_0c,
    s32 param_10,
    s32 param_14,
    s32 param_16);
s32 EgWorld_FreeSoundStreamSlot(s32 stream_idx);
void EgWorld_SendSoundStreamSlot(s32 stream_idx);
void EgWorld_ResumeSoundSlots(void);
void EgWorld_PauseSoundSlots(void);
void EgWorld_ApplyAutoLoadChunks(const u8 *save_buffer);

#endif /* EG_WORLD_SOUND_SLOT_STREAM_H */
