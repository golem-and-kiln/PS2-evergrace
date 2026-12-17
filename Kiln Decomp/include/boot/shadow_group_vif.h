#ifndef EG_BOOT_SHADOW_GROUP_VIF_H
#define EG_BOOT_SHADOW_GROUP_VIF_H

#include <math.h>
#include "common.h"

#define EGBOOT_W16_OT_MIN_BUCKET 0x96
#define EGBOOT_W16_SHADOW_PASS_TAG_A 0x1E40U
#define EGBOOT_W16_SHADOW_PASS_TAG_B 0x1A40U
#define EGBOOT_W16_SHADOW_Y_RANGE 4000.0f
#define EGBOOT_W16_DEFAULT_DIST_BIAS 1000.0f
#define EGBOOT_W16_CASE2_SCALE_NUM 2000.0f
#define EGBOOT_W16_OVERLAY_SLOT_MASK_BASE 0x04000000U
#define EGBOOT_W16_GLYPH_UPLOAD_TBP 0x3FE0
#define EGBOOT_W16_GLYPH_UPLOAD_DIM 32
#define EGBOOT_W16_GLYPH_UPLOAD_PSM 0x14
#define EGBOOT_W16_SCREEN_OFFSET_X 0x6C0
#define EGBOOT_W16_SCREEN_OFFSET_Y 0x790
#define EGBOOT_W16_SCRATCHPAD_ADDR 0x70000000U

typedef struct EgBootW16Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW16Vec4;

_Static_assert(sizeof(EgBootW16Vec4) == 0x10, "EgBootW16Vec4 must be 16 bytes");

typedef struct EgBootW16Mat44 {
    EgBootW16Vec4 cols[4];
} EgBootW16Mat44;

_Static_assert(sizeof(EgBootW16Mat44) == 0x40, "EgBootW16Mat44 must be 64 bytes");

typedef union EgBootW16Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW16Qword;

_Static_assert(sizeof(EgBootW16Qword) == 0x10, "EgBootW16Qword must be 16 bytes");

typedef struct EgBootW16OtBucket {
    u32 reserved_00;
    u32 head;
} EgBootW16OtBucket;

_Static_assert(sizeof(EgBootW16OtBucket) == 0x08, "EgBootW16OtBucket must be 8 bytes");

typedef struct EgBootW16VifChainTag {
    EgBootW16OtBucket bucket;
    u32 data0;
    u32 data1;
} EgBootW16VifChainTag;

_Static_assert(sizeof(EgBootW16VifChainTag) == 0x10, "EgBootW16VifChainTag must be 16 bytes");

typedef struct EgBootW16OverlayConfig {
    u32 active_mask;
} EgBootW16OverlayConfig;

_Static_assert(sizeof(EgBootW16OverlayConfig) == 0x04, "EgBootW16OverlayConfig must be 4 bytes");

typedef struct EgBootW16EntityFlags24 {
    u8 pad_00[0x10];
    u8 skip_receiver_shadow_10;
    u8 shadow_group_mask_11;
} EgBootW16EntityFlags24;

_Static_assert(sizeof(EgBootW16EntityFlags24) == 0x12, "EgBootW16EntityFlags24 must be 18 bytes");

typedef struct EgBootW16EntityExtra1C {
    f32 radius_00;
    u32 pad_04[2];
    f32 min_y_0c;
    f32 max_y_10;
} EgBootW16EntityExtra1C;

_Static_assert(sizeof(EgBootW16EntityExtra1C) == 0x14, "EgBootW16EntityExtra1C must be 20 bytes");

typedef struct EgBootW16RigPart {
    u8 pad_00[0x10];
    void *ref_10;
    u32 pad_14;
    void *extra_18;
    const EgBootW16EntityExtra1C *extra_1c;
    u32 pad_20;
    const EgBootW16EntityFlags24 *flags_24;
    u8 pad_28[0x18];
} EgBootW16RigPart;

typedef struct EgBootW16SceneNode EgBootW16SceneNode;

typedef struct EgBootW16UserData11C {
    f32 scale_00;
    u32 pad_04[3];
    EgBootW16SceneNode *const *children_10;
    EgBootW16Vec4 *matrix_14;
    const EgBootW16Vec4 *target_pos_18;
} EgBootW16UserData11C;

struct EgBootW16SceneNode {
    EgBootW16Vec4 pos;
    u32 pad_10[4];
    EgBootW16Vec4 rot;
    EgBootW16Vec4 scale;
    EgBootW16Mat44 model_view_matrix;
    EgBootW16Mat44 local_matrix;
    EgBootW16Mat44 world_view_matrix;
    u32 pad_100[4];
    EgBootW16RigPart *skel_meta;
    u32 pad_114;
    void *anim_118;
    EgBootW16UserData11C *user_data;
    u8 pad_120[0x14];
    s32 ot_bucket_134;
    u8 pad_138[0x09];
    u8 cull_render_mode_141;
    u8 culled_flag_142;
    u8 shadow_culled_143;
    u8 pad_144;
    u8 dirty_state_145;
    u8 pad_146[0x0A];
};

typedef struct EgBootW16SceneNode200 {
    EgBootW16SceneNode base;
    u8 pad_150[0xB0];
} EgBootW16SceneNode200;

typedef struct EgBootW16SceneNode220 {
    EgBootW16SceneNode base;
    u8 pad_150[0xB8];
    f32 radius_208;
    u8 pad_20c[0x0D];
    u8 sub_mode_219;
    u8 pad_21a[0x06];
} EgBootW16SceneNode220;

typedef struct EgBootW16SceneNode2C0 {
    EgBootW16SceneNode220 base;
    u8 pad_220[0x8C];
    f32 body_radius_2ac;
    u8 pad_2b0[0x10];
} EgBootW16SceneNode2C0;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern u32 g_egboot_vif_buffer_index;
extern EgBootW16Qword *g_egboot_vif_packet_cursor;
extern EgBootW16VifChainTag g_egboot_vif_chain_tags[2][2];
extern s32 g_egboot_entity_a_count;
extern EgBootW16SceneNode220 *g_egboot_entity_a_list;
extern s32 g_egboot_entity_b_count;
extern EgBootW16SceneNode200 *g_egboot_entity_b_list;
extern EgBootW16OverlayConfig g_egscript_overlay_config;
extern EgBootW16SceneNode2C0 g_egfield_spawn_pos;
extern EgBootW16SceneNode g_egfield_equip_slots[4];
extern EgBootW16SceneNode g_egmenu_alt_sub_entities[4];
extern EgBootW16RigPart g_egfield_player_rigs[10];
extern EgBootW16RigPart g_egrender_secondary_templates[10];
extern void *g_egmenu_fx_player_state;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u64 g_egcore_zbuf_base_page;
extern const EgBootW16Qword g_eganim_w9_glyph_gif_header[3];
extern s32 g_egcore_display_env_flag;
extern void *g_egboot_gs_offset_target_b;
extern void *g_egboot_gs_offset_target_a;
extern void *g_egcore_w7_env_pkt_head;

/* New Wave 16 globals */
extern const f32 g_egboot_w16_shadow_scale_case0;
extern const f32 g_egboot_w16_shadow_scale_case3_init;
extern const f32 g_egboot_w16_shadow_scale_case3_part;
extern const f32 g_egboot_w16_shadow_scale_case3_end;
extern const f32 g_egboot_w16_shadow_scale_case4;
extern const f32 g_egboot_w16_shadow_scale_case9;
extern const f32 g_egboot_w16_shadow_scale_case2;

/* External callees */
extern void GifDma_SendDefaultChain(void);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void EgCore_ClearRenderTargetRegion(u32 frame_addr);
extern void EgCore_SubmitDisplayEnvPacket(void);
extern void EgCore_BuildEntityTransformMatrix(
    const EgBootW16SceneNode *ref_pos,
    const EgBootW16SceneNode *source,
    EgBootW16Vec4 *out_matrix,
    f32 scale);
extern void EgBoot_UpdateNodeTransformWithBob(EgBootW16SceneNode *node);
extern void EgBoot_InitVif1BufferChain(void);
extern void EgBoot_KickVif1BufferChain(void);
extern void EgBoot_BuildNodeShadowMatrixRelative(
    EgBootW16SceneNode *node,
    const EgBootW16Vec4 *origin_pos,
    f32 uniform_scale);
extern EgBootW16Qword *EgBoot_BuildActorVifChain(
    EgBootW16SceneNode *node,
    EgBootW16OtBucket *ot_bucket,
    EgBootW16Qword *out_pkt,
    u32 tag_flags,
    s32 mode);
extern EgBootW16Qword *EgBoot_BuildActorVifChainAlt(
    EgBootW16SceneNode *node,
    EgBootW16OtBucket *ot_bucket,
    EgBootW16Qword *out_pkt,
    s32 alt_mode);
extern void EgBoot_UploadGsTexture(
    void *src,
    s32 tbp,
    s32 dsax,
    s32 dsay,
    s32 width,
    s32 height,
    s32 psm);
extern void *EgAnim_InitGridSpritesB(u16 packed_id, void *dst);
extern void EgCore_RenderEntityModel(EgBootW16SceneNode220 *node, u32 tbp_addr, u32 flags, f32 shadow_scale);
extern void EgCore_DrawEntityMeshPass(
    EgBootW16SceneNode220 *parent,
    EgBootW16SceneNode *child,
    u32 render_target_addr,
    u32 flags,
    f32 scale);
extern void EgCore_DrawEntityShadowVolume(
    EgBootW16SceneNode200 *ent,
    const EgBootW16SceneNode220 *node,
    f32 shadow_scale);
extern void EgCore_DrawEntityShadowProjective(
    EgBootW16SceneNode220 *node,
    const EgBootW16Vec4 *target_pos,
    f32 scale);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline EgBootW16Qword *egboot_w16_gif_buf(u32 buf_idx) {
    return (EgBootW16Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline void *egboot_w16_scratchpad_ptr(void) {
    return (void *)(uintptr_t)EGBOOT_W16_SCRATCHPAD_ADDR;
}

static inline u32 egboot_w16_qwc_diff(const EgBootW16Qword *end_ptr, const EgBootW16Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w16_is_spawn_player(const EgBootW16SceneNode220 *node) {
    return ((const void *)node == (const void *)&g_egfield_spawn_pos) ? 1 : 0;
}

static inline EgBootW16Vec4 egboot_w16_abs_diff_xyz(const EgBootW16Vec4 *a, const EgBootW16Vec4 *b) {
    EgBootW16Vec4 out;
    out.x = fabsf(a->x - b->x);
    out.y = fabsf(a->y - b->y);
    out.z = fabsf(a->z - b->z);
    out.w = a->w;
    return out;
}

/* Wave 16 lifted functions */
extern EgBootW16Qword *EgBoot_BuildShadowGroupVifChain(
    EgBootW16SceneNode *node,
    EgBootW16OtBucket *ot_bucket,
    EgBootW16Qword *out_pkt);
extern void EgBoot_RenderNodeShadowPass(EgBootW16SceneNode220 *node, u32 flags);
extern void EgBoot_DrawGlyphGrid(
    const u16 *text_ids,
    const EgBootW16Qword *color,
    s32 cell_w,
    s32 cell_h,
    s32 origin_x,
    s32 origin_y,
    s32 cols,
    s32 rows,
    s32 max_glyphs);

#endif /* EG_BOOT_SHADOW_GROUP_VIF_H */
