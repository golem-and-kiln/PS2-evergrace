#ifndef EG_WORLD_TASK_ITEM_SLOT_H
#define EG_WORLD_TASK_ITEM_SLOT_H

#include "common.h"
#include <math.h>
#include <string.h>

typedef struct EgWorldW7Vec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW7Vec3;

typedef struct EgWorldW7Matrix4 {
    f32 m[4][4];
} EgWorldW7Matrix4;

typedef struct EgWorldW7Quad16 {
    s32 words[4];
} EgWorldW7Quad16;

typedef struct EgWorldW7Mesh32 {
    f32 values[8];
} EgWorldW7Mesh32;

typedef struct EgWorldW7TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    s8 active_flag;
    s8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW7TaskHeader;

typedef struct EgWorldW7IconWidget {
    EgWorldW7TaskHeader header;
    s32 reserved_10[4];
    s8 active_sub_flag;
    s8 reserved_21[3];
    s32 reserved_24[7];
    s32 anim_state;
} EgWorldW7IconWidget;

typedef struct EgWorldW7ArrowTask {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x1C];
    s8 active_sub_flag;
    u8 reserved_2d[3];
} EgWorldW7ArrowTask;

typedef struct EgWorldW7GridSlot {
    EgWorldW7TaskHeader header;
    EgWorldW7IconWidget *icon_widget;
    EgWorldW7TaskHeader *sub_14;
    EgWorldW7TaskHeader *sub_18;
    EgWorldW7TaskHeader *sub_1c;
    s32 reserved_20[2];
    s32 item_index;
    s32 reserved_2c;
    s32 pos_y;
    s32 reserved_34;
    s8 selected_flag;
    s8 fade_dir;
    s8 reserved_3a[2];
} EgWorldW7GridSlot;

typedef struct EgWorldW7DetailPanel {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x3C];
    s32 ready_count;
    u8 reserved_50[0x35];
    s8 finish_flag;
    u8 reserved_86[0x0F];
    s8 ready_flag;
    u8 reserved_96[0x3A];
    s8 equip_ready_flag;
} EgWorldW7DetailPanel;

typedef struct EgWorldW7ItemGridBody {
    EgWorldW7GridSlot *slots[15];
    EgWorldW7DetailPanel *detail_panel;
    EgWorldW7IconWidget *bg_box;
    EgWorldW7ArrowTask *up_arrow;
    EgWorldW7ArrowTask *down_arrow;
    s32 reserved_4c;
    s32 base_x;
    s32 base_y;
    s32 step_x;
    s32 row_height;
    s32 selected_slot;
    s32 scroll_offset;
    s32 param_68;
    s8 state;
    s8 reserved_6d[3];
} EgWorldW7ItemGridBody;

typedef struct EgWorldW7ItemGridTask {
    EgWorldW7TaskHeader header;
    EgWorldW7ItemGridBody body;
} EgWorldW7ItemGridTask;

typedef struct EgWorldW7EquipGridBody {
    EgWorldW7GridSlot *slots[15];
    EgWorldW7DetailPanel *detail_panel;
    EgWorldW7IconWidget *bg_box;
    EgWorldW7ArrowTask *up_arrow;
    EgWorldW7ArrowTask *down_arrow;
    s32 reserved_4c;
    s32 category_a;
    s32 category_b;
    s32 base_x;
    s32 base_y;
    s32 step_x;
    s32 row_height;
    s32 selected_slot;
    s32 scroll_offset;
    s32 param_70;
    s8 state;
    s8 reserved_75[3];
} EgWorldW7EquipGridBody;

typedef struct EgWorldW7EquipGridTask {
    EgWorldW7TaskHeader header;
    EgWorldW7EquipGridBody body;
} EgWorldW7EquipGridTask;

typedef struct EgWorldW7EquipCatEntry {
    s32 item_count;
    s32 item_ids[99];
} EgWorldW7EquipCatEntry;

typedef struct EgWorldW7GridMenuWidget {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x1C];
    s8 exit_flag;
    u8 reserved_2d[3];
} EgWorldW7GridMenuWidget;

typedef struct EgWorldW7TextureBank {
    s32 reserved_00;
    s32 entry_count;
} EgWorldW7TextureBank;

typedef struct EgWorldW7RecordPool {
    u32 raw_words[4];
} EgWorldW7RecordPool;

typedef struct EgWorldW7EnvMatrices {
    u8 reserved_00[0xD0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} EgWorldW7EnvMatrices;

typedef struct EgWorldW7ChannelSlot {
    EgWorldW7Vec3 pos;
    void *pos_ptr;
    u8 *bank_ptr;
    s32 max_dist;
    s32 prev_dist;
    f32 phase;
    u32 flags;
    u16 base_pitch;
    s16 timer;
    s8 note;
    s8 program;
    s8 volume;
    s8 mode;
} EgWorldW7ChannelSlot;

typedef struct EgWorldW7ConfirmTextTask {
    EgWorldW7TaskHeader header;
    s32 ready_flag;
    s32 step_delay;
    s32 reserved_18;
    s32 anim_state;
    s8 highlight_flag;
    s8 active_sub_flag;
    s8 reserved_22[2];
} EgWorldW7ConfirmTextTask;

typedef struct EgWorldW7ConfirmBoxTask {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x18];
    s32 highlight_flag;
    s8 active_sub_flag;
    s8 reserved_2d[3];
} EgWorldW7ConfirmBoxTask;

typedef struct EgWorldW7ConfirmArrowTask {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x10];
    s8 active_sub_flag;
    s8 reserved_21[3];
} EgWorldW7ConfirmArrowTask;

typedef struct EgWorldW7ConfirmParentTask {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x10];
    s32 pos_x;
    s32 pos_y;
    u8 reserved_28[0x18];
    s32 anim_state;
} EgWorldW7ConfirmParentTask;

typedef struct EgWorldW7ConfirmBody {
    EgWorldW7ConfirmParentTask *parent_task;
    EgWorldW7ConfirmBoxTask *yes_box;
    EgWorldW7ConfirmBoxTask *no_box;
    EgWorldW7ConfirmBoxTask *prompt_box;
    EgWorldW7ConfirmTextTask *yes_text;
    EgWorldW7ConfirmTextTask *no_text;
    EgWorldW7ConfirmArrowTask *arrow_pair;
    s32 cursor_choice;
    s8 state;
    s8 init_flag;
    s8 reserved_22[2];
} EgWorldW7ConfirmBody;

typedef struct EgWorldW7ConfirmTask {
    EgWorldW7TaskHeader header;
    EgWorldW7ConfirmBody body;
} EgWorldW7ConfirmTask;

typedef struct EgWorldW7SortGridItem {
    EgWorldW7TaskHeader header;
    u8 reserved_10[0x10];
    s8 highlight_flag;
    s8 reserved_21[3];
} EgWorldW7SortGridItem;

typedef struct EgWorldW7SortParentBody {
    void *reset_arg;
    u8 reserved_04[0x14];
    EgWorldW7TaskHeader *arrow_widget;
    u8 sort_category;
    u8 reserved_1d[3];
    s8 sub_state;
    s8 init_flag;
    s8 reserved_22[2];
} EgWorldW7SortParentBody;

typedef struct EgWorldW7SortParentTask {
    EgWorldW7TaskHeader header;
    EgWorldW7SortParentBody body;
} EgWorldW7SortParentTask;

typedef struct EgWorldW7SortBody {
    void *reserved_00[4];
    EgWorldW7SortGridItem *items[5];
    EgWorldW7SortParentTask *parent_task;
    EgWorldW7TaskHeader *label_a;
    EgWorldW7TaskHeader *label_b;
    EgWorldW7DetailPanel *sub_grid;
    EgWorldW7SortGridItem *bg_widget;
    s32 cursor_index;
    s8 done_flag;
    s8 sort_category;
    s8 reserved_3e[2];
} EgWorldW7SortBody;

typedef struct EgWorldW7SortTask {
    EgWorldW7TaskHeader header;
    EgWorldW7SortBody body;
} EgWorldW7SortTask;

typedef struct EgWorldW7ShopMenu {
    u8 state;
    u8 prev_choice;
    u8 mode;
    u8 card_flag;
    u8 cursor;
    u8 reserved_05;
    u8 sub_state;
    u8 confirm_choice;
    u8 reserved_08;
    u8 item_count;
    u8 reserved_0a[5];
    u8 clear_flag;
    u8 reserved_10;
    u8 scroll_top;
    u8 extra_count;
    u8 reserved_13;
    u8 validate_flag;
} EgWorldW7ShopMenu;

typedef struct EgWorldW7McPortInfo {
    u32 flags;
    u8 reserved_04[0x34];
} EgWorldW7McPortInfo;

typedef struct EgWorldW7InventoryBlock {
    u8 reserved_00[3];
    u8 item_category_byte;
    u8 reserved_04[7];
    u8 skill_ids[3];
    u16 stat_base[5];
    u8 reserved_18[0x28];
    u16 attr_a;
    u16 attr_b;
    u16 attr_flags_and_b[7];
    u8 reserved_52[6];
    s32 desc_text_id;
} EgWorldW7InventoryBlock;

typedef struct EgWorldW7MeshNode {
    s32 reserved_00;
    s32 reserved_04;
    f32 params[6];
} EgWorldW7MeshNode;

typedef struct EgWorldW7MeshHolder {
    s32 reserved_00;
    s32 reserved_04;
    EgWorldW7MeshNode *node;
} EgWorldW7MeshHolder;

typedef struct EgWorldW7MeshContext {
    u8 reserved_00[0x110];
    EgWorldW7MeshHolder *mesh_holder;
    u8 reserved_114[0x0C];
    u8 *vif_dst;
} EgWorldW7MeshContext;

typedef struct EgWorldW7DetailParentBox {
    u8 reserved_00[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 width;
    s32 height;
    s32 reserved_30[4];
    s32 ready_flag;
} EgWorldW7DetailParentBox;

typedef struct EgWorldW7DetailParentTask {
    EgWorldW7TaskHeader header;
    EgWorldW7DetailParentBox *box;
    void *quad_task;
} EgWorldW7DetailParentTask;

typedef struct EgWorldW7DetailPreviewBody {
    EgWorldW7DetailParentTask *parent_task;
    void *reserved_04;
    void *desc_box;
    void *name_box;
    void *skill_header_box;
    void *skill_boxes[3];
    void *reserved_20;
    void *cat_box;
    void *stat_icons[5];
    void *stat_values[5];
    void *header_icon_a;
    void *header_icon_b;
    void *attr_icons[7];
    void *attr_values_a[7];
    void *attr_values_b[7];
    void *arrow_pair;
    s32 reserved_b0;
    s32 category_a;
    s32 category_b;
    s32 item_index;
} EgWorldW7DetailPreviewBody;

typedef struct EgWorldW7DetailPreviewTask {
    EgWorldW7TaskHeader header;
    EgWorldW7DetailPreviewBody body;
} EgWorldW7DetailPreviewTask;

typedef struct EgWorldW7DetailUvRow {
    s32 values[5];
} EgWorldW7DetailUvRow;

typedef struct EgWorldW7DetailUvTable {
    EgWorldW7DetailUvRow rows[14];
} EgWorldW7DetailUvTable;

typedef struct EgWorldW7ConfirmLabelPreset {
    s32 param_a;
    s32 param_b;
    s32 param_c;
    s32 param_d;
    s32 param_e;
    s32 param_f;
    s32 param_g;
    s32 reserved_1c;
} EgWorldW7ConfirmLabelPreset;

extern u8 g_eganim_list_entry_count;
extern EgWorldW7TextureBank *g_eganim_texture_bank;
extern u32 g_egcore_draw_pool_cursor;
extern void *g_eganim_slot_list[];
extern u8 g_eganim_icon_lookup[256];
extern u32 g_egequip_default_state_id;
extern void *g_egscript_vram_texture_handles[6];
extern u8 g_egcombat_color_slots[8];
extern s32 g_egfield_warp_sound_handle;
extern EgWorldW7EquipCatEntry g_egworld_w7_equip_cat_table[][5];
extern EgWorldW7Vec3 g_egfield_spawn_pos;
extern EgWorldW7Matrix4 g_egfield_identity_matrix;
extern EgWorldW7EnvMatrices g_egfield_env_matrices;
extern EgWorldW7ChannelSlot g_egworld_channel_slots[64];
extern EgWorldW7Matrix4 g_egworld_w7_sound_matrix;
extern f32 g_egworld_w7_sound_phase_step;
extern f32 g_egworld_w7_rad_to_steps;
extern f32 g_egworld_w7_phase_wrap_limit;
extern f32 g_egworld_w7_phase_wrap_sub;
extern s32 g_egworld_w7_rpc_state;
extern EgWorldW7McPortInfo g_egworld_mc_port_info[];
extern EgWorldW7ConfirmLabelPreset g_egworld_w7_confirm_label_presets[2];
extern u8 g_egworld_shop_tab_presets[];
extern EgWorldW7ConfirmLabelPreset g_egworld_w7_detail_box_presets[];
extern u8 g_egworld_w7_detail_uv_table[0x118];
extern EgWorldW7Vec3 g_egworld_w7_detail_rot_vec;
extern EgWorldW7InventoryBlock *g_egscript_inventory_blocks[];
extern EgWorldW7MeshContext g_egworld_w7_mesh_ctx;
extern u8 g_egboot_vif_init_block_a[0x40];
extern u8 g_egboot_vif_init_block_b[0x40];
extern u8 *g_egworld_w7_equip_text_bank;

extern s32 EgWorld_GetSlotFlagBit(s32 bit_index);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 EgWorld_InitRecordPool(EgWorldW7RecordPool *records);
extern void *EgAnim_CreateGridMenuWidget(s32 mode);
extern void FlushCache(s32 mode);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgWorld_AdjustFadeBanks(void);
extern void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
extern void EgBoot_SetGsClamp(s32 reg, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv);
extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s4);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgWorld_ProcessRecordPoolTasks(void);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void TaskNode_ResetTransform(void *task);
extern void *EgAnim_CreateDetailPanel(s32 panel_mode, s32 slot_index);
extern void *EgAnim_CreateDetailSpriteWidget(s32 slot_index, s32 pos_x, s32 pos_y, s32 a3, s32 t0, s32 t1);
extern void GifDma_SendDefaultChain(void);
extern void EgWorld_StartFadeOut(void *task);
extern u32 GlobalFlag_TestBitMask(s32 bit_index);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgWorld_FinishGroupWait6D(void *task);
extern void EgWorld_FinishGroupWait75(void *task);
extern void *EgWorld_CreateItemPreviewTask(s32 item_sub_id, s32 item_category, s32 item_index);
extern void *EgWorld_CreateGridSlotTask(s32 cat_a, s32 cat_b, s32 idx, s32 x, s32 y, s32 t1, s32 t2, s32 t3);
extern s32 EgUtil_ValidateCardIndex(s32 bank, s32 slot, u32 index);
extern void *EgWorld_CreateMenuBoxTask(s32 param_a, s32 param_b, s32 param_c, s32 param_d, s32 param_e, s32 param_f, s32 param_g);
extern void *EgWorld_CreateBobbingArrowTask(const u64 *a0, const s32 *a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2, s32 t3, u32 s0, u32 s1);
extern void *EgWorld_CreateSliderBarTask(const u64 *a0, const s32 *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, u32 t3, s32 s0);
extern void *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);
extern void *EgWorld_CreateEquipDetailPanel(s32 sort_category, s32 cursor_index);
extern s32 EgStage_StepEquipPreviewLoad(s32 mode);
extern s32 EgScript_GetGroupSlotByte04(s32 cat_a, s32 cat_b, s32 item_idx);
extern void EgScript_SelectRenderSlot(s32 slot_index);
extern void *EgWorld_CreateParticleQuadTask(s32 slot_param, const EgWorldW7Quad16 *tex_pair, const EgWorldW7Mesh32 *mesh_desc, const EgWorldW7Vec3 *pos_a, const EgWorldW7Vec3 *pos_b, f32 scale);
extern void *EgWorld_CreateMenuSpriteTask(const u64 *header_desc, const s32 *uv_params, s32 pos_x, s32 pos_y, s32 alpha, u32 tint_rgb, u32 layer_flags);
extern void *EgWorld_CreateStatBarTask(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0, s32 s1);
extern void EgWorld_UpdatePanelPairCleanup(void *task);
extern void sceVu0TransMatrix(EgWorldW7Matrix4 *dst, const EgWorldW7Matrix4 *src, const EgWorldW7Vec3 *vec);
extern void sceVu0RotMatrixZ(EgWorldW7Matrix4 *dst, const EgWorldW7Matrix4 *src, f32 angle);
extern void sceVu0RotMatrixX(EgWorldW7Matrix4 *dst, const EgWorldW7Matrix4 *src, f32 angle);
extern void sceVu0RotMatrixY(EgWorldW7Matrix4 *dst, const EgWorldW7Matrix4 *src, f32 angle);
extern void sceVu0ApplyMatrix(EgWorldW7Vec3 *dst, const EgWorldW7Matrix4 *mat, const void *src);
extern f32 CRT__cosf(f32 x);
extern s64 __divdi3(s64 num, s64 den);
extern s32 EgUtil_ReleaseSoundVoice(s32 channel);
extern s32 EgUtil_InitSoundVoice(s32 ch, s32 note_base, s32 ch_low, s32 note, s32 prog, s32 vol, s32 pitch, s32 pan);
extern s32 EgUtil_SendVoiceCmd(s32 cmd, s32 ch, s32 val);
extern s32 EgUtil_FlushSoundCmdBuffer(void);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);

static inline EgWorldW7RecordPool *eg_w7_record_pool_from_addr(u32 addr) {
    return (EgWorldW7RecordPool *)(uintptr_t)addr;
}

static inline EgWorldW7GridMenuWidget *eg_w7_as_grid_menu_widget(void *ptr) {
    return (EgWorldW7GridMenuWidget *)ptr;
}

static inline EgWorldW7DetailPanel *eg_w7_as_detail_panel(void *ptr) {
    return (EgWorldW7DetailPanel *)ptr;
}

static inline EgWorldW7GridSlot *eg_w7_as_grid_slot(void *ptr) {
    return (EgWorldW7GridSlot *)ptr;
}

static inline EgWorldW7ConfirmBoxTask *eg_w7_as_confirm_box(void *ptr) {
    return (EgWorldW7ConfirmBoxTask *)ptr;
}

static inline EgWorldW7ConfirmTextTask *eg_w7_as_confirm_text(void *ptr) {
    return (EgWorldW7ConfirmTextTask *)ptr;
}

static inline EgWorldW7ConfirmArrowTask *eg_w7_as_confirm_arrow(void *ptr) {
    return (EgWorldW7ConfirmArrowTask *)ptr;
}

static inline s32 eg_w7_is_dir_repeat_7(u8 val) {
    return (val == 1U) || (val >= 0x18U && (val & 7U) == 0U);
}

static inline s32 eg_w7_is_dir_repeat_3(u8 val) {
    return (val == 1U) || (val >= 0x1FU && (val & 3U) == 0U);
}

static inline const u64 *eg_w7_preset_u64_ptr(const u8 *base, s32 byte_offset) {
    return (const u64 *)(base + byte_offset);
}

static inline const s32 *eg_w7_preset_s32_ptr(const u8 *base, s32 byte_offset) {
    return (const s32 *)(base + byte_offset);
}

static inline s32 eg_w7_ptr_as_s32(const void *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline EgWorldW7InventoryBlock *eg_w7_get_inventory_block(s32 cat_a, s32 cat_b, s32 item_idx) {
    s32 linear = (cat_b * 0x64) + item_idx;
    if (linear < 0) {
        return g_egscript_inventory_blocks[cat_a];
    }
    return g_egscript_inventory_blocks[cat_a + (linear * 2)];
}

static inline s32 eg_w7_get_equip_text_id(const u8 *text_bank, s32 cat_a, s32 cat_b, s32 item_idx) {
    s32 entry_off = 0x10 + (((cat_a * 500) + (cat_b * 100) + item_idx) * 8);
    s32 rel_off = *(const s32 *)(text_bank + entry_off);
    return (s32)(uintptr_t)(text_bank + rel_off);
}

static inline s32 eg_w7_get_skill_desc_id(s32 cat_a, s32 skill_id) {
    EgWorldW7InventoryBlock *blk = g_egscript_inventory_blocks[cat_a + ((skill_id + 0x2BC) * 2)];
    return blk->desc_text_id;
}

static inline s16 eg_w7_get_bank_note_base(const u8 *bank_ptr) {
    return *(const s16 *)(bank_ptr + 8);
}

static inline EgWorldW7DetailPreviewTask *eg_w7_as_detail_preview_task(void *ptr) {
    return (EgWorldW7DetailPreviewTask *)ptr;
}

static inline void eg_w7_set_task_callback(EgWorldW7TaskHeader *hdr, void (*fn)(void *)) {
    hdr->callback = (void *)fn;
}

void EgWorld_RunSelectMenuLoop(s32 mode);
void EgWorld_UpdateItemSlotGridTask(EgWorldW7ItemGridTask *task);
void EgWorld_UpdateEquipSlotGridTask(EgWorldW7EquipGridTask *task);
void EgWorld_InitItemDetailPreview(EgWorldW7DetailPreviewTask *task);
void EgWorld_UpdateConfirmDialogTask(EgWorldW7ConfirmTask *task);
void EgWorld_UpdateSortDialogTask(EgWorldW7SortTask *task);
void EgWorld_UpdateShopMenuState(EgWorldW7ShopMenu *menu);
void EgWorld_UpdateSoundChannels(void);

#endif /* EG_WORLD_TASK_ITEM_SLOT_H */
