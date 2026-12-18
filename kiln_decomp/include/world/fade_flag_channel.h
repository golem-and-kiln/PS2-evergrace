#ifndef EG_WORLD_FADE_FLAG_CHANNEL_H
#define EG_WORLD_FADE_FLAG_CHANNEL_H

#include "common.h"

typedef struct EgWorldPendingEntry {
    u8 kind;
    u8 reserved_01;
    s16 value;
} EgWorldPendingEntry;

typedef struct EgWorldFlagSlot {
    u32 bit_words[12];
} EgWorldFlagSlot;

typedef struct EgWorldFlagContext {
    s32 reserved_00;
    s32 active_slot;
    s32 reserved_08;
    s32 reserved_0c;
    EgWorldFlagSlot slots[8];
} EgWorldFlagContext;

typedef struct EgWorldPoolRecord {
    u8 reserved_00[5];
    u8 active;
    u8 reserved_06[0xFA];
} EgWorldPoolRecord;

typedef struct EgWorldChannelSlot {
    u8 reserved_00[0x14];
    u32 handle;
    u8 reserved_18[0x0C];
    u32 flags;
    u8 reserved_28[0x08];
} EgWorldChannelSlot;

typedef struct EgWorldQueuedItem {
    s16 item_id;
    u16 reserved_02;
} EgWorldQueuedItem;

typedef struct EgWorldColorQuad {
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
} EgWorldColorQuad;

typedef struct EgWorldFadeTask EgWorldFadeTask;
typedef void (*EgWorldFadeCallback)(EgWorldFadeTask *task);

struct EgWorldFadeTask {
    EgWorldFadeCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07;
    u8 reserved_08[8];
    EgWorldColorQuad current_color;
    EgWorldColorQuad target_color;
    u8 reserved_30[0x10];
    s32 state;
};

typedef struct EgWorldParentTask EgWorldParentTask;
typedef void (*EgWorldParentCallback)(EgWorldParentTask *task);

struct EgWorldParentTask {
    EgWorldParentCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07;
    u8 reserved_08[8];
    EgWorldFadeTask *child;
};

typedef struct EgWorldSequenceBody {
    u8 reserved_00[0x0C];
    EgWorldFadeTask *fade_child;
    u8 reserved_10[0x4C];
    u8 completed_flag;
    u8 reserved_5d[3];
} EgWorldSequenceBody;

typedef struct EgWorldSequenceTask EgWorldSequenceTask;
typedef void (*EgWorldSequenceCallback)(EgWorldSequenceTask *task);

struct EgWorldSequenceTask {
    EgWorldSequenceCallback callback;
    u8 reserved_04[12];
    EgWorldSequenceBody body;
};

typedef struct EgWorldPlayerStatus {
    u32 flags;
    u8 reserved_04[0x78];
    u8 party_slot_7c;
    u8 party_slot_7d;
    u8 party_slot_7e;
    u8 party_slot_7f;
    u8 party_slot_80;
    u8 party_slot_81;
    u8 reserved_82;
    u8 party_slot_83;
    u8 party_slot_84;
    u8 party_slot_85;
    u8 party_slot_86;
    u8 party_slot_87;
    u8 party_slot_88;
    u8 party_slot_89;
    u8 reserved_8a;
    u8 party_slot_8b;
} EgWorldPlayerStatus;

extern EgWorldPlayerStatus g_egcore_party_status;
extern s32 g_egscript_gs_packet_table[16];
extern EgWorldQueuedItem g_egequip_alert_entries[4];
extern EgWorldChannelSlot g_egworld_channel_slots[65];
extern EgWorldPendingEntry g_egworld_pending_entries[32];
extern EgWorldFlagContext *g_eganim_texture_bank;
extern s32 g_egrender_command_pending;
extern s32 g_egequip_alert_entry_count;
extern s32 g_egworld_slot_value_00;
extern s32 g_egworld_slot_value_01;
extern s32 g_egworld_slot_value_02;
extern s32 g_egworld_slot_value_03;
extern s32 g_egworld_slot_value_04;
extern s32 g_egworld_slot_value_05;
extern s32 g_egworld_slot_value_06;
extern s32 g_egworld_slot_value_07;
extern s32 g_egworld_slot_value_08;
extern s32 g_egworld_slot_value_09;
extern s32 g_egworld_slot_value_10;
extern s32 g_egworld_slot_value_11;
extern s32 g_egworld_slot_value_12;
extern s32 g_egworld_slot_value_13;
extern EgWorldPoolRecord *g_egworld_record_pool;

extern void EgWorld_ParentTaskNextStep(EgWorldParentTask *task);

s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
void EgWorld_StartFadeOut(EgWorldFadeTask *task);
void EgWorld_EnqueuePendingEntry(u8 kind, s16 param);
void EgWorld_ResetSlotGlobals(void);
s32 EgWorld_GetSlotFlagBit(s32 bit_index);
s32 EgWorld_InitRecordPool(EgWorldPoolRecord *records);
void EgWorld_AdvanceChannelFlag(u32 channel_index);
void EgWorld_ResetDefaultWeights(void);
void EgWorld_SetChannelFlagBit5(u32 channel_index);
void EgWorld_PushPendingItem(s16 item_id);
s32 EgWorld_IsChannelFlagSet(u32 channel_index);
void EgWorld_CheckChildStarted(EgWorldParentTask *task);
void EgWorld_StepFadeOut(EgWorldFadeTask *task);
void EgWorld_FinishParentFadeTask(EgWorldParentTask *task);
void EgWorld_FinishSequenceFade(EgWorldSequenceTask *task);
void EgWorld_StepFadeIn(EgWorldFadeTask *task);

#endif /* EG_WORLD_FADE_FLAG_CHANNEL_H */
