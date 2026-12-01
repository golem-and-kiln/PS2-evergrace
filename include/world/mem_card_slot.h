#ifndef EG_WORLD_MEM_CARD_SLOT_H
#define EG_WORLD_MEM_CARD_SLOT_H

#include "common.h"

typedef struct EgWorldW12McTask {
    u8 state;
    u8 mode_flag;
    u8 card_flag;
    u8 cursor;
    u8 mc_result;
    u8 sub_state;
    u8 reserved_06[3];
    u8 item_count;
    u8 reserved_0a[4];
    u8 retry_count;
    u8 step_state;
    u8 reserved_10[8];
} EgWorldW12McTask;

typedef struct EgWorldW12McDirEntry {
    u64 create_time;
    u64 modify_time;
    u32 file_size;
    u32 attr_flags;
    u8 reserved_18[8];
    char entry_name[0x20];
} EgWorldW12McDirEntry;

typedef struct EgWorldW12Vec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW12Vec3;

typedef struct EgWorldW12SoundSubItem {
    s8 min_note;
    s8 max_note;
    s16 flags;
} EgWorldW12SoundSubItem;

typedef struct EgWorldW12SoundSubEntry {
    s32 count;
    EgWorldW12SoundSubItem *entries;
} EgWorldW12SoundSubEntry;

typedef struct EgWorldW12SoundBank {
    s32 entry_count;
    EgWorldW12SoundSubEntry *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 field_0c;
    u8 field_0e;
    u8 field_0f;
} EgWorldW12SoundBank;

typedef struct EgWorldW12ChannelSlot {
    EgWorldW12Vec3 pos;
    void *pos_ptr;
    EgWorldW12SoundBank *bank_ptr;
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
} EgWorldW12ChannelSlot;

typedef struct EgWorldW12PadSlot {
    u8 reserved_00[0x40];
    u8 active_flag;
    u8 reserved_41[0x0F];
} EgWorldW12PadSlot;

typedef struct EgWorldW12ChannelSubBlock {
    u16 reserved_00;
    u16 buttons;
    u8 left_x;
    u8 left_y;
    u8 right_x;
    u8 right_y;
    u8 pressure_bytes[16];
} EgWorldW12ChannelSubBlock;

typedef struct EgWorldW12PendingEntry {
    u8 kind;
    u8 reserved_01;
    s16 value;
} EgWorldW12PendingEntry;

typedef struct EgWorldW12TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    u8 done_flag;
    u8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW12TaskHeader;

typedef struct EgWorldW12SpriteTask {
    EgWorldW12TaskHeader header;
    u8 reserved_10[0x1C];
    s32 pos_x;
    s32 pos_y;
} EgWorldW12SpriteTask;

typedef struct EgWorldW12BobbingArrowBody {
    EgWorldW12SpriteTask *sprite;
    s32 base_x;
    s32 base_y;
    s32 step_y;
    s32 *row_cursor_ptr;
    s32 phase;
    s32 dir;
    s8 stop_flag;
    u8 reserved_1d[3];
} EgWorldW12BobbingArrowBody;

typedef struct EgWorldW12BobbingArrowTask {
    EgWorldW12TaskHeader header;
    EgWorldW12BobbingArrowBody body;
} EgWorldW12BobbingArrowTask;

typedef struct EgWorldW12MenuArrowBody {
    EgWorldW12TaskHeader *left_a;
    EgWorldW12TaskHeader *left_b;
    EgWorldW12TaskHeader *right_a;
    EgWorldW12TaskHeader *right_b;
    s8 stop_flag;
    u8 reserved_11[3];
} EgWorldW12MenuArrowBody;

typedef struct EgWorldW12MenuArrowTask {
    EgWorldW12TaskHeader header;
    EgWorldW12MenuArrowBody body;
} EgWorldW12MenuArrowTask;

typedef struct EgWorldW12EquipGridBody {
    EgWorldW12TaskHeader *slots[15];
    EgWorldW12TaskHeader *detail_panel;
    EgWorldW12TaskHeader *arrow_pair;
    EgWorldW12TaskHeader *up_arrow;
    EgWorldW12TaskHeader *down_arrow;
    s32 reserved_4c[10];
    s8 state;
    u8 reserved_75[3];
} EgWorldW12EquipGridBody;

typedef struct EgWorldW12EquipGridTask {
    EgWorldW12TaskHeader header;
    EgWorldW12EquipGridBody body;
} EgWorldW12EquipGridTask;

typedef struct EgWorldW12ItemGridBody {
    EgWorldW12TaskHeader *slots[15];
    EgWorldW12TaskHeader *detail_panel;
    EgWorldW12TaskHeader *arrow_pair;
    EgWorldW12TaskHeader *up_arrow;
    EgWorldW12TaskHeader *down_arrow;
    s32 reserved_4c[9];
} EgWorldW12ItemGridBody;

typedef struct EgWorldW12ItemGridTask {
    EgWorldW12TaskHeader header;
    EgWorldW12ItemGridBody body;
} EgWorldW12ItemGridTask;

typedef struct EgWorldW12MenuGroupBody {
    EgWorldW12TaskHeader *node_0;
    EgWorldW12TaskHeader *node_1;
    EgWorldW12TaskHeader *node_2;
    EgWorldW12TaskHeader *node_3;
    EgWorldW12TaskHeader *node_4;
    EgWorldW12TaskHeader *node_5;
    EgWorldW12TaskHeader *sub_group;
    s8 result_flag;
    s8 mode;
    u8 reserved_1e[2];
} EgWorldW12MenuGroupBody;

typedef struct EgWorldW12MenuGroupTask {
    EgWorldW12TaskHeader header;
    EgWorldW12MenuGroupBody body;
} EgWorldW12MenuGroupTask;

typedef struct EgWorldW12ArrowPreset {
    u64 tex0;
    s32 uv[5];
    s32 reserved_1c;
} EgWorldW12ArrowPreset;

STATIC_ASSERT(sizeof(EgWorldW12McTask) == 0x18, "EgWorldW12McTask size");
STATIC_ASSERT(sizeof(EgWorldW12McDirEntry) == 0x40, "EgWorldW12McDirEntry size");
STATIC_ASSERT(sizeof(EgWorldW12Vec3) == 0x10, "EgWorldW12Vec3 size");
STATIC_ASSERT(sizeof(EgWorldW12SoundSubItem) == 0x04, "EgWorldW12SoundSubItem size");
STATIC_ASSERT(sizeof(EgWorldW12PadSlot) == 0x50, "EgWorldW12PadSlot size");
STATIC_ASSERT(sizeof(EgWorldW12PendingEntry) == 0x04, "EgWorldW12PendingEntry size");
STATIC_ASSERT(sizeof(EgWorldW12ArrowPreset) == 0x20, "EgWorldW12ArrowPreset size");

extern const char g_egworld_w11_mc_dir_pattern[];
extern EgWorldW12SoundBank g_egworld_sound_banks[16];
extern EgWorldW12ChannelSlot g_egworld_channel_slots[64];
extern u8 g_egfield_pad_mode;
extern s32 g_egworld_mapped_table_a[12];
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
extern s32 g_egfield_warp_sound_handle;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern EgWorldW12PadSlot g_egcombat_color_slots[2];
extern EgWorldW12PendingEntry g_egworld_pending_entries[32];
extern s32 g_egworld_w7_rpc_state;

extern s32 g_egworld_w12_mc_retry;
extern EgWorldW12McDirEntry g_egworld_w12_mc_dir_entry_a;
extern EgWorldW12McDirEntry g_egworld_w12_mc_dir_entry_b;
extern const EgWorldW12ArrowPreset g_egworld_w12_equip_arrow_presets[2];
extern const EgWorldW12ArrowPreset g_egworld_w12_item_arrow_presets[2];
extern const f32 g_egworld_w12_pi;
extern const f32 g_egworld_w12_two_pi;

extern s32 EgUtil_StepMemoryCard(void);
extern s32 AsyncRequest_Submit(u32 mode, u32 sub_mode);
extern s32 EgUtil_GetCardErrorCode(void);
extern s32 EgUtil_GetCardDirEntryCount(void);
extern s32 EgUtil_ValidateCardIndex(s32 bank, s32 slot, u32 index);
extern s32 EgUtil_McQueueGetDir(s32 port, s32 slot, const char *path, u32 dir_mode, s32 max_entries, EgWorldW12McDirEntry *dir_table);
extern s32 EgWorld_AllocChannelSlot(void);
extern void SCE__internal_sub_001BECB8(void *start, void *end);
extern s32 EgUtil_InitSoundVoice(u32 voice_idx, u32 slot_idx, s8 param_a, s8 param_b, s8 param_c, s8 param_d, s16 param_e, s8 param_f);
extern void EgWorld_ResetSlotGlobals(void);
extern void EgWorld_UpdateHeaderLayoutTask(void *task);
extern EgWorldW12TaskHeader *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);
extern EgWorldW12TaskHeader *EgWorld_CreateBobbingArrowTask(const u64 *a0, const s32 *a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2, s32 t3, u32 s0, u32 s1);
extern void EgWorld_UpdateEquipSlotGridTask(void *task);
extern void EgAnim_UpdateHudWidgetLayout(void *task);
extern void EgWorld_UpdateItemSlotGridTask(void *task);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgWorld_StepVec3Towards(const EgWorldW12Vec3 *target, EgWorldW12Vec3 *current, f32 step);
extern EgWorldW12TaskHeader *EgAnim_CreateListMenuWidget(void);
extern void EgWorld_UpdateEquipGridScroll(void *task);
extern void EgWorld_CheckMenuGroupDone(void *task);
extern EgWorldW12TaskHeader *EgAnim_CreateItemListGridWidget(s32 a0, s32 a1, u32 a2);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern EgWorldW12ChannelSubBlock *EgUtil_GetChannelSubBlock(s32 group, s32 slot);
extern void EgUtil_SetChannelMode(s32 group, s32 slot, u32 mode);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_StartSoundStreamEx(s32 mode, u32 addr, s32 size);

static inline s32 eg_w12_read_mapped_byte(s32 table_index) {
    const u8 *ptr = (const u8 *)(uintptr_t)(u32)g_egworld_mapped_table_a[table_index];
    return (s32)ptr[0];
}

static inline u32 *eg_w12_pad_slot_words(EgWorldW12PadSlot *slot) {
    return (u32 *)(void *)slot;
}

static inline s32 eg_w12_cb_eq_header_layout(const EgWorldW12TaskHeader *hdr) {
    return hdr->callback == (void *)EgWorld_UpdateHeaderLayoutTask;
}

static inline s32 eg_w12_cb_eq_hud_layout(const EgWorldW12TaskHeader *hdr) {
    return hdr->callback == (void *)EgAnim_UpdateHudWidgetLayout;
}

static inline s32 eg_w12_cb_eq_equip_scroll(const EgWorldW12TaskHeader *hdr) {
    return hdr->callback == (void *)EgWorld_UpdateEquipGridScroll;
}

static inline s32 eg_w12_cb_eq_item_grid(const EgWorldW12TaskHeader *hdr) {
    return hdr->callback == (void *)EgWorld_UpdateItemSlotGridTask;
}

static inline void eg_w12_set_cb_equip_grid(EgWorldW12EquipGridTask *task) {
    task->header.callback = (void *)EgWorld_UpdateEquipSlotGridTask;
}

static inline void eg_w12_set_cb_item_grid(EgWorldW12ItemGridTask *task) {
    task->header.callback = (void *)EgWorld_UpdateItemSlotGridTask;
}

static inline void eg_w12_set_cb_menu_group_done(EgWorldW12MenuGroupTask *task) {
    task->header.callback = (void *)EgWorld_CheckMenuGroupDone;
}

static inline f32 eg_w12_vec3_get(const EgWorldW12Vec3 *v, s32 idx) {
    if (idx == 0) {
        return v->x;
    }
    if (idx == 1) {
        return v->y;
    }
    return v->z;
}

static inline void eg_w12_vec3_set(EgWorldW12Vec3 *v, s32 idx, f32 val) {
    if (idx == 0) {
        v->x = val;
    } else if (idx == 1) {
        v->y = val;
    } else {
        v->z = val;
    }
}

s32 EgWorld_StepMemCardSaveSub(EgWorldW12McTask *task);
s32 EgWorld_ScanMemCardPresence(EgWorldW12McTask *task);
s32 EgWorld_PlaySoundEffectEx(s32 bank_idx, s32 sub_idx, s32 note, s32 base_pitch, s32 pan, s32 volume, s32 long_timer);
s32 EgWorld_PlaySoundEffect(s32 bank_idx, s32 sub_idx, s32 note, s32 base_pitch, s32 pan, s32 volume);
void EgWorld_StepMemCardPresenceCheck(EgWorldW12McTask *task);
void EgWorld_RefreshMemCardSlotFlags(EgWorldW12McTask *task);
void EgWorld_ReadPadMappedSlots(void);
void EgWorld_UpdateBobbingArrowTask(EgWorldW12BobbingArrowTask *task);
void EgWorld_InitEquipSlotGridArrows(EgWorldW12EquipGridTask *task);
void EgWorld_InitItemSlotGridArrows(EgWorldW12ItemGridTask *task);
s32 EgWorld_StepWrappedVec3Towards(EgWorldW12Vec3 *target, EgWorldW12Vec3 *current, f32 step);
void EgWorld_UpdateMenuGroupSubPanel(EgWorldW12MenuGroupTask *task);
void EgWorld_UpdateMenuArrowPairTask(EgWorldW12MenuArrowTask *task);
void EgWorld_ResetPadAndPendingState(void);
s32 EgWorld_StartStreamPlayback(u32 stream_addr, u32 param_a, u32 param_b);

#endif /* EG_WORLD_MEM_CARD_SLOT_H */
