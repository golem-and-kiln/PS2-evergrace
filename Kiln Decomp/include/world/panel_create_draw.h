#ifndef EG_WORLD_PANEL_CREATE_DRAW_H
#define EG_WORLD_PANEL_CREATE_DRAW_H

#include "common.h"
#include <string.h>

typedef struct EgWorldW8TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    s8 active_flag;
    s8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW8TaskHeader;

typedef struct EgWorldW8RecordPool {
    u32 raw_words[4];
} EgWorldW8RecordPool;

typedef struct EgWorldW8EquipCatEntry {
    s32 item_count;
    s32 item_ids[99];
} EgWorldW8EquipCatEntry;

typedef struct EgWorldW8ShopMenuTask {
    EgWorldW8TaskHeader header;
    u8 reserved_10[0x3C];
    s8 exit_flag;
    u8 reserved_4d[3];
} EgWorldW8ShopMenuTask;

typedef struct EgWorldW8GridSlotBody {
    void *icon_widget;
    void *sub_04;
    void *sub_08;
    void *sub_0c;
    u64 tex0;
    s32 item_id;
    s32 pos_x;
    s32 pos_y;
    s32 layer_flags;
    s8 highlight_flag;
    s8 fade_dir;
    s8 reserved_2a[2];
} EgWorldW8GridSlotBody;

typedef struct EgWorldW8GridSlotTask {
    EgWorldW8TaskHeader header;
    EgWorldW8GridSlotBody body;
} EgWorldW8GridSlotTask;

typedef struct EgWorldW8EquipDetailBody {
    void *slots[15];
    s32 reserved_3c[4];
    EgWorldW8EquipCatEntry *cat_entry;
    s32 cat_a;
    s32 cat_b;
    s32 base_x;
    s32 base_y;
    s32 col_step_x;
    s32 row_step_y;
    s32 reserved_68;
    s32 reserved_6c;
    u32 layer_flags;
    s8 reserved_74;
    s8 reserved_75;
    s8 reserved_76[2];
} EgWorldW8EquipDetailBody;

typedef struct EgWorldW8EquipDetailTask {
    EgWorldW8TaskHeader header;
    EgWorldW8EquipDetailBody body;
} EgWorldW8EquipDetailTask;

typedef struct EgWorldW8MenuRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgWorldW8MenuRect;

typedef struct EgWorldW8QuadUv {
    s16 h;
    s16 w;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgWorldW8QuadUv;

typedef struct EgWorldW8ItemListParentBox {
    u8 reserved_00[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 height;
    s32 width;
    s32 reserved_30[4];
    s32 ready_flag;
} EgWorldW8ItemListParentBox;

typedef struct EgWorldW8ItemListBody {
    void *empty_box;
    void *arrow_pair;
    void *reserved_08;
    EgWorldW8ItemListParentBox *parent_box;
    void *tab_box_a;
    void *tab_box_b;
    void *tab_box_c;
    void *icon_widgets[10];
    s32 reserved_44[2];
    s32 cursor_index;
    s32 scroll_offset;
    s32 reserved_54;
    s32 mode;
} EgWorldW8ItemListBody;

typedef struct EgWorldW8ItemListTask {
    EgWorldW8TaskHeader header;
    EgWorldW8ItemListBody body;
} EgWorldW8ItemListTask;

typedef struct EgWorldW8DetailPreviewBody {
    void *parent_task;
    void *fade_task_a;
    void *desc_box;
    void *name_box;
    void *skill_header_box;
    void *skill_boxes[3];
    void *fade_task_b;
    void *cat_box;
    void *stat_icons[5];
    void *stat_values[5];
    void *header_icon_a;
    void *header_icon_b;
    void *attr_icons[7];
    void *attr_values_a[7];
    void *attr_values_b[7];
    void *arrow_pair;
} EgWorldW8DetailPreviewBody;

typedef struct EgWorldW8DetailPreviewTask {
    EgWorldW8TaskHeader header;
    EgWorldW8DetailPreviewBody body;
} EgWorldW8DetailPreviewTask;

extern void *g_egscript_inventory_blocks[];
extern EgWorldW8EquipCatEntry g_egworld_w7_equip_cat_table[][5];
extern u32 g_egcore_draw_pool_cursor;
extern void *g_egscript_vram_texture_handles[6];
extern u32 g_egequip_default_state_id;
extern u8 *g_egworld_w7_equip_text_bank;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern u8 g_eganim_icon_lookup[256];
extern u8 g_eganim_list_entry_count;
extern u8 g_egcombat_color_slots[8];
extern s32 g_egfield_warp_sound_handle;

extern u8 g_egworld_w8_empty_box_preset[0x20];
extern u8 g_egworld_w8_item_tab_presets[0x60];

extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 EgWorld_InitRecordPool(EgWorldW8RecordPool *records);
extern EgWorldW8ShopMenuTask *EgWorld_CreateShopMenuTask(void);
extern void FlushCache(s32 mode);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgWorld_AdjustFadeBanks(void);
extern void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
extern void EgBoot_SetGsClamp(s32 reg, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv);
extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s4);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgWorld_ProcessRecordPoolTasks(void);
extern void EgWorld_UpdateSoundChannels(void);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);

extern void *PoolAlpha_AllocSlot(void);
extern void *EgWorld_CreateWindowRectTask(const s32 *rect, u32 color_a, u32 color_b, u32 color_line, s32 z_val);
extern s32 EgWorld_HasSlotItemValue(s32 cat_a, s32 cat_b, s32 item_id);
extern void *EgField_UploadTexAndClut(void *tex_ptr);
extern void TaskNode_ResetTransform(void *task);
extern void EgWorld_InitSlotFocusTask(void *task);

extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaShadedColorRect(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);

extern void *EgWorld_CreateMenuBoxTask(s32 param_a, s32 param_b, s32 param_c, s32 param_d, s32 param_e, s32 param_f, s32 param_g);
extern void *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);
extern void *EgWorld_CreateBobbingArrowTask(const u64 *header_desc, const s32 *uv_params, s32 pos_x, s32 pos_y, s32 param_a, void *cursor_ptr, s32 param_b, s32 alpha, u32 tint_rgb, u32 layer_flags);
extern u32 GlobalFlag_TestBitMask(s32 bit_index);
extern void *EgAnim_CreateIconWidget(s32 row_index, s32 item_index);
extern void EgWorld_UpdateEquipGridScroll(void *task);

extern void EgWorld_StartFadeOut(void *task);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgWorld_FinishPanelPairTask(void *task);

extern void GifDma_SendDefaultChain(void);
extern void EgWorld_InitEquipSlotGridArrows(void *task);

static inline EgWorldW8RecordPool *eg_w8_record_pool_from_addr(u32 addr) {
    return (EgWorldW8RecordPool *)(uintptr_t)addr;
}

static inline EgWorldW8GridSlotTask *eg_w8_as_grid_slot(void *ptr) {
    return (EgWorldW8GridSlotTask *)ptr;
}

static inline EgWorldW8EquipDetailTask *eg_w8_as_equip_detail(void *ptr) {
    return (EgWorldW8EquipDetailTask *)ptr;
}

static inline void eg_w8_set_task_callback(EgWorldW8TaskHeader *hdr, void (*fn)(void *)) {
    hdr->callback = (void *)fn;
}

static inline s32 eg_w8_ptr_as_s32(const void *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline const u64 *eg_w8_preset_u64_ptr(const u8 *base, s32 byte_offset) {
    return (const u64 *)(base + byte_offset);
}

static inline const s32 *eg_w8_preset_s32_ptr(const u8 *base, s32 byte_offset) {
    return (const s32 *)(base + byte_offset);
}

static inline void eg_w8_set_header_active(void *ptr, s8 val) {
    EgWorldW8TaskHeader *hdr = (EgWorldW8TaskHeader *)ptr;
    hdr->active_flag = val;
}

static inline void eg_w8_set_header_visible(void *ptr, s8 val) {
    EgWorldW8TaskHeader *hdr = (EgWorldW8TaskHeader *)ptr;
    hdr->visible_flag = val;
}

static inline void eg_w8_set_arrow_active_sub(void *ptr, s8 val) {
    u8 *bytes = (u8 *)ptr;
    bytes[0x20] = (u8)val;
}

static inline void eg_w8_set_parent_active_sub(void *ptr, s8 val) {
    u8 *bytes = (u8 *)ptr;
    bytes[0x18] = (u8)val;
}

static inline void eg_w8_set_value_active_sub(void *ptr, s32 val) {
    u8 *bytes = (u8 *)ptr;
    memcpy(bytes + 0x40, &val, sizeof(val));
}

static inline void *eg_w8_get_equip_tex_ptr(u8 *text_bank, s32 cat_a, s32 cat_b, s32 item_id) {
    s32 entry_off = 0x10 + (((cat_a * 500) + (cat_b * 100) + item_id) * 8);
    s32 rel_off;
    memcpy(&rel_off, text_bank + entry_off + 4, sizeof(rel_off));
    return (void *)(text_bank + rel_off);
}

static inline void *eg_w8_get_default_tex_ptr(u8 *text_bank) {
    s32 rel_off;
    memcpy(&rel_off, text_bank + 4, sizeof(rel_off));
    return (void *)(text_bank + rel_off);
}

static inline void eg_w8_write_u64_at_10(void *ptr, u64 val) {
    u8 *bytes = (u8 *)ptr;
    memcpy(bytes + 0x10, &val, sizeof(val));
}

static inline void eg_w8_gif_write_u64(u32 *cursor, s32 word_idx, u64 val) {
    memcpy(&cursor[word_idx], &val, sizeof(val));
}

static inline void eg_w8_gif_write_f32(u32 *cursor, s32 word_idx, f32 val) {
    memcpy(&cursor[word_idx], &val, sizeof(val));
}

void EgWorld_RunShopMenuLoop(void);
void *EgWorld_CreateGridSlotTask(s32 cat_a, s32 cat_b, s32 slot_index, s32 pos_x, s32 pos_y, s32 highlight_flag, s32 init_mode, s32 layer_flags);
void EgWorld_DrawMenuBoxBorder(const EgWorldW8MenuRect *rect, s32 color_a, s32 color_b, s32 color_line, s32 z_val);
void EgWorld_InitItemListPanel(EgWorldW8ItemListTask *task);
void EgWorld_DrawTexturedQuad(const u64 *header_desc, const EgWorldW8QuadUv *uv, s32 pos_x, s32 pos_y, s32 alpha, s32 tint_rgb, s32 z_val);
void EgWorld_UpdatePanelPairCleanup(EgWorldW8DetailPreviewTask *task);
void *EgWorld_CreateEquipDetailPanel(s32 cat_a, s32 cat_b);

#endif /* EG_WORLD_PANEL_CREATE_DRAW_H */
