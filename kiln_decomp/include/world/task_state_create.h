#ifndef EG_WORLD_TASK_STATE_CREATE_H
#define EG_WORLD_TASK_STATE_CREATE_H

#include "common.h"
#include "world/clone_voice_bank.h"

struct EgWorldMenuSpriteTask {
    u8 reserved_00[7];
    u8 sprite_layer_flag_07;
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
typedef void (*EgWorldSlotFocusCallback)(EgWorldLayoutTask *task);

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
    u8 mc_poll_flag_05;
    u8 reserved_06;
    u8 mc_poll_ready_07;
    u8 reserved_08;
    u8 mc_poll_mode_09;
    u8 reserved_0a[4];
    u8 retry_count;
    u8 mc_poll_done_0f;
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
    void *preview_panel_a_18;
    void *preview_panel_b_1c;
    void *preview_panel_c_20;
    s32 slot_values_a[3];
    void *box_a;
    s32 preview_state_34;
    s32 slot_values_b[5];
    s32 slot_values_c[5];
    s32 preview_val_a_60;
    s32 preview_val_b_64;
    s32 stats_a[7];
    s32 stats_b[7];
    s32 stats_c[7];
    s32 preview_val_c_bc;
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
    s32 shop_state_34;
    EgWorldMenuSpriteTask *tab_a;
    EgWorldMenuSpriteTask *tab_b;
    s32 shop_substate_40;
    u32 reserved_44;
    s32 shop_confirm_mode_48;
    u8 shop_lock_4c;
    u8 shop_ready_4d;
};

typedef struct EgWorldPartyState {
    u8 reserved_00[0x13];
    u8 hud_flag_13;
    u8 hud_alert_flag_14;
    u8 reserved_15[0x1B];
    s32 saved_counter_30;
    s16 equip_a[2];
    s16 equip_b[2];
    s16 equip_c[2];
    u16 equip_d[2];
} EgWorldPartyState;

typedef struct TaskStateCreateEgWorldSaveBuffer {
    u8 reserved_0000[0x0240];
    u8 chunk_a[0x1000];
    u8 player_status_raw[0x90];
    u8 party_state_raw[0x70];
    u8 chunk_b[0x0140];
} TaskStateCreateEgWorldSaveBuffer;

extern EgWorldMenuUvRect g_egworld_slot_focus_uv;
extern EgWorldMenuSpritePreset g_egworld_slot_cursor_presets[2];
extern s32 g_egworld_mc_wait_counter;
extern s32 g_egscript_inventory_blocks[][100][2];
extern EgWorldMenuBoxPreset g_egworld_item_preview_box_presets[2];
extern EgWorldMenuSpritePreset g_egworld_shop_menu_presets[14];
extern EgWorldMenuSpritePreset g_egworld_shop_tab_presets[2];
extern void *g_egworld_save_chunk_a_target;
extern u8 g_egworld_save_chunk_b[0x140];
extern u16 g_egcore_overlay_timer;
extern s32 g_egutil_counter;
extern s32 g_egequip_reward_table;
extern s32 g_eganim_default_area;
extern s32 g_egequip_locked_target_id;

extern s32 AsyncRequest_Submit(s32 slot_index, s32 mode);
extern void EgStage_ConfigureRenderBuffer(s32 category, s32 text_id, s32 flags);
extern void *EgWorld_CreateListWindowTask(void);
extern void *EgWorld_CreateWindowRectTask(
    const EgWorldMenuBoxPreset *preset,
    s32 rect_x,
    s32 rect_y,
    s32 rect_w,
    s32 rect_h);
extern void TaskNode_ResetTransform(void *box);
extern void EgWorld_InitItemDetailPreview(EgWorldItemPreviewTask *task);
extern void *EgWorld_CreateWindowMoveTask(
    s32 param_0,
    s32 param_1,
    s32 param_2,
    s32 param_3,
    s32 param_4,
    s32 param_5,
    s32 param_6,
    s32 param_7,
    u32 param_8);
extern EgWorldMenuSpriteTask *EgWorld_CreateSliderBarTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_y,
    s32 pos_x,
    s32 alpha,
    s32 param_a,
    s32 param_b,
    u32 layer_flags,
    s32 param_c);
extern EgWorldMenuSpriteTask *EgWorld_CreateBobbingArrowTask(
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
extern void EgWorld_StartSortConfirmDialog(EgWorldShopMenuTask *task);
extern void Memory_CopyWords(void *dst, void *src, s32 size);
extern s32 FlagTable_GetBit(s32 item_id, s32 mode);

void EgWorld_InitSlotFocusTask(EgWorldSlotFocusTask *task);
void EgWorld_StepMcPollState(EgWorldMcPollTask *task);
EgWorldItemPreviewTask *EgWorld_CreateItemPreviewTask(s32 item_sub_id, s32 item_category, s32 item_index);
EgWorldShopMenuTask *EgWorld_CreateShopMenuTask(void);
void EgWorld_ApplyLoadedSaveState(void *save_buffer_raw);

#endif /* EG_WORLD_TASK_STATE_CREATE_H */
