#ifndef EG_COMBAT_BOX_DRAW_FADE_H
#define EG_COMBAT_BOX_DRAW_FADE_H

#include <string.h>
#include "common.h"

typedef struct EgCombatW7Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCombatW7Vec4f;

typedef struct EgCombatW7Rect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgCombatW7Rect;

typedef struct EgCombatW7SpriteGlyph {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCombatW7SpriteGlyph;

typedef struct EgCombatW7TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} EgCombatW7TextBoxState;

typedef struct EgCombatW7RenderNode {
    void *callback;
    u8 reserved_04[4];
    u8 node_type;
    u8 reserved_09;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[12];
    s32 value_18;
    s32 value_1c;
    s32 alpha_20;
    s32 alpha_24;
    u8 reserved_28[24];
    s32 task_done;
} EgCombatW7RenderNode;

typedef struct EgCombatW7FadeSubTask {
    u8 reserved_00[0x10];
    EgCombatW7RenderNode *node;
    u8 reserved_14[0x18];
    s32 active_flag;
} EgCombatW7FadeSubTask;

typedef struct EgCombatW7FadeGridCtrl {
    void (*callback)(void);
    u8 reserved_04[7];
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgCombatW7RenderNode *header_node;
    EgCombatW7RenderNode *slot_nodes[5];
    EgCombatW7FadeSubTask *sub_task;
    s32 slot_count;
    s32 selected_idx;
    s32 prev_selected_idx;
    s32 pulse_tick;
    s32 mode;
    s32 close_flag;
} EgCombatW7FadeGridCtrl;

typedef struct EgCombatW7PanelLayout {
    u8 reserved_00[0x20];
    s32 base_x;
    s32 base_y;
    u8 reserved_28[0x14];
    s32 priority;
    s32 closed_flag;
} EgCombatW7PanelLayout;

typedef struct EgCombatW7EquipCompareCtrl {
    void (*callback)(void *ctrl);
    u8 reserved_04[0x0C];
    EgCombatW7PanelLayout *layout;
    EgCombatW7RenderNode *slot_nodes_14[5];
    EgCombatW7RenderNode *node_28;
    EgCombatW7RenderNode *node_2c;
    EgCombatW7RenderNode *slot_nodes_30[7];
    EgCombatW7RenderNode *slot_nodes_4c[5];
    EgCombatW7RenderNode *slot_nodes_60[7];
    EgCombatW7RenderNode *slot_nodes_7c[7];
    s32 item_a_id;
    s32 item_b_id;
    s32 close_flag;
} EgCombatW7EquipCompareCtrl;

typedef struct EgCombatW7StatusPanel {
    u8 reserved_00[0x30];
    s32 slot_mode;
} EgCombatW7StatusPanel;

typedef struct EgCombatW7PreviewSummary {
    u8 reserved_00[0x40];
    s32 selected_item;
} EgCombatW7PreviewSummary;

typedef struct EgCombatW7PreviewFadeCtrl {
    void (*callback)(void *ctrl);
    u8 reserved_04[0x10];
    EgCombatW7StatusPanel *status_panel;
    u8 reserved_18[8];
    EgCombatW7PreviewSummary *preview_summary;
    u8 reserved_24[0x30];
    s32 active_flag;
    s32 fade_step;
} EgCombatW7PreviewFadeCtrl;

typedef struct EgCombatW7DetailPanel {
    u8 reserved_00[0x24];
    s32 close_flag;
} EgCombatW7DetailPanel;

typedef struct EgCombatW7TargetListCtrl {
    u8 reserved_00[0x70];
    s32 scroll_idx;
    s32 reserved_74;
    s32 cursor_idx;
    s32 reserved_7c;
    s32 refresh_needed;
    s32 reserved_84;
    s32 close_requested;
} EgCombatW7TargetListCtrl;

typedef struct EgCombatW7TargetPreviewCtrl {
    void (*callback)(void *ctrl);
    u8 reserved_04[0x0C];
    EgCombatW7DetailPanel *detail_panel;
    u8 reserved_14[0x14];
    EgCombatW7TargetListCtrl *list_ctrl;
    void *preview_node;
    EgCombatW7RenderNode *nodes[4];
} EgCombatW7TargetPreviewCtrl;

typedef struct EgCombatW7RenderTargetEntry {
    s16 *actor_id_ptr;
    const char *name_ptr;
    s32 slot_index;
    s32 sort_depth;
    u32 flags;
} EgCombatW7RenderTargetEntry;

typedef struct EgCombatW7RenderTargetList {
    EgCombatW7RenderTargetEntry entries[128];
    s32 count;
} EgCombatW7RenderTargetList;

typedef struct EgCombatW7PadInput {
    u8 dir[4];
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
    u8 btn_l1;
    u8 btn_r1;
    u8 reserved_0a[6];
} EgCombatW7PadInput;

typedef struct EgCombatW7PartyEquipSlots {
    u8 category_slots[7];
    u8 equipped_sub_id;
} EgCombatW7PartyEquipSlots;

typedef struct EgCombatW7PartyStatus {
    u32 parity;
    u8 reserved_04[0x14];
    s16 base_stats[5];
    u8 reserved_22[0x14];
    u16 atk_vals[7];
    u8 reserved_44[4];
    u16 def_vals[7];
    u8 reserved_56[0x26];
    EgCombatW7PartyEquipSlots slots[2];
} EgCombatW7PartyStatus;

typedef struct EgCombatW7InventoryEntry {
    u8 reserved_00[0x0E];
    u16 stats_0e[5];
    u8 reserved_18[0x28];
    u16 val_40;
    u16 val_42;
    u16 elem_44[7];
} EgCombatW7InventoryEntry;

typedef struct EgCombatW7InventoryBlock {
    EgCombatW7InventoryEntry *entries[2];
} EgCombatW7InventoryBlock;

typedef struct EgCombatW7SpawnPos {
    u8 reserved_00[0x10C];
    f32 fade_val;
    u8 reserved_110[0x2F];
    u8 active_flag;
} EgCombatW7SpawnPos;

typedef struct EgCombatW7ActorMeshCtx {
    u8 reserved_00[0x24];
    u8 *equip_data;
    u8 reserved_28[0x0C];
    u32 *sound_banks;
} EgCombatW7ActorMeshCtx;

typedef struct EgCombatW7ActionActor {
    u8 reserved_00[0x110];
    EgCombatW7ActorMeshCtx *mesh_ctx;
    u8 reserved_114[0x6C];
    s32 voice_active;
    s32 active_voice_id;
} EgCombatW7ActionActor;

typedef struct EgCombatW7AnimScriptHeader {
    s16 anim_offsets[80];
    s32 hit_table_word_offset;
} EgCombatW7AnimScriptHeader;

typedef union EgCombatW7AnimScriptStream {
    EgCombatW7AnimScriptHeader header;
    s32 words[1];
    u8 bytes[1];
} EgCombatW7AnimScriptStream;

typedef struct EgCombatW7AnimTimeline {
    EgCombatW7AnimScriptStream *script;
    u8 *cursor;
} EgCombatW7AnimTimeline;

typedef struct EgCombatW7AnimFrameHeader {
    union {
        s32 end_sentinel;
        u16 frame_num;
    } tag;
    u8 fx_count;
    u8 hit_count;
    u8 snd_count;
    u8 reserved_07;
} EgCombatW7AnimFrameHeader;

typedef struct EgCombatW7AnimFxCmd {
    u8 bone_id;
    u8 fx_type;
    u16 param_a;
    u16 scale_tenths;
    u16 param_b;
} EgCombatW7AnimFxCmd;

typedef struct EgCombatW7AnimHitCmd {
    u8 arg_c;
    u8 arg_a;
    u8 arg_b;
    u8 reserved_03;
    s32 table_idx;
} EgCombatW7AnimHitCmd;

typedef struct EgCombatW7AnimSndCmd {
    u8 bank_raw;
    u8 sfx_id;
    u8 param;
    s8 pitch_byte;
} EgCombatW7AnimSndCmd;

extern EgCombatW7PadInput g_egcombat_color_slots;
extern EgCombatW7RenderTargetList g_egcombat_render_targets;
extern s32 g_egfield_warp_sound_handle;
extern EgCombatW7PartyStatus g_egcore_party_status;
extern EgCombatW7InventoryBlock g_egscript_inventory_blocks[460];
extern EgCombatW7SpawnPos g_egfield_spawn_pos;
extern u32 g_egscript_overlay_config;
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egcore_gif_buffers[4];
extern u32 g_egcore_gif_cursor;
extern u32 g_egscript_gs_packet_table[16];
extern s32 g_egrender_command_pending;
extern EgCombatW7SpriteGlyph g_egcombat_w7_preview_glyph_table[14];

extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_EmitDmaShadedColorRect(s32 x, s32 y, s32 w, s32 h, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void EgMenu_FormatSignedInt(char *buf, s32 value, s32 width, s32 show_plus);
extern void EgCombat_InitFadeTask(void *task);
extern void EgCombat_CancelEffectTaskA(void);
extern void EgMenu_CloseAuxPanel(void *ctrl);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 item_id, s32 mode);
extern EgCombatW7RenderNode *EgMenu_CreateSpriteNode(const void *tex_a, const void *tex_b, s32 x, s32 y, s32 priority, u32 color, s32 alpha);
extern EgCombatW7RenderNode *EgMenu_CreateStatBarNode(s32 x, s32 y, s32 max_val, s32 cur_val, s32 alpha, s32 delta, s32 mode, s32 color_mode, s32 priority);
extern s32 FadeSlot_Allocate(u32 channel_id, u32 fade_mode, u32 duration);
extern void EgMenu_StepEquipCloseFade(void *ctrl);
extern void EgMenu_StartEquipCloseFade(void *ctrl);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgStage_ConfigureRenderBuffer(s32 mode, s32 val, s32 flag);
extern void *EgMenu_CreateEffectPreviewPanel(void);
extern void EgCombat_BuildTransformedBoundsNode(void *ctrl);
extern void EgMenu_WaitTargetPreviewClose(void *ctrl);
extern void EgCore_EvalEntityPartTransformA(EgCombatW7ActionActor *actor, void *mesh_ctx, u8 bone_id, EgCombatW7Vec4f *out_pos, EgCombatW7Vec4f *out_rot);
extern EgCombatW7RenderNode *EgActor_AllocDrawPacket(
    EgCombatW7ActionActor *actor,
    s32 fx_type,
    s32 param_a,
    s32 param_b,
    const EgCombatW7Vec4f *pos,
    const EgCombatW7Vec4f *vel,
    void (*cb)(void *, void *),
    f32 scale);
extern void EgRender_DispatchEffectSlot(s32 arg_a, s32 arg_b, s32 arg_c, const s32 *table_entry, EgCombatW7ActionActor *actor);
extern s32 RangeRule_CheckValue(u32 category_id, s32 group_id, s32 test_value);
extern s32 EgWorld_PlaySoundEffectAtTarget(EgCombatW7ActionActor *actor, u32 bank_val, s32 sfx_id, s32 param, s32 pitch, s32 vol, s32 pan, s32 aux, s32 flags);

static inline f32 egcombat_w7_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline u32 egcombat_w7_f32_to_bits(f32 val) {
    u32 bits;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline u32 *egcombat_w7_gif_u32_ptr(u32 addr) {
    return (u32 *)(uintptr_t)addr;
}

static inline u64 *egcombat_w7_gif_u64_ptr(u32 addr) {
    return (u64 *)(uintptr_t)addr;
}

static inline u8 *egcombat_w7_timeline_offset(EgCombatW7AnimTimeline *timeline, s32 word_offset) {
    return timeline->script->bytes + (word_offset << 2);
}

static inline const s32 *egcombat_w7_timeline_words_at(const EgCombatW7AnimTimeline *timeline, s32 word_offset) {
    return &timeline->script->words[word_offset];
}

static inline const EgCombatW7AnimFrameHeader *egcombat_w7_frame_header(const u8 *ptr) {
    return (const EgCombatW7AnimFrameHeader *)(const void *)ptr;
}

static inline const EgCombatW7AnimFxCmd *egcombat_w7_fx_cmd(const u8 *ptr) {
    return (const EgCombatW7AnimFxCmd *)(const void *)ptr;
}

static inline const EgCombatW7AnimHitCmd *egcombat_w7_hit_cmd(const u8 *ptr) {
    return (const EgCombatW7AnimHitCmd *)(const void *)ptr;
}

static inline const EgCombatW7AnimSndCmd *egcombat_w7_snd_cmd(const u8 *ptr) {
    return (const EgCombatW7AnimSndCmd *)(const void *)ptr;
}

static inline u16 egcombat_w7_read_u16_at(const u8 *ptr, s32 offset) {
    u16 val;
    memcpy(&val, ptr + offset, sizeof(val));
    return val;
}

static inline s16 egcombat_w7_read_s16_at(const u8 *ptr, s32 offset) {
    s16 val;
    memcpy(&val, ptr + offset, sizeof(val));
    return val;
}

void EgCombat_InitTextBox(EgCombatW7TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const char *text);
void EgCombat_DrawFormattedNumber(s32 value, s32 width, s32 show_plus, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
void EgCombat_EmitSpriteQuadPair(const u64 *tex0_data, const EgCombatW7SpriteGlyph *glyph, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
void EgCombat_DrawFramedBox(const EgCombatW7Rect *rect, s32 color_a, s32 color_b, s32 color_line, s32 z_val);
void EgCombat_UpdateFadeGridTask(EgCombatW7FadeGridCtrl *ctrl);
void EgCombat_InitEquipStatCompare(EgCombatW7EquipCompareCtrl *ctrl);
void EgCombat_UpdateEquipPreviewFade(EgCombatW7PreviewFadeCtrl *ctrl);
void EgCombat_UpdateTargetPreviewInput(EgCombatW7TargetPreviewCtrl *ctrl);
void EgCombat_StepEquipActionTimeline(EgCombatW7ActionActor *actor, s32 anim_id, s32 target_frame, EgCombatW7AnimTimeline *timeline);

#endif /* EG_COMBAT_BOX_DRAW_FADE_H */
