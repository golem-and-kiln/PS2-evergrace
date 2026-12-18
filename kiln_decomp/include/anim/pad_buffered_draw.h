#ifndef EG_ANIM_PAD_BUFFERED_DRAW_H
#define EG_ANIM_PAD_BUFFERED_DRAW_H

#include <stdio.h>
#include <string.h>
#include "common.h"
#include "anim/cmd_hud_layout.h"

#define EG_ANIM_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)
#define EG_ANIM_GIF_STAT (*(volatile u32 *)0x10003020)

typedef struct EgAnimGsLoadImage {
    u32 words[16];
} EgAnimGsLoadImage;

typedef struct EgAnimSubsysRequest {
    u8 pad_00[0x0F];
    u8 active_flag;
} EgAnimSubsysRequest;

typedef struct EgAnimMenuOverlay {
    u8 pad_000[0x398];
    u8 state;
} EgAnimMenuOverlay;

typedef struct EgAnimStylePreset {
    u8 bytes[0x7C];
} EgAnimStylePreset;

typedef struct EgAnimSlotRef {
    u32 pad_00[2];
    s32 handle;
} EgAnimSlotRef;

typedef struct EgAnimPadInput {
    u8 pad_00[5];
    u8 confirm_pressed;
    u8 pad_06;
    u8 cancel_pressed;
} EgAnimPadInput;

typedef struct EgAnimInputLatch {
    u8 pad_0000[0x1C0F];
    u8 latch_state;
} EgAnimInputLatch;

typedef struct EgAnimGsDoubleSpec {
    u8 pad_00[0x60];
    u64 dispfb_0;
    u8 pad_68[0x168];
    u64 dispfb_1;
} EgAnimGsDoubleSpec;

typedef struct EgAnimAsciiGlyphPair {
    const u8 *ascii_char;
    const u16 *sjis_key;
} EgAnimAsciiGlyphPair;

typedef union EgAnimWordBytes {
    s32 as_s32;
    u8 bytes[4];
} EgAnimWordBytes;

typedef union EgAnimShortBytes {
    s16 as_s16;
    u8 bytes[2];
} EgAnimShortBytes;

typedef struct EgAnimTextureDesc {
    u8 bytes[0x30];
} EgAnimTextureDesc;

typedef struct EgAnimTextureBank {
    u8 header_00[0x10];
    EgAnimTextureDesc entries[64];
} EgAnimTextureBank;

typedef struct EgAnimPanelOrigin {
    s32 origin_x;
    s32 origin_y;
} EgAnimPanelOrigin;

typedef struct EgAnimBoxTemplate {
    u32 pad_00[4];
    s32 arg_a;
    s32 arg_b;
    s32 arg_c;
    s32 arg_d;
} EgAnimBoxTemplate;

typedef struct EgAnimChildGrid {
    u8 pad_00[0x10];
    s32 group_a[8];
    s32 group_b[8];
    s32 group_c[7];
    s32 group_d[7];
    s32 group_e[4];
} EgAnimChildGrid;

typedef struct EgAnimDetailPanel EgAnimDetailPanel;
typedef void (*EgAnimDetailStepFn)(EgAnimDetailPanel *panel);

struct EgAnimDetailPanel {
    EgAnimDetailStepFn step_fn;
    u8 init_flag;
    u8 pad_05[0x3B];
    s32 state_30;
    s32 slot_value;
    void *box_a;
    void *box_b;
    s32 refresh_flag_40;
    s32 pad_54;
    s32 entries[10];
    EgAnimChildGrid *child_grid;
    EgAnimTextureBank *tex_bank;
    EgAnimTextureDesc *tex_desc;
    void *slot_data;
    s32 slot_index;
    u8 panel_mode;
    u8 child_flag;
};

extern s32 g_eganim_draw_queue_count;
extern EgAnimSubsysRequest g_eganim_subsys_request;
extern EgAnimMenuOverlay *g_eganim_menu_overlay;
extern EgAnimStylePreset g_eganim_style_presets[2];
extern EgAnimSlotRef g_egscript_gs_packet_table;
extern EgAnimPadInput g_egcombat_color_slots;
extern EgAnimInputLatch *g_eganim_input_latch;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern const char g_eganim_hud_counter_fmt[];
extern s32 g_eganim_active_buffer;
extern s32 g_eganim_saved_buffer;
extern EgAnimGsDoubleSpec g_egcore_display_env;
extern u8 *g_eganim_copy_buffers[2];
extern EgAnimAsciiGlyphPair g_eganim_ascii_map[];
extern s32 g_eganim_stream_pos_x;
extern s32 g_eganim_stream_box_x;
extern s32 g_eganim_stream_box_y;
extern s32 g_eganim_stream_pos_y;
extern EgAnimTextureBank *g_eganim_texture_bank;
extern u8 g_eganim_icon_lookup[256];
extern EgAnimPanelOrigin g_eganim_panel_origin;
extern void *g_eganim_slot_list[];
extern EgAnimBoxTemplate g_eganim_box_template_a;
extern EgAnimBoxTemplate g_eganim_box_template_b;
extern EgAnimBoxTemplate g_eganim_box_template_c;

extern void sceGsSetDefLoadImage(EgAnimGsLoadImage *packet, s16 dbp, s16 dpsm, s16 x, s16 y, s16 w, s16 h, s16 len);
extern void FlushCache(s32 mode);
extern void sceGsExecLoadImage(EgAnimGsLoadImage *packet, const u32 *src);
extern void sceGsSyncPath(s32 mode, s32 timeout);

extern s32 EgWorld_StepMemCardSaveSub(EgAnimSubsysRequest *request);
extern void EgCombat_InitTextBox(u8 *state_ptr, s32 arg1, s32 arg2, s32 arg3, EgAnimStylePreset *preset);
extern void EgWorld_PlaySoundEffect(s32 handle, s32 cmd, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void EgCore_InitDrawSliceDisplayEnv(void);
extern void EgCore_InitDrawSliceTexEnv(void);
extern void EgBoot_SyncAndSwapDisplayBuffers(s32 mode);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgBoot_SubmitGifTriplet(s32 arg0, s32 arg1, s32 arg2);
extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void EgCore_EmitDmaAaLine(s32 x, s32 y, s32 w, s32 h, s32 color, s32 mode, s32 alpha);
extern void EgCore_FlushGifPacket(s32 frames);
extern void EgCombat_UpdateAndDrawTextBox(u8 *state_ptr, s32 state);
extern void EgWorld_UpdateSoundChannels(void);
extern void EgBoot_DrawCenterFadeOverlay(s32 arg0, s32 arg1, s32 arg2);
extern const u8 *Font_DecodeNextGlyph(const u8 *cursor, u16 *out_glyph);
extern void EgBoot_DrawGlyphGrid(u16 *glyphs, u32 *color_rgba, s32 x, s32 y, s32 scale_x, s32 scale_y, s32 space, s32 flag, s32 count);
extern void EgBoot_DownloadGsTexture(u8 *src, s32 dbp, s32 x, s32 y, s32 w, s32 h, s32 mode);
extern void Memory_ZeroWords(EgAnimStreamMonitor *monitor, s32 preset_id);
extern void *PoolAlpha_AllocSlot(void);
extern EgAnimHudWidget *EgWorld_CreateMenuSpriteTask(s32 x, s32 y, EgAnimTextureDesc *tex_desc, s32 alpha, u32 color, s32 scale, s32 flags);
extern s32 EgStage_ConfigureRenderBuffer(s32 kind, s32 slot_index, s32 arg2);
extern s32 EgAnim_CreateCommandWaitWidget(void);
extern void *EgWorld_CreateWindowRectTask(EgAnimBoxTemplate *tmpl, s32 a1, s32 a2, s32 a3, s32 a4);
extern void TaskNode_ResetTransform(void *box_widget);
extern void EgAnim_InitDualFadeTask(EgAnimDetailPanel *panel);

void EgAnim_ClearGsTextureMemory(void);
s32 EgAnim_RunMenuConfirmLoop(void);
void EgAnim_FlushDoubleBufferedDraw(s32 arg_a, s32 arg_b, s32 arg_c);
void EgAnim_DrawHudCounterText(void);
void EgAnim_PresentBufferedScreen(void);
const u8 *EgAnim_DecodeNextGlyph(const u8 *text, u16 *out_glyph);
void EgAnim_InitDefaultStreamLayout(void);
EgAnimHudWidget *EgAnim_CreateIconWidget(s32 row_index, s32 item_index);
EgAnimDetailPanel *EgAnim_CreateDetailPanel(s32 panel_mode, s32 slot_index);

#endif /* EG_ANIM_PAD_BUFFERED_DRAW_H */
