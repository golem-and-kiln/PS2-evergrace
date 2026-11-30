#ifndef EG_COMBAT_ACTION_TIMELINE_DIALOG_H
#define EG_COMBAT_ACTION_TIMELINE_DIALOG_H

#include "common.h"
#include "combat/node_alloc_pass.h"

struct EgCombatDialogController;
struct EgCombatWindowPanelCtrl;

typedef struct EgCombatDialogStatus {
    u8 reserved_00[0x24];
    s32 cancel_flag;
} EgCombatDialogStatus;

typedef struct EgCombatDialogSubPanel {
    u8 reserved_00[0x2C];
    s32 item_count;
    s32 cursor_idx;
    u8 reserved_34[0x08];
    s32 confirmed;
    s32 cancel_flag;
} EgCombatDialogSubPanel;

typedef void (*EgCombatDialogCallback)(struct EgCombatDialogController *ctrl);

typedef struct EgCombatDialogController {
    EgCombatDialogCallback callback;
    u8 reserved_04[0x0C];
    EgCombatDialogStatus *status;
    EgCombatDialogSubPanel *sub_panel;
    u8 reserved_18[0x18];
    EgCombatMenuWidget *widgets[4];
    void *action_target;
    u32 mode_count;
    u8 reserved_48[4];
    s32 pending_sfx;
} EgCombatDialogController;

typedef struct EgCombatTextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} EgCombatTextBoxState;

typedef struct EgCombatRenderSlotPool {
    u8 flags_a[40];
    u8 flags_b[40];
    s32 entries[40];
} EgCombatRenderSlotPool;

typedef struct EgCombatRenderChannelState {
    u8 reserved_00[3];
    u8 active_flag;
    u8 reserved_04[0x1C];
} EgCombatRenderChannelState;

typedef struct EgCombatWindowSpriteStyle {
    u8 header[8];
    u8 uv_data[24];
} EgCombatWindowSpriteStyle;

typedef struct EgCombatWindowMetrics {
    u8 reserved_00[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 width;
    s32 height;
    u8 reserved_30[0x0C];
    s32 priority;
    s32 skip_window;
} EgCombatWindowMetrics;

typedef void (*EgCombatWindowPanelCallback)(struct EgCombatWindowPanelCtrl *ctrl);

typedef struct EgCombatWindowPanelCtrl {
    EgCombatWindowPanelCallback callback;
    u8 reserved_04[0x0C];
    EgCombatWindowMetrics *metrics;
    s32 panel_slots_a[10];
    s32 panel_slots_b[10];
    EgCombatRenderNode *main_node;
    EgCombatRenderNode *top_node;
    EgCombatRenderNode *mid_node;
    s32 rect_params[4];
    s32 initialized;
} EgCombatWindowPanelCtrl;

typedef struct EgCombatActorMeshCtx {
    u8 reserved_00[0x34];
    s32 *sound_banks;
} EgCombatActorMeshCtx;

typedef struct EgCombatActionActor {
    u8 reserved_00[0x110];
    EgCombatActorMeshCtx *mesh_ctx;
    u8 reserved_114[0x3C];
    s32 voice_active;
    s32 active_voice_id;
} EgCombatActionActor;

typedef struct EgCombatAnimScriptHeader {
    s16 anim_offsets[80];
    s32 hit_table_word_offset;
} EgCombatAnimScriptHeader;

typedef union EgCombatAnimScriptStream {
    EgCombatAnimScriptHeader header;
    s32 words[1];
    u8 bytes[1];
} EgCombatAnimScriptStream;

typedef struct EgCombatAnimTimeline {
    EgCombatAnimScriptStream *script;
    u8 *cursor;
} EgCombatAnimTimeline;

typedef struct EgCombatAnimFrameHeader {
    union {
        s32 end_sentinel;
        u16 frame_num;
    } tag;
    u8 fx_count;
    u8 hit_count;
    u8 snd_count;
    u8 reserved_07;
} EgCombatAnimFrameHeader;

typedef struct EgCombatAnimFxCmd {
    u8 bone_id;
    u8 fx_type;
    u16 param_a;
    u16 scale_tenths;
    u16 param_b;
} EgCombatAnimFxCmd;

typedef struct EgCombatAnimHitCmd {
    u8 arg_c;
    u8 arg_a;
    u8 arg_b;
    u8 reserved_03;
    u32 table_idx;
} EgCombatAnimHitCmd;

typedef struct EgCombatAnimSndCmd {
    u8 bank_raw;
    u8 sfx_id;
    u8 param;
    s8 pitch_byte;
} EgCombatAnimSndCmd;

extern s32 g_egcombat_pending_voice_slots[10];
extern u32 g_egcombat_vram_cursor_primary;
extern u32 g_egcombat_vram_cursor_secondary;
extern EgCombatRenderSlotPool g_egcombat_render_slot_pools[20];
extern u32 g_egcombat_pool0_primary_addrs[11];
extern u32 g_egcombat_pool0_secondary_addrs[11];
extern u32 g_egcombat_pool1_primary_addrs[11];
extern u32 g_egcombat_pool1_secondary_addrs[11];
extern EgCombatRenderChannelState g_egcombat_render_channel_states[16];
extern u32 g_egcombat_pool0_work_base;
extern u32 g_egcombat_pool0_aux_base_a;
extern u32 g_egcombat_pool0_aux_base_b;
extern u32 g_egcombat_pool1_work_base;
extern u32 g_egcombat_pool1_aux_base_a;
extern u32 g_egcombat_pool1_aux_base_b;
extern s32 g_egcombat_active_render_slot;
extern EgCombatWindowSpriteStyle g_egcombat_window_style_top;
extern EgCombatWindowSpriteStyle g_egcombat_window_style_mid;
extern EgCombatWindowSpriteStyle g_egcombat_window_style_main;
extern s32 g_egcombat_voice_3d_disabled;

extern void EgCombat_DispatchPanelAction(void *action_target, s32 cursor_idx);
extern void EgCombat_SetStageRenderMode(s32 mode, s32 layer, s32 value);
extern void EgCombat_OnDialogConfirmed(EgCombatDialogController *ctrl);
extern void EgCombat_OnDialogCancelled(EgCombatDialogController *ctrl);

extern void EgCombat_DrawTextBoxFrameA(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
extern void EgCombat_DrawTextBoxFrameB(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
extern void EgCombat_DrawTextBoxString(const char *text, s32 pos_x, s32 pos_y, s32 alpha, s32 depth, s32 text_alpha, s32 flags);

extern void EgCombat_TriggerVoiceSlot(s32 *voice_handle_ptr, s32 slot_param, s32 flags);
extern void EgCombat_CommitVoiceQueue(s32 mode);
extern u32 EgCombat_AlignBufferCursor(u32 addr, s32 align);

extern EgCombatRenderNode *EgCombat_AllocWindowFrameNode(EgCombatWindowSpriteStyle *style, u8 *uv_data, s32 pos_x, s32 flag_a, s32 pos_y, s32 width, s32 *rect_params, s32 height, s32 color, s32 priority);
extern EgCombatRenderNode *EgCombat_AllocWindowCornerNode(EgCombatWindowSpriteStyle *style, u8 *uv_data, s32 pos_x, s32 pos_y, s32 alpha, s32 color, s32 priority);
extern void EgCombat_UpdateWindowPanel(EgCombatWindowPanelCtrl *ctrl);

extern void EgCombat_SampleActorBoneVec(EgCombatActionActor *actor, EgCombatActorMeshCtx *mesh_ctx, s32 bone_id, EgCombatVec4f *out_vec_a, EgCombatVec4f *out_vec_b);
extern void EgCombat_SpawnActionEffect(EgCombatActionActor *actor, s32 fx_type, s32 param_a, s32 param_b, EgCombatVec4f *vec_a, EgCombatVec4f *vec_b, s32 flags, f32 scale);
extern void EgCombat_RegisterActionHitbox(s32 param_a, s32 param_b, s32 param_c, s32 *table_entry, EgCombatActionActor *actor);
extern s32 EgCombat_PlayBankSfx(s32 bank_handle, s32 sfx_id, s32 param);
extern s32 EgCombat_PlayVoice3D(EgCombatActionActor *actor, s32 bank_handle, s32 sfx_id, s32 param, s32 pitch, s32 vol, s32 pan, s32 aux, s32 flags);

void EgCombat_HandleDialogInput(EgCombatDialogController *ctrl);
void EgCombat_UpdateAndDrawTextBox(EgCombatTextBoxState *box, s32 draw_mode);
void EgCombat_FlushPendingVoiceSlots(void);
void EgCombat_InitRenderMemoryPools(s32 pool_mode);
void EgCombat_InitWindowPanelNodes(EgCombatWindowPanelCtrl *ctrl);
void EgCombat_StepActorActionTimeline(EgCombatActionActor *actor, s32 anim_id, s32 target_frame, EgCombatAnimTimeline *timeline);
void EgCombat_StepPlayerActionTimeline(EgCombatActionActor *actor, s32 anim_id, s32 target_frame, EgCombatAnimTimeline *timeline);

#endif /* EG_COMBAT_ACTION_TIMELINE_DIALOG_H */
