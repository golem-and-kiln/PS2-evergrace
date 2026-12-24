#ifndef EG_CORE_EMIT_MESH_BATCH_H
#define EG_CORE_EMIT_MESH_BATCH_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EGCORE_ATTACH_SLOT_COUNT 16U
#define EGCORE_HUD_BOX_COUNT 28U

typedef struct EgCoreQuadword {
    u64 low;
    u64 high;
} EgCoreQuadword;

typedef struct EgCoreQuadwordWords {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} EgCoreQuadwordWords;

typedef struct EgCoreMeshEntry {
    u8 pad_00[0x0C];
    s16 vert_index;
    u8 pad_0e[0x12];
} EgCoreMeshEntry;

typedef struct EgCoreMeshBatch {
    u16 flags_00;
    u16 nloop;
    u32 pad_04;
    u64 gs_test;
    u64 gs_alpha;
    u64 gs_tex0;
    u64 pad_20;
    u64 gs_tex1;
    EgCoreMeshEntry entries[1];
} EgCoreMeshBatch;

typedef struct EgCoreMeshDrawHeader {
    u8 pad_00[0x30];
    u16 batch_count;
    u16 pad_32;
    EgCoreMeshBatch *first_batch;
} EgCoreMeshDrawHeader;

typedef struct EmitMeshBatchEgCoreBoxOutlineSpec {
    s16 w;
    s16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EmitMeshBatchEgCoreBoxOutlineSpec;

typedef struct EgCoreMapRegion {
    f32 min_z;
    f32 max_z;
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    s16 tex_x0;
    s16 tex_y0;
    s16 tex_w;
    s16 tex_h;
} EgCoreMapRegion;

typedef struct EmitMeshBatchEgCoreHudTexConfig {
    s16 pad_00;
    s16 region_count;
    s32 pad_04;
    s16 tex_w_shift;
    s16 tex_h_shift;
    s32 tint_color;
    EgCoreMapRegion regions[1];
} EmitMeshBatchEgCoreHudTexConfig;

typedef struct EmitMeshBatchEgCoreHudOverlay {
    f32 pulse_value;
    u32 window_tint_word;
    u8 pad_08;
    s8 wave_alpha;
    s16 pos_x;
    s16 pos_y;
    u8 primary_timer;
    u8 secondary_timer;
    u8 alpha;
    u8 slot_ids[2];
    u8 selected_categories[2];
    u8 active_slot_idx;
    s16 prev_slot_value;
    s16 prev_hp_value;
    u8 pad_1a[10];
    f32 scale;
} EmitMeshBatchEgCoreHudOverlay;

typedef struct EmitMeshBatchEgCorePartyStatus {
    u32 active_side;
    u32 pad_04[8];
    s16 cur_hp;
    s16 max_disp_hp;
    u32 pad_28[14];
    u16 status_a[2];
    u16 status_b[2];
    u16 status_c[2];
    u16 status_d[2];
    u32 pad_70;
    s32 scores[2];
    u8 bank_slots[2][8];
} EmitMeshBatchEgCorePartyStatus;

typedef struct EgCoreEntityInfo {
    u8 pad_00[0x12];
    u8 kind;
    u8 pad_13[0x5C];
    u8 chance_factor;
} EgCoreEntityInfo;

typedef struct EgCoreEntitySub {
    u8 pad_00[0x24];
    EgCoreEntityInfo *info;
} EgCoreEntitySub;

typedef struct EgCoreEntityBody {
    f32 pos[3];
    u8 pad_0c[0x104];
    EgCoreEntitySub *sub;
    u8 pad_114[0x28];
    s16 model_id;
    u8 pad_13e[0xC2];
    s16 stat_200;
} EgCoreEntityBody;

typedef struct EgCoreModelSpec {
    u8 pad_00[0x1C];
    f32 cull_dist;
    u8 pad_20[0x44];
    s16 attach_chance;
    u8 pad_66[0x8A];
} EgCoreModelSpec;

typedef struct EgCoreAttachSlot {
    u32 lead_words[4];
    EgCoreEntityBody *owner;
    u16 slot_attr;
    s16 attach_id;
    u8 status;
    u8 pad_bytes[5];
    s16 timer;
} EgCoreAttachSlot;

typedef struct EgCoreCameraNode {
    u8 pad_00[0x13];
    u8 mode_flag;
} EgCoreCameraNode;

typedef struct EgCorePlayerStateRef {
    u8 pad_00[4];
    u8 state_flag;
} EgCorePlayerStateRef;

typedef struct EgCoreItemDesc {
    u8 pad_00[0x58];
    const u8 *name;
} EgCoreItemDesc;

extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_cursor;
extern s32 g_egequip_reward_table;
extern u32 g_egequip_default_state_id;
extern const EmitMeshBatchEgCoreHudTexConfig *g_egcore_hud_tex_cfg;
extern EgCoreEntityBody *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern EmitMeshBatchEgCoreHudOverlay g_egcore_hud_overlay;
extern EmitMeshBatchEgCorePartyStatus g_egcore_party_status;
extern f32 g_egfield_spawn_pos[3];
extern f32 g_egactor_player_pos_y;
extern f32 g_egcore_hud_default_scale;
extern s16 g_egcore_overlay_timer;
extern s16 g_egcore_w8_hp_ghost_val;
extern EgCoreCameraNode g_egboot_active_camera_node;
extern EgCorePlayerStateRef *g_egmenu_fx_player_state;
extern EgCoreModelSpec g_egcore_model_specs[];
extern EgCoreAttachSlot g_egcore_attach_slots[EGCORE_ATTACH_SLOT_COUNT];
extern EgCoreItemDesc *g_egscript_inventory_blocks[];
extern s32 g_egfield_warp_sound_handle;

extern const u64 g_egcore_w8_tex0_28a0;
extern const u64 g_egcore_w8_tex0_28a8;
extern const u64 g_egcore_w8_tex0_28b0;
extern const u64 g_egcore_w8_tex0_28b8;
extern const u64 g_egcore_w8_tex0_28c0;
extern const u64 g_egcore_hud_gif_tex0;
extern const u64 g_egcore_w8_tex0_28d8;
extern EmitMeshBatchEgCoreBoxOutlineSpec g_egcore_w8_hud_boxes[EGCORE_HUD_BOX_COUNT];
extern const f32 g_egcore_w8_radar_range_margin;
extern const f32 g_egcore_w8_fov_step;
extern const f32 g_egcore_w8_fov_half_angle;
extern const u8 g_egcore_w8_hud_item_prefix_char;
extern const u8 g_egcore_w8_hud_item_prefix_str[];

extern void *memset(void *dst, s32 c, size_t n);
extern s32 rand(void);
extern f32 CRT__cosf(f32 x);

extern void GifDma_SendScratchpadChain(const void *addr, s32 qwc);
extern void EgBoot_SubmitGifTriplet(s32 a0, s32 a1, s32 a2);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaBoxOutline(const EmitMeshBatchEgCoreBoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgCore_EmitDmaLineQuad(s32 x0, s32 y0, s32 x1, s32 y1, s32 mode, s32 c0, s32 c1, s32 z_val);
extern void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
extern s32 EgWorld_StepWrappedAngle(f32 *angle, f32 target, f32 step);

extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgCore_DrawAttachmentOverlays(s32 mode);
extern void EgCore_EmitDmaTexSprite(const u64 *tex0, const EmitMeshBatchEgCoreBoxOutlineSpec *box, s32 x, s32 y, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaShadedTriangle(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 mode, s32 c0, s32 c1, s32 c2, s32 z_val);
extern void EgCore_DrawFormattedText(const u8 *str, s32 x, s32 y, s32 z_val, s32 color, s32 flags, s32 wave_flag);
extern s32 EgAi_UpdateSlotEntryCount(s32 a0, s32 a1, s32 a2);
extern s32 EgScript_UpdateEquipDurability(s32 a0, s32 a1, s32 a2);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 a0, s32 a1, s32 a2);
extern s32 EgWorld_PlaySoundEffectAtTarget(void *pos, s32 sound_handle, s32 bank, s32 vol, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

static inline EgCoreQuadword *eg_gif_buf_quad(u32 idx) {
    return (EgCoreQuadword *)g_egcore_gif_buffers[idx];
}

static inline s32 eg_gif_quad_count(const EgCoreQuadword *end, const u32 *start) {
    return (s32)((const u8 *)end - (const u8 *)start) >> 4;
}

static inline void eg_copy_quadword(EgCoreQuadword *dst, const EgCoreQuadword *src) {
    *dst = *src;
}

static inline void eg_write_quad_words(EgCoreQuadword *dst, u32 w0, u32 w1, u32 w2, u32 w3) {
    EgCoreQuadwordWords *words = (EgCoreQuadwordWords *)dst;
    words->w0 = w0;
    words->w1 = w1;
    words->w2 = w2;
    words->w3 = w3;
}

static inline void eg_set_quad_word0(EgCoreQuadword *dst, u32 w0) {
    EgCoreQuadwordWords *words = (EgCoreQuadwordWords *)dst;
    words->w0 = w0;
}

static inline void eg_write_gif_reg_pair(EgCoreQuadword *dst, u64 value, u64 reg) {
    dst->low = value;
    dst->high = reg;
}

static inline const EgCoreMeshBatch *eg_mesh_entry_end(const EgCoreMeshEntry *entries, u32 count) {
    return (const EgCoreMeshBatch *)(entries + count);
}

static inline const EgCoreQuadword *eg_mesh_entry_as_quad(const EgCoreMeshEntry *entry) {
    return (const EgCoreQuadword *)entry;
}

static inline EgCoreEntityBody *eg_entity_step_0x200(EgCoreEntityBody *cur) {
    return (EgCoreEntityBody *)((u8 *)cur + 0x200);
}

static inline void eg_strcat_u8(u8 *dst, const u8 *src) {
    (void)strcat((char *)dst, (const char *)src);
}

void EgCore_EmitMeshBatchPacket(
    EgCoreQuadword *gif_tag_quad,
    const EgCoreQuadword *hdr_quad,
    u32 dmatag_tag,
    const EgCoreMeshDrawHeader *mesh,
    const EgCoreQuadword *vert_table);

void EgCore_EmitTexturedMeshBatchPacket(
    EgCoreQuadword *gif_tag_scratch,
    const EgCoreQuadword *hdr_quad_b,
    const EgCoreQuadword *hdr_quad_a,
    u32 dmatag_tag,
    const EgCoreMeshDrawHeader *mesh,
    const EgCoreQuadword *vert_table);

void EgCore_DrawHudOverlayAndRadar(s32 mode);

void EgCore_TriggerEntityAttachment(EgCoreEntityBody *entity, s32 kind);

#endif /* EG_CORE_EMIT_MESH_BATCH_H */
