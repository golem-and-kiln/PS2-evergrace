#ifndef EG_WORLD_TASK_STATE_CREATE_H
#define EG_WORLD_TASK_STATE_CREATE_H

#include "common.h"
#include "world/clone_voice_bank.h"

struct EgWorldMenuSpriteTask {
    u8 reserved_00[7];
    u8 flag_07;
    u8 reserved_08[0x38];
};

typedef struct EgWorldMenuUvRect {
    s32 uv_values[5];
} EgWorldMenuUvRect;

typedef struct EgWorldMenuBoxPreset {
    u8 header_bytes[0x10];
    s32 rect_x;
    s32 rect_y;
    s32 rect_w;
    s32 rect_h;
} EgWorldMenuBoxPreset;

typedef struct EgWorldSlotSubPanel {
    u8 reserved_00[0x40];
    s32 active_flag;
} EgWorldSlotSubPanel;

typedef struct EgWorldSlotFocusTask EgWorldSlotFocusTask;
typedef void (*EgWorldSlotFocusCallback)(EgWorldSlotFocusTask *task);

struct EgWorldSlotFocusTask {
    EgWorldSlotFocusCallback callback;
    u8 state;
    u8 reserved_05[0x0B];
    EgWorldSlotSubPanel *sub_panel;
    EgWorldMenuSpriteTask *sprite_a;
    EgWorldMenuSpriteTask *sprite_b;
    EgWorldMenuSpriteTask *sprite_c;
    u64 header_desc;
    u32 reserved_28;
    s32 base_x;
    s32 base_y;
    s32 base_layer;
    u8 cursor_flag;
};

typedef struct EgWorldMcPollTask {
    u8 state;
    u8 sub_mode;
    u8 reserved_02;
    u8 slot_index;
    u8 mc_result;
    u8 field_05;
    u8 reserved_06;
    u8 field_07;
    u8 reserved_08;
    u8 field_09;
    u8 reserved_0a[4];
    u8 retry_count;
    u8 field_0f;
    u8 reserved_10[2];
    u8 saved_sub_mode;
} EgWorldMcPollTask;

typedef struct EgWorldItemPreviewTask EgWorldItemPreviewTask;
typedef void (*EgWorldItemPreviewCallback)(EgWorldItemPreviewTask *task);

struct EgWorldItemPreviewTask {
    EgWorldItemPreviewCallback callback;
    u8 state;
    u8 reserved_05[0x0B];
    void *icon_panel;
    void *box_b;
    void *field_18;
    void *field_1c;
    void *field_20;
    s32 slot_values_a[3];
    void *box_a;
    s32 field_34;
    s32 slot_values_b[5];
    s32 slot_values_c[5];
    s32 field_60;
    s32 field_64;
    s32 stats_a[7];
    s32 stats_b[7];
    s32 stats_c[7];
    s32 field_bc;
    s32 reserved_c0;
    s32 item_sub_id;
    s32 item_category;
    s32 item_index;
    u8 ready_flag;
};

typedef struct EgWorldShopMenuTask EgWorldShopMenuTask;
typedef void (*EgWorldShopMenuCallback)(EgWorldShopMenuTask *task);

struct EgWorldShopMenuTask {
    EgWorldShopMenuCallback callback;
    u8 state;
    u8 reserved_05[0x0B];
    EgWorldMenuSpriteTask *bg_sprite_a;
    EgWorldMenuSpriteTask *bg_sprite_b;
    EgWorldMenuSpriteTask *bg_sprite_c;
    void *header_task;
    EgWorldMenuSpriteTask *slot_buttons[5];
    s32 field_34;
    EgWorldMenuSpriteTask *tab_a;
    EgWorldMenuSpriteTask *tab_b;
    s32 field_40;
    u32 reserved_44;
    s32 field_48;
    u8 flag_4c;
    u8 flag_4d;
};

typedef struct EgWorldPartyState {
    u8 reserved_00[0x13];
    u8 byte_13;
    u8 byte_14;
    u8 reserved_15[0x1B];
    s32 word_30;
    s16 equip_a[2];
    s16 equip_b[2];
    s16 equip_c[2];
    u16 equip_d[2];
} EgWorldPartyState;

typedef struct EgWorldPlayerStatus {
    u32 flags;
    u8 reserved_04[0x78];
    u8 byte_7c;
    u8 byte_7d;
    u8 byte_7e;
    u8 byte_7f;
    u8 byte_80;
    u8 byte_81;
    u8 reserved_82;
    u8 byte_83;
    u8 byte_84;
    u8 byte_85;
    u8 byte_86;
    u8 byte_87;
    u8 byte_88;
    u8 byte_89;
    u8 reserved_8a;
    u8 byte_8b;
} EgWorldPlayerStatus;

typedef struct EgWorldSaveBuffer {
    u8 reserved_0000[0x0240];
    u8 chunk_a[0x1000];
    u8 player_status_raw[0x90];
    u8 party_state_raw[0x70];
    u8 chunk_b[0x0140];
} EgWorldSaveBuffer;

extern EgWorldMenuUvRect g_egworld_slot_focus_uv;
extern EgWorldMenuSpritePreset g_egworld_slot_cursor_presets[2];
extern s32 g_egworld_mc_wait_counter;
extern s32 g_egworld_item_availability[][100][2];
extern EgWorldMenuBoxPreset g_egworld_item_preview_box_presets[2];
extern EgWorldMenuSpritePreset g_egworld_shop_menu_presets[14];
extern EgWorldMenuSpritePreset g_egworld_shop_tab_presets[2];
extern void *g_egworld_save_chunk_a_target;
extern EgWorldPartyState g_egworld_party_state;
extern EgWorldPlayerStatus g_egworld_player_status;
extern u8 g_egworld_save_chunk_b[0x140];
extern u16 g_egworld_active_equip_d;
extern s32 g_egworld_saved_word_32b460;
extern s32 g_egworld_active_equip_a;
extern s32 g_egworld_active_equip_b;
extern s32 g_egworld_active_equip_c;

extern void EgWorld_UpdateSlotFocusTask(EgWorldSlotFocusTask *task);
extern s32 EgWorld_McGetBusy(void);
extern s32 EgWorld_McStartPortCheck(s32 slot_index, s32 mode);
extern s32 EgWorld_McGetResult(void);
extern void EgWorld_SetMenuMessage(s32 category, s32 text_id, s32 flags);
extern void *EgWorld_CreateItemIconPanel(void);
extern void *EgWorld_CreateMenuBox(
    const EgWorldMenuBoxPreset *preset,
    s32 rect_x,
    s32 rect_y,
    s32 rect_w,
    s32 rect_h);
extern void EgWorld_InitMenuBoxDisplay(void *box);
extern void EgWorld_UpdateItemPreviewTask(EgWorldItemPreviewTask *task);
extern void *EgWorld_CreateShopHeaderTask(
    s32 param_0,
    s32 param_1,
    s32 param_2,
    s32 param_3,
    s32 param_4,
    s32 param_5,
    s32 param_6,
    s32 param_7,
    u32 param_8);
extern EgWorldMenuSpriteTask *EgWorld_CreateShopRowTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_y,
    s32 pos_x,
    s32 alpha,
    s32 param_a,
    s32 param_b,
    u32 layer_flags,
    s32 param_c);
extern EgWorldMenuSpriteTask *EgWorld_CreateShopTabTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 param_a,
    s32 param_b,
    s32 tab_id,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags);
extern void EgWorld_UpdateShopMenuTask(EgWorldShopMenuTask *task);
extern void EgWorld_CopyMemBlock(void *src, void *dst, s32 size);
extern void EgWorld_RefreshEquipStats(s32 flag);
extern s32 EgWorld_HasKeyItem(s32 item_id, s32 mode);

void EgWorld_InitSlotFocusTask(EgWorldSlotFocusTask *task);
void EgWorld_StepMcPollState(EgWorldMcPollTask *task);
EgWorldItemPreviewTask *EgWorld_CreateItemPreviewTask(s32 item_sub_id, s32 item_category, s32 item_index);
EgWorldShopMenuTask *EgWorld_CreateShopMenuTask(void);
void EgWorld_ApplyLoadedSaveState(EgWorldSaveBuffer *save_buffer);

#endif /* EG_WORLD_TASK_STATE_CREATE_H */
