#ifndef EG_CORE_EMIT_DMA_SUBMIT_H
#define EG_CORE_EMIT_DMA_SUBMIT_H

#include "common.h"
#include "core/entity_mesh_bounds.h"

#define EGCORE_HUD_CLEAR_WORDS 0x80
#define EGCORE_LINE_AA_BIT 0x80
#define EGCORE_SCREEN_X_BASE 0x6C0
#define EGCORE_SCREEN_Y_BASE 0xF20

typedef struct EgCoreHudTexConfig {
    u32 pad_00;
    s16 tbp;
    s16 tbw;
    s16 height_log2;
    s16 width_log2;
} EgCoreHudTexConfig;

typedef struct EmitDmaSubmitEgCoreBoxOutlineSpec {
    s16 width;
    s16 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EmitDmaSubmitEgCoreBoxOutlineSpec;

extern u64 g_eganim_zbuf_restore_b;
extern u64 g_egcore_hud_gif_tex0;
extern const EgCoreHudTexConfig *g_egcore_hud_tex_cfg;
extern u32 g_egscript_vram_texture_handles[6];
extern u32 g_egcore_hud_temp_buf[EGCORE_HUD_CLEAR_WORDS];

extern void EgCore_ResetHudOverlay(void);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void EgBoot_UploadGsTexture(u32 src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgScript_DrawSlotItemIcons(u32 slot_id);
extern void EgWorld_ClearEquipAlertCount(void);

void EgCore_SubmitBlendModePacket(void);
void EgCore_SubmitZBufMaskClearPacket(void);
OverlayGifPacketEgCoreTaskSlot *EgCore_AllocTaskSlot64(
    s32 param_0c,
    const OverlayGifPacketEgCoreQuadword *vec_a,
    const OverlayGifPacketEgCoreQuadword *vec_c,
    const OverlayGifPacketEgCoreQuadword *vec_b,
    u8 kind,
    u8 slot_flags,
    f32 val_04);
void EgCore_RefreshHudAndTriggerEffect(void);
void EgCore_ClearHudTempBuffer(void);
void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
void EgCore_EmitDmaBoxOutline(const EmitDmaSubmitEgCoreBoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
void EgCore_EmitDmaLineQuad(s32 x0, s32 y0, s32 x1, s32 y1, s32 mode, s32 c0, s32 c1, s32 z_val);

#endif /* EG_CORE_EMIT_DMA_SUBMIT_H */
