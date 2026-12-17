#ifndef EG_MENU_DRAW_PACKET_ASSET_H
#define EG_MENU_DRAW_PACKET_ASSET_H

#include "common.h"
#include "menu/spawn_task_draw.h"

#define EG_MENU_ASSET_TABLE_A_COUNT 210
#define EG_MENU_ASSET_TABLE_B_COUNT 256
#define EG_MENU_EFFECT_DESC_COUNT 256
#define EG_MENU_WORK_BUFFER_COUNT 128
#define EG_MENU_STEP_LUT_COUNT 31
#define EG_MENU_VIEWPORT_COUNT 32

typedef struct EgMenuRecordHeader {
    s32 tag;
    u8 pad_header[0x0C];
} EgMenuRecordHeader;

typedef struct EgMenuEffectDesc {
    u8 pad_head[0xC8];
    u64 flags_mask;
} EgMenuEffectDesc;

typedef union EgMenuTableSlot {
    u8 *data;
    EgMenuEffectDesc *desc;
    s32 sentinel;
} EgMenuTableSlot;

typedef struct EgMenuOwnerSubInfo {
    u8 pad_head[0x0B];
    u8 flag_busy;
    u8 pad_mid[0xFD];
    u8 attr_table[7];
    u8 pad_attr_tail[0x24];
    u8 flag_hidden;
} EgMenuOwnerSubInfo;

typedef struct EgMenuViewportOwner {
    u16 pad_head;
    s16 owner_id;
    u8 pad_mid[0x14];
    s32 active_flag;
    f32 *radius_scale_ptr;
    u8 pad_sub[0x04];
    EgMenuOwnerSubInfo *sub_info;
} EgMenuViewportOwner;

typedef struct EgMenuViewportState {
    u8 pad_head[0x04];
    u8 mode;
} EgMenuViewportState;

typedef struct EgMenuViewportEntry {
    EgMenuVec4 pos;
    u8 pad_vec[0x20];
    f32 threshold_scale;
    u8 pad_body[0xDC];
    EgMenuViewportOwner *owner;
    u8 pad_owner[0x04];
    EgMenuViewportState *state_ptr;
    u8 pad_state[0x26];
    u8 flag_skip_a;
    u8 flag_disabled;
    u8 pad_flag_mid;
    u8 flag_require;
    u8 pad_pre_cmd[0x0A];
    EgMenuRenderCommand cmd;
    u8 pad_post_cmd[0x84];
    f32 scale_a;
    f32 scale_b;
    u8 pad_tail_pre[0x0F];
    u8 flag_stage2;
    u8 pad_tail_end[0x04];
} EgMenuViewportEntry;

typedef struct EgMenuStage3Entry {
    EgMenuVec4 pos;
    u8 pad_vec[0x20];
    f32 threshold_scale;
    u8 pad_body[0xDC];
    EgMenuViewportOwner *owner;
    u8 pad_owner[0x2E];
    u8 flag_skip_a;
    u8 flag_disabled;
    u8 pad_flag_mid;
    u8 flag_require;
    u8 pad_pre_cmd[0x0A];
    EgMenuRenderCommand cmd;
    u8 pad_post_cmd[0x70];
    u64 flags_ext;
    u8 pad_tail[0x08];
} EgMenuStage3Entry;

typedef struct EgMenuStage2State {
    u8 pad_head[0x70];
    u8 value;
} EgMenuStage2State;

typedef struct EgMenuWorkBuffer {
    u8 data[0x7FF];
    u8 terminator;
} EgMenuWorkBuffer;

typedef struct EgMenuRenderConfig {
    s32 enabled;
    f32 far_clip;
    f32 base_scale;
    f32 min_range;
    f32 step_range;
    f32 max_clip;
    f32 alt_scale;
    f32 near_fade;
    f32 mid_fade;
    f32 color_red;
    f32 color_green;
    f32 color_blue;
    f32 view_width;
    f32 view_height;
    s32 mode_a;
    f32 alpha_scale;
    s32 frame_rate;
    f32 aspect_ratio;
    s32 mode_b;
    f32 fog_density;
    f32 gamma;
    s32 mode_c;
    s32 mode_d;
    s32 mode_e;
} EgMenuRenderConfig;

typedef union EgMenuTaskIdParam {
    s32 *id_ptr;
    s32 raw_words[2];
} EgMenuTaskIdParam;

typedef struct EgMenuTaskExtended {
    EgMenuTaskUpdateCallback callback;
    s32 reserved_word;
    s16 slot_id;
    s16 sub_index;
    s32 field_state;
    EgMenuTaskIdParam id_param;
    EgMenuEntityFull *parent_entity;
    s32 max_count;
    s32 last_index;
    u8 active;
    u8 dirty;
    u8 pad_flag;
    u8 locked;
    u8 pad_pre_mode[0x04];
    s32 render_mode;
    s32 effect_zero;
    s32 effect_mode;
    s32 effect_bit;
    s32 effect_flag_c;
    EgMenuEffectDesc *effect_desc;
    s32 owner_id;
    s32 effect_flag_clear;
    s32 pad_effect;
    s16 effect_indices[EG_MENU_TASK_COUNT];
    u8 pad_post_indices[0x04];
    EgMenuVec4 vec_alt;
    EgMenuVec4 vec_base;
    u8 pad_tail_pre[0x10];
    u8 flag_cleared;
    u8 flag_active_ext;
    u8 pad_tail_extra[0x0E];
} EgMenuTaskExtended;

typedef struct EgMenuEntityOwnerView {
    EgMenuVec4 pos;
    EgMenuVec4 prev_pos;
    EgMenuVec4 vec_alt;
    u8 pad_body[0xE0];
    EgMenuViewportOwner *owner;
} EgMenuEntityOwnerView;

extern EgMenuTableSlot g_egmenu_asset_table_a[EG_MENU_ASSET_TABLE_A_COUNT];
extern EgMenuTableSlot g_egmenu_asset_table_b[EG_MENU_ASSET_TABLE_B_COUNT];
extern EgMenuTableSlot g_egmenu_effect_desc_table[EG_MENU_EFFECT_DESC_COUNT];
extern s32 g_egmenu_active_slot;
extern s32 g_egmenu_state_counter;
extern EgMenuRenderConfig g_egmenu_render_config;
extern f32 g_egmenu_step_float_lut[EG_MENU_STEP_LUT_COUNT];
extern f32 g_egmenu_default_scale;
extern EgMenuWorkBuffer g_egmenu_work_buffers[EG_MENU_WORK_BUFFER_COUNT];
extern EgMenuViewportEntry g_egboot_static_nodes_220[EG_MENU_VIEWPORT_COUNT];
extern EgMenuStage2State g_egfield_player_status;
extern EgMenuSubEntity g_egmenu_alt_sub_entities[EG_MENU_SUB_ENTITY_COUNT];
extern EgMenuViewportEntry *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern EgMenuStage3Entry *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern EgMenuTaskUpdateCallback g_egmenu_effect_task_cb;

extern void EgEquip_SetPrimaryCrestFlag(s32 viewport_id);
extern s32 EgEquip_TestSphereSegmentMeshB(void *entry, EgMenuVec4 *delta_a, EgMenuVec4 *delta_b, EgMenuVec4 *out_vec, f32 depth);
extern s32 EgEquip_EvaluateAttackHit(EgMenuDrawPacketFull *packet, EgMenuStage3Entry *entry);

u8 *EgMenu_InitAssetTables(u8 *cursor, s32 table_type);
void EgMenu_ResetAllState(void);
void EgMenu_CleanupTasksByActiveId(s32 target_active);
s32 EgMenu_SpawnEffectTask(s32 unused_arg, s32 mode_param, s32 *id_ptr, EgMenuEntityFull *parent_entity);

#endif /* EG_MENU_DRAW_PACKET_ASSET_H */
