#ifndef EG_MENU_INPUT_EQUIPMENT_DRAW_H
#define EG_MENU_INPUT_EQUIPMENT_DRAW_H

#include <string.h>
#include "common.h"

#define EGMENU_W6_PAD_REPEAT_MIN 0x1FU
#define EGMENU_W6_SLOT_COUNT 5
#define EGMENU_W6_PANEL_ITEM_COUNT 9
#define EGMENU_W6_EQUIP_LOCK_TICKS 0x24U
#define EGMENU_W6_PREVIEW_PHASE_MOD 0x14DU
#define EGMENU_W6_GLOW_PHASE_MOD 0x58U
#define EGMENU_W6_HUD_ANIM_MOD 0x708U
#define EGMENU_W6_TRANSITION_WIDTH 0x280
#define EGMENU_W6_SCREEN_OFF_X 0x6C0
#define EGMENU_W6_SCREEN_OFF_Y 0x790
#define EGMENU_W6_GIF_BUF_BYTES 0x1800U

typedef struct EgMenuW6SpriteQword {
    u32 w[4];
} EgMenuW6SpriteQword;

typedef struct EgMenuW6RenderData {
    u32 words[28];
    f32 color[3];
    u32 pad_7c;
} EgMenuW6RenderData;

typedef struct EgMenuW6HighlightCtrl {
    u32 pad_00[4];
    f32 intensity;
} EgMenuW6HighlightCtrl;

typedef struct EgMenuW6RigPart {
    u8 pad_00[0x30];
    void *tex_data;
} EgMenuW6RigPart;

typedef struct EgMenuW6EntityBody {
    f32 x;
    f32 y;
    f32 z;
    u32 pad_0c;
    u32 pad_10[4];
    u32 pad_20;
    f32 scale;
    u32 pad_28[2];
    u32 pad_30[4];
    u32 pad_40[8];
} EgMenuW6EntityBody;

typedef struct EgMenuW6EntityNode {
    EgMenuW6EntityBody body;
    u8 pad_60[0xA0];
    EgMenuW6SpriteQword q100;
    EgMenuW6RigPart *rig_part;
    u32 pad_114[2];
    EgMenuW6HighlightCtrl *highlight_ctrl;
    EgMenuW6RenderData *render_data;
    u32 pad_124[3];
    void (*draw_cb)(void);
    u32 pad_134[7];
} EgMenuW6EntityNode;

typedef struct EgMenuW6Panel400 {
    u8 pad_00[8];
    u8 state;
    u8 alpha;
    s16 val_0a;
    s16 val_0c;
    s16 val_0e;
    u8 pad_10[2];
    u8 pos_y;
    u8 pad_13;
    const char *msg_ptr;
    u8 pad_18;
    u8 cursor_index;
    u8 toggle_flag;
    u8 pad_1b;
} EgMenuW6Panel400;

typedef struct EgMenuW6EquipState {
    u8 pad_00[9];
    u8 dirty;
    u8 slot_category;
    u8 slot_anim_timers[5];
    u8 step;
    u8 item_index;
    u8 cursor_row;
    u8 side_sel;
    u8 pad_14;
    u8 fade_wait;
    u8 scroll_offset;
    u8 scroll_dir;
} EgMenuW6EquipState;

typedef struct EgMenuW6ItemState {
    u8 pad_00[8];
    u8 max_count;
    u8 slot_ids[30];
    u8 item_ids[15];
    u8 selected_row;
    u8 scroll_pos;
    u8 pad_38;
    u8 fade_wait;
    u8 pad_3a[2];
} EgMenuW6ItemState;

typedef struct EgMenuW6SubMenu {
    f32 preview_x;
    f32 preview_y;
    f32 preview_z;
    u32 pad_0c[6];
    f32 preview_scale;
    u8 pad_28[0x1E8];
    EgMenuW6RenderData preview_render_data;
    u8 pad_290[0x101];
    u8 phase;
    u8 repeat_state;
    u8 pad_393[2];
    u8 lock_timer;
    s16 preview_angle;
    u8 primary_box_state_398;
    u8 pad_399[0x0F];
    u8 secondary_box_state_3a8;
    u8 pad_3a9[0x1D];
    u8 slot_active_3c6;
    u8 slot_valid[5];
    u8 pad_3cc[0x12];
    u8 active_side_3de;
    u8 equip_changed;
    u8 pad_3e0[0x20];
    EgMenuW6Panel400 panel;
    EgMenuW6EquipState equip;
    u8 pad_434[0x3C];
    EgMenuW6ItemState item;
} EgMenuW6SubMenu;

typedef struct EgMenuW6SideSlots {
    u8 category_slots[8];
} EgMenuW6SideSlots;

typedef struct EgMenuW6PartyStatus {
    u32 active_side;
    u8 pad_04[0x78];
    EgMenuW6SideSlots side_slots[2];
} EgMenuW6PartyStatus;

typedef struct EgMenuW6InventoryBlock {
    u8 pad_00[0x5C];
    const char *desc;
} EgMenuW6InventoryBlock;

typedef struct EgMenuW6PadSlot {
    u8 primary_levels[10];
    u8 secondary_levels[6];
    u8 reserved_bytes[64];
} EgMenuW6PadSlot;

typedef struct EgMenuW6HudOverlay {
    u8 pad_00[0x13];
    u8 item_slots[2];
    u8 pad_15[5];
    u16 equip_timers[8];
} EgMenuW6HudOverlay;

typedef struct EgMenuW6DisplayEnv {
    u8 pad_00[0x70];
    u64 dispfb1;
    u8 pad_78[0x168];
    u64 dispfb2;
} EgMenuW6DisplayEnv;

typedef struct EgMenuW6StageWorkA {
    u8 pad_00[0x30];
    f32 scroll_x;
} EgMenuW6StageWorkA;

typedef struct EgMenuW6GsUploadEntry {
    u8 pad_00;
    u8 height;
    s8 width;
    u8 depth_level;
    s16 x;
    s16 y;
} EgMenuW6GsUploadEntry;

_Static_assert(sizeof(EgMenuW6SpriteQword) == 0x10, "EgMenuW6SpriteQword size");
_Static_assert(sizeof(EgMenuW6RenderData) == 0x80, "EgMenuW6RenderData size");
_Static_assert(sizeof(EgMenuW6EntityBody) == 0x60, "EgMenuW6EntityBody size");
_Static_assert(sizeof(EgMenuW6EquipState) == 0x18, "EgMenuW6EquipState size");
_Static_assert(sizeof(EgMenuW6ItemState) == 0x3C, "EgMenuW6ItemState size");
_Static_assert(sizeof(EgMenuW6HudOverlay) == 0x2A, "EgMenuW6HudOverlay size");
_Static_assert(sizeof(EgMenuW6GsUploadEntry) == 0x08, "EgMenuW6GsUploadEntry size");

extern s32 g_egfield_warp_sound_handle;
extern EgMenuW6PadSlot g_egcombat_color_slots[];
extern EgMenuW6PartyStatus g_egcore_party_status;
extern EgMenuW6InventoryBlock *g_egscript_inventory_blocks[8][100][2];
extern EgMenuW6HudOverlay g_egcore_hud_overlay;
extern u32 g_egequip_default_state_id;
extern EgMenuW6EntityNode g_egfield_spawn_pos;
extern EgMenuW6EntityNode g_egfield_equip_slots[11];
extern void *g_egscript_vram_texture_handles[6];
extern EgMenuW6SubMenu g_egcombat_submenu;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern s32 g_egcore_display_env_flag;
extern EgMenuW6DisplayEnv g_egcore_display_env;
extern f32 g_egboot_screen_offset_x;
extern f32 g_egboot_screen_offset_y;
extern EgMenuW6StageWorkA g_egfield_stage_work_a;
extern u8 g_egscript_gs_upload_state;
extern s32 g_egscript_gs_upload_pending;

extern EgMenuW6SpriteQword g_egmenu_w6_transition_uvs[4];
extern const char g_egmenu_w6_load_label[];
extern EgMenuW6SpriteQword g_egmenu_w6_upload_rgba_qword;
extern EgMenuW6SpriteQword g_egmenu_w6_fade_color_qword;
extern s32 g_egmenu_w6_equip_slot_order[5];
extern f32 g_egmenu_w6_dim_intensity_a;
extern f32 g_egmenu_w6_dim_intensity_b;
extern f32 g_egmenu_w6_head_preview_scale;
extern s32 g_egmenu_w6_transition_scroll;
extern EgMenuW6GsUploadEntry *g_egmenu_w6_gs_upload_entries;
extern void *g_egmenu_w6_equip_bg_tex;

extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number);
extern s32 EgScript_StepActiveSlotItemId(s32 side_flag, s32 limit, s32 current_index, s32 direction);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 target_value, s32 mode);
extern void EgCombat_InitTextBox(u8 *slot, s32 x, s32 y, s32 flags, const char *text);
extern void EgMenu_ResetPlayerRigEffects(void);
extern s32 FadeSlot_Allocate(u32 channel_id, u32 fade_mode, u32 duration);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgScript_InitOverlayState(s32 show_alpha);
extern const char *StringTable_GetEntry(s32 category, s32 string_index);
extern f32 sinf(f32 angle);
extern void EgField_UpdateSkyMatrices(void);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void GifDma_SendDefaultChain(void);
extern void EgBoot_DispatchNodeRender(EgMenuW6EntityNode *node, s32 mode, void (*callback)(void));
extern void EgBoot_UpdateNodeTransformPiZXY(void);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_SubmitMeshGifAlpha(void);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset);
extern u32 EgAnim_LookupMappingId(const u16 *target_key, s32 slot_index);
extern void EgBoot_DrawCenterFadeOverlay(s32 param_a, s32 param_b, s32 param_c);
extern EgMenuW6SpriteQword *EgBoot_AppendSpriteGifQuad(
    EgMenuW6SpriteQword *out_pkt,
    const EgMenuW6SpriteQword *uv_pair,
    const EgMenuW6SpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void sceGsSyncPath(s32 mode, s32 timeout);

static inline EgMenuW6SpriteQword *egmenu_w6_gif_qword_buf(u32 idx) {
    return (EgMenuW6SpriteQword *)(void *)g_egcore_gif_buffers[idx];
}

static inline EgMenuW6SpriteQword *egmenu_w6_u32_to_qword(u32 *ptr) {
    return (EgMenuW6SpriteQword *)(void *)ptr;
}

static inline u32 *egmenu_w6_qword_to_u32(EgMenuW6SpriteQword *ptr) {
    return (u32 *)(void *)ptr;
}

static inline void egmenu_w6_write_qword_u64(EgMenuW6SpriteQword *qword, u64 lo, u64 hi) {
    qword->w[0] = (u32)lo;
    qword->w[1] = (u32)(lo >> 32);
    qword->w[2] = (u32)hi;
    qword->w[3] = (u32)(hi >> 32);
}

static inline void egmenu_w6_write_qword_u32(EgMenuW6SpriteQword *qword, u32 w0, u32 w1, u32 w2, u32 w3) {
    qword->w[0] = w0;
    qword->w[1] = w1;
    qword->w[2] = w2;
    qword->w[3] = w3;
}

static inline void egmenu_w6_send_scratchpad(const EgMenuW6SpriteQword *base, const EgMenuW6SpriteQword *end) {
    u32 qwc = (u32)(((uintptr_t)end - (uintptr_t)base) >> 4);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base, qwc);
}

static inline s32 egmenu_w6_rem_qwords(const EgMenuW6SpriteQword *base, const EgMenuW6SpriteQword *cur) {
    return (s32)((uintptr_t)base - ((uintptr_t)cur - EGMENU_W6_GIF_BUF_BYTES)) >> 4;
}

static inline void egmenu_w6_toggle_gif_buffer(void) {
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

static inline s32 egmenu_w6_pad_repeat(u8 val) {
    return (val == 1U) || ((val >= EGMENU_W6_PAD_REPEAT_MIN) && ((val & 3U) == 0U));
}

void EgMenu_DrawTransitionScreen(s32 mode);
void EgMenu_FlushPendingGsUploads(void);
void EgMenu_UploadVramTextures(u32 mask);
void EgMenu_RenderEquipPreview(EgMenuW6SubMenu *submenu);
void EgMenu_UpdateConfigPanelInput(EgMenuW6SubMenu *submenu);
void EgMenu_UpdateEquipmentInput(EgMenuW6SubMenu *submenu);
void EgMenu_StepEquipmentMenu(EgMenuW6SubMenu *submenu);
void EgMenu_UpdateItemMenuInput(EgMenuW6SubMenu *submenu);

#endif /* EG_MENU_INPUT_EQUIPMENT_DRAW_H */
