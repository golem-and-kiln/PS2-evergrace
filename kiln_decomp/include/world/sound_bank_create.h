#ifndef EG_WORLD_SOUND_BANK_CREATE_H
#define EG_WORLD_SOUND_BANK_CREATE_H

#include "common.h"
#include <string.h>

typedef struct EgWorldW13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW13Vec4;

typedef struct EgWorldW13BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgWorldW13BoxRect;

typedef struct EgWorldW13BoxPreset {
    EgWorldW13BoxRect rect;
    u32 color_a;
    u32 color_b;
    u32 color_line;
    s32 layer_z;
} EgWorldW13BoxPreset;

typedef struct EgWorldW13TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    s8 active_flag;
    s8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW13TaskHeader;

typedef struct EgWorldW13WindowRectTask {
    EgWorldW13TaskHeader header;
    EgWorldW13BoxRect initial_rect;
    EgWorldW13BoxRect current_rect;
    u32 color_a;
    u32 color_b;
    u32 color_line;
    s32 layer_z;
} EgWorldW13WindowRectTask;

typedef struct EgWorldW13ConfirmBody {
    EgWorldW13WindowRectTask *parent_task;
    void *yes_box;
    void *no_box;
    void *prompt_box;
    void *yes_text;
    void *no_text;
    void *arrow_pair;
    s32 cursor_choice;
    s8 state;
    s8 init_flag;
    s8 reserved_22[2];
} EgWorldW13ConfirmBody;

typedef struct EgWorldW13ConfirmTask {
    EgWorldW13TaskHeader header;
    EgWorldW13ConfirmBody body;
} EgWorldW13ConfirmTask;

typedef struct EgWorldW13SortBody {
    void *reserved_00[3];
    EgWorldW13TaskHeader *window_task;
    EgWorldW13TaskHeader *items[5];
    EgWorldW13ConfirmTask *confirm_task;
    void *reserved_28[3];
    EgWorldW13TaskHeader *arrow_pair;
} EgWorldW13SortBody;

typedef struct EgWorldW13SortTask {
    EgWorldW13TaskHeader header;
    EgWorldW13SortBody body;
} EgWorldW13SortTask;

typedef struct EgWorldW13ChildWindowBody {
    EgWorldW13WindowRectTask *child;
    void *reserved_04;
    s8 ready_flag;
    u8 reserved_09[3];
} EgWorldW13ChildWindowBody;

typedef struct EgWorldW13ChildWindowTask {
    EgWorldW13TaskHeader header;
    EgWorldW13ChildWindowBody body;
} EgWorldW13ChildWindowTask;

typedef struct EgWorldW13PadSlot {
    u8 reserved_00[0x40];
    u8 mode;
    u8 active_flag;
    u8 reserved_42[14];
} EgWorldW13PadSlot;

typedef struct EgWorldW13PendingEntry {
    u8 kind;
    u8 reserved_01;
    s16 value;
} EgWorldW13PendingEntry;

typedef struct EgWorldW13SoundBank {
    s32 entry_count;
    void *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 fade_state_0c;
    u8 bank_volume_0e;
    u8 slot_occupied_0f;
} EgWorldW13SoundBank;

typedef struct EgWorldW13ChannelSlot {
    EgWorldW13Vec4 pos;
    void *pos_ptr;
    EgWorldW13SoundBank *bank_ptr;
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
} EgWorldW13ChannelSlot;

typedef struct EgWorldW13PartyStatus {
    u32 flags;
} EgWorldW13PartyStatus;

typedef struct EgWorldW13HudOverlay {
    u8 reserved_00[0x2C];
    u32 loaded_flags;
} EgWorldW13HudOverlay;

STATIC_ASSERT(sizeof(EgWorldW13Vec4) == 0x10, "EgWorldW13Vec4 size");
STATIC_ASSERT(sizeof(EgWorldW13BoxRect) == 0x10, "EgWorldW13BoxRect size");
STATIC_ASSERT(sizeof(EgWorldW13BoxPreset) == 0x20, "EgWorldW13BoxPreset size");
STATIC_ASSERT(sizeof(EgWorldW13PadSlot) == 0x50, "EgWorldW13PadSlot size");
STATIC_ASSERT(sizeof(EgWorldW13PendingEntry) == 0x04, "EgWorldW13PendingEntry size");

extern s32 g_egfield_warp_sound_handle;
extern EgWorldW13SoundBank g_egworld_sound_banks[16];
extern EgWorldW13ChannelSlot g_egworld_channel_slots[64];
extern s32 g_egworld_channel_cursor;
extern s32 g_egworld_channel_next;
extern s32 g_egworld_w9_bgm_master_vol;
extern s32 g_egrender_command_pending;
extern s32 g_egworld_w6_bgm_active_flag;
extern u8 *g_egfield_w7_equip_mesh_table_ptr;
extern u32 g_egworld_w13_bgm_stream_base;
extern EgWorldW13PendingEntry g_egworld_pending_entries[32];
extern s32 g_egworld_w7_rpc_state;
extern s32 g_egworld_w9_active_voice_slot;
extern const EgWorldW13BoxPreset g_egworld_w13_list_window_preset;
extern const EgWorldW13BoxPreset g_egworld_w13_confirm_box_preset;
extern EgWorldW13HudOverlay g_egcore_hud_overlay;
extern EgWorldW13PartyStatus g_egcore_party_status;
extern void *g_egcore_draw_pool_cursor;
extern s32 g_egscript_gs_packet_table[16];

extern void *PoolAlpha_AllocSlot(void);
extern void TaskNode_ResetTransform(void *task);
extern EgWorldW13TaskHeader *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgWorld_FinishWindowTaskB(void *task);
extern void EgWorld_UpdateConfirmDialogTask(void *task);
extern void EgWorld_UpdateSortDialogTask(void *task);
extern void EgWorld_CheckChildStarted(void *task);

extern s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number);
extern s32 EgActor_FindSlotResult(s32 group_index, s32 slot_index);
extern s32 EgScript_StepActiveSlotItemId(s32 slot_group, s32 slot_number, s32 target_value, s32 direction);

extern s32 EgWorld_StartStreamPlayback(u32 stream_addr, u32 param_a, u32 param_b);
extern s32 EgWorld_LoadSoundBankSequence(const u8 *seq_data, s32 bgm_id);
extern s32 EgWorld_ReleaseSoundBank(s32 slot_index);
extern void EgWorld_ResetDefaultWeights(void);
extern void EgWorld_ApplyRemappedTables(s32 mode);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgWorld_LoadCdArchive(s32 entry_index, void *buffer, s32 buffer_size);

extern void EgUtil_SetChannelMode(s32 group, s32 slot, u32 mode);
extern s32 EgUtil_InitSoundDriver(void);
extern s32 EgUtil_InitPadSystem(void);
extern s32 EgUtil_OpenPadPort(s32 port, s32 slot);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_EnableSoundSystem(void);
extern s32 EgUtil_QuerySoundTransferStatus(s32 mode);
extern s32 EgUtil_FreeSoundSlotBuffer(s32 slot);
extern s32 EgUtil_SetSoundSlotVolume(s32 bank_id, s32 volume);
extern s32 EgUtil_StopAuxSoundSlot(s32 bank_id);
extern s32 EgUtil_PauseAuxSoundSlot(s32 bank_id);
extern s32 EgUtil_ResumeAuxSoundSlot(s32 bank_id);
extern s32 EgUtil_SetAuxSoundSlotVolume(s32 bank_id, s32 volume);
extern s32 EgUtil_ReleaseSoundVoice(s32 channel);
extern s32 EgUtil_FlushSoundCmdBuffer(void);
extern void FlushCache(s32 mode);
extern s32 sceGsSyncV(s32 mode);

static inline s32 eg_w13_cb_eq_finish_window_b(const EgWorldW13TaskHeader *hdr) {
    return hdr->callback == (void *)EgWorld_FinishWindowTaskB;
}

static inline s32 eg_w13_cb_eq_confirm_dialog(const EgWorldW13TaskHeader *hdr) {
    return hdr->callback == (void *)EgWorld_UpdateConfirmDialogTask;
}

static inline void eg_w13_set_cb_sort_dialog(EgWorldW13TaskHeader *hdr) {
    hdr->callback = (void *)EgWorld_UpdateSortDialogTask;
}

static inline void eg_w13_set_cb_confirm_dialog(EgWorldW13TaskHeader *hdr) {
    hdr->callback = (void *)EgWorld_UpdateConfirmDialogTask;
}

static inline void eg_w13_set_cb_check_child_started(EgWorldW13TaskHeader *hdr) {
    hdr->callback = (void *)EgWorld_CheckChildStarted;
}

static inline s32 eg_w13_read_bgm_offset(s32 entry_id) {
    s32 row = entry_id / 256;
    s32 col = entry_id % 256;
    const u8 *base = g_egfield_w7_equip_mesh_table_ptr + 0x20900U + ((u32)row << 10) + ((u32)col << 2);
    s32 val;
    memcpy(&val, base, sizeof(val));
    return val;
}

static inline s32 eg_w13_is_all_handles_sentinel(const s32 *handle) {
    return (u32)(uintptr_t)handle == 0xFFFFFFFFU;
}

EgWorldW13WindowRectTask *EgWorld_CreateWindowRectTask(
    const EgWorldW13BoxRect *rect,
    u32 color_a,
    u32 color_b,
    u32 color_line,
    s32 layer_z);
EgWorldW13ChildWindowTask *EgWorld_CreateListWindowTask(void);
s32 EgWorld_HasSlotItemValue(s32 cat_a, s32 cat_b, s32 item_id);
EgWorldW13ConfirmTask *EgWorld_CreateConfirmDialogTask(void);
void EgWorld_StartSortConfirmDialog(EgWorldW13SortTask *task);
void EgWorld_PlayAreaBgm(s32 entry_id, u32 param_a, u32 param_b);
void EgWorld_ReloadSoundHandleBank(s32 *handle_out, const u8 *seq_data, s32 bank_param);
void EgWorld_StopAndReleaseSoundHandle(s32 *handle);
void EgWorld_ResetChannelSlots(void);
void EgWorld_SetBgmMasterVolume(s32 volume);
void EgWorld_StopSoundBankChannels(s32 bank_idx);
s32 EgWorld_StopBgmStream(void);
void EgWorld_InitSoundSystem(void);
s32 EgWorld_PollAndReleaseActiveVoice(s32 wait_flag);
void EgWorld_SetMainSoundBanksVolume(s32 volume);
void EgWorld_StepSoundBankFadeStates(void);
void EgWorld_RestoreSoundBankFadeStates(void);
void EgWorld_InitPadPortsAndSync(void);
void EgWorld_UpdatePadActuator(EgWorldW13PadSlot *pad_slot);
void EgWorld_EnsurePartyArchiveLoaded(void);

#endif /* EG_WORLD_SOUND_BANK_CREATE_H */
