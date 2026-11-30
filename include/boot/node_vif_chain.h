#ifndef EG_BOOT_NODE_VIF_CHAIN_H
#define EG_BOOT_NODE_VIF_CHAIN_H

#include "common.h"

#define EGBOOT_W11_OT_BUCKET_COUNT 192
#define EGBOOT_W11_GIF_BUF_BYTES 0x1800
#define EGBOOT_W11_OT_SENTINEL ((EgBootW11SceneNode *)(uintptr_t)0xFFFFFFFFU)
#define EGBOOT_W11_MODEL_SENTINEL ((EgBootW11ModelHeader *)(uintptr_t)0xFFFFFFFFU)

typedef struct EgBootW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW11Vec4;

_Static_assert(sizeof(EgBootW11Vec4) == 0x10, "EgBootW11Vec4 must be 16 bytes");

typedef union EgBootW11Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW11Qword;

_Static_assert(sizeof(EgBootW11Qword) == 0x10, "EgBootW11Qword must be 16 bytes");

typedef struct EgBootW11OtBucket {
    u32 reserved_00;
    u32 head;
} EgBootW11OtBucket;

_Static_assert(sizeof(EgBootW11OtBucket) == 0x8, "EgBootW11OtBucket must be 8 bytes");

typedef struct EgBootW11OverlayCmd {
    u64 pad_00;
    u64 alpha_reg_08;
    u32 pad_10[8];
    EgBootW11Vec4 rect_vec;
} EgBootW11OverlayCmd;

_Static_assert(sizeof(EgBootW11OverlayCmd) == 0x40, "EgBootW11OverlayCmd must be 64 bytes");

typedef struct EgBootW11DisplayEnv {
    u64 pad_00[12];
    u64 tex_reg_60;
    u64 pad_68;
    u64 dispfb2;
    u64 display2;
    u64 pad_80[42];
    u64 tex_reg_1d0;
    u64 pad_1d8[5];
} EgBootW11DisplayEnv;

_Static_assert(sizeof(EgBootW11DisplayEnv) == 0x200, "EgBootW11DisplayEnv must be 512 bytes");

typedef struct EgBootW11EntityFlags24 {
    u8 width_shift_00;
    u8 pad_01[0x17];
    u8 width_shift_18;
    u8 pad_19[0x118];
    u8 width_shift_131;
} EgBootW11EntityFlags24;

typedef struct EgBootW11MeshPart {
    u8 reserved_00[0xAE];
    u8 group_id;
    u8 reserved_AF[0x11];
} EgBootW11MeshPart;

_Static_assert(sizeof(EgBootW11MeshPart) == 0xC0, "EgBootW11MeshPart must be 192 bytes");

typedef struct EgBootW11MaterialEntry {
    u8 reserved_00[0x38];
    u16 active_flag;
    u8 reserved_3A[0x16];
} EgBootW11MaterialEntry;

_Static_assert(sizeof(EgBootW11MaterialEntry) == 0x50, "EgBootW11MaterialEntry must be 80 bytes");

typedef struct EgBootW11SubGroup {
    u8 reserved_00;
    u8 part_count;
} EgBootW11SubGroup;

_Static_assert(sizeof(EgBootW11SubGroup) == 0x2, "EgBootW11SubGroup must be 2 bytes");

typedef struct EgBootW11ModelRef {
    EgBootW11MaterialEntry *materials;
    u32 vif_addr;
} EgBootW11ModelRef;

typedef struct EgBootW11ModelHeader {
    u8 group_count;
    u8 flags_01;
    u8 reserved_02[0x0E];
    EgBootW11ModelRef *refs_10[2];
    u32 reserved_18[2];
    EgBootW11SubGroup *sub_group;
    const EgBootW11EntityFlags24 *flags_24;
    u32 reserved_28[2];
    void *tex_ptr_30;
} EgBootW11ModelHeader;

typedef struct EgBootW11UserData11C {
    u32 pad_00[4];
    f32 scale_10;
} EgBootW11UserData11C;

typedef struct EgBootW11SceneNode EgBootW11SceneNode;

struct EgBootW11SceneNode {
    u8 pad_000[0x30];
    EgBootW11Qword pos_block;
    EgBootW11Qword pad_040[4];
    EgBootW11Qword mat_80[4];
    EgBootW11Qword pad_0c0[4];
    EgBootW11Vec4 qword_100;
    EgBootW11ModelHeader *skel_meta;
    u32 pad_114;
    EgBootW11MeshPart *const *mesh_parts;
    EgBootW11UserData11C *user_data;
    u8 *matrix_120;
    u32 pad_124;
    void *cb_128;
    u8 pad_12c[0x12];
    u8 flag_13e;
    u8 flag_13f;
    u8 pad_140;
    u8 vis_stage;
    u8 pad_142[5];
    u8 flag_147;
    u8 pad_148[4];
    EgBootW11SceneNode *ot_next;
};

typedef struct EgBootW11StripHeader {
    u16 prim_00;
    u16 vtx_count_02;
    u32 pad_04;
    u64 tex1_08;
    u64 tex0_10;
    u64 tex0_18;
    u64 pad_20;
    u64 clamp_28;
} EgBootW11StripHeader;

_Static_assert(sizeof(EgBootW11StripHeader) == 0x30, "EgBootW11StripHeader must be 48 bytes");

typedef struct EgBootW11StripVertex {
    f32 u_00;
    f32 v_04;
    f32 q_08;
    s16 pos_idx_0c;
    s16 color_idx_0e;
    EgBootW11Vec4 color_10;
} EgBootW11StripVertex;

_Static_assert(sizeof(EgBootW11StripVertex) == 0x20, "EgBootW11StripVertex must be 32 bytes");

typedef struct EgBootW11MeshDesc {
    u32 pad_00[12];
    u16 strip_count_30;
    u16 pad_32;
    const EgBootW11StripHeader *strips_34;
} EgBootW11MeshDesc;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgBootW11SceneNode *g_egboot_slot_id_table_b[EGBOOT_W11_OT_BUCKET_COUNT];
extern EgBootW11SceneNode g_egfield_spawn_pos;
extern EgBootW11SceneNode g_egfield_equip_slots[4];
extern EgBootW11SceneNode g_egboot_root_scene_node;
extern EgBootW11SceneNode g_egmenu_alt_sub_entities[4];
extern void *g_egmenu_w6_equip_bg_tex;
extern void *g_egfield_w7_equip_tex_bank_b0;
extern const EgBootW11Qword g_egboot_vif_init_block_a[4];
extern const EgBootW11Qword g_egboot_vif_init_block_b[4];
extern EgBootW11Qword g_egboot_w7_vif_tmpl_node_tail[3];
extern EgBootW11Qword g_egboot_w7_vif_tmpl_node_head[3];
extern EgBootW11Qword g_egboot_w7_vif_tmpl_mesh[3];
extern const EgBootW11Qword g_egboot_w7_vif_tmpl_fallback[3];
extern u8 g_eganim_script_paused;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern s32 g_egcore_display_env_flag;
extern EgBootW11DisplayEnv g_egcore_display_env;
extern EgBootW11Qword g_egcore_zbuf_base_page;
extern EgBootW11Qword g_eganim_zbuf_restore_b;
extern const u32 g_egboot_w9_cull_mode_table[12];

/* New Wave 11 globals */
extern const EgBootW11Qword g_egboot_w11_pause_uv_pair[2];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0d80[3];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0e10[3];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0ea0[3];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0ed0[3];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0f00[3];
extern const EgBootW11Qword g_egboot_w11_vif_tmpl_0f30[3];
extern EgBootW11Qword g_egboot_w11_vif_tmpl_1100[3];
extern EgBootW11Qword g_egboot_w11_vif_tmpl_1130[3];
extern u8 g_egboot_w11_pause_overlay_skip;
extern s16 g_egboot_w11_fade_overlay_timer;

/* External callees */
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void func_00106778(EgBootW11SceneNode *node, s32 mode, void (*callback)(void));
extern void GifDma_SendDefaultChain(void);
extern EgBootW11Qword *EgBoot_AppendSpriteGifQuad(
    EgBootW11Qword *out_pkt,
    const EgBootW11Qword *uv_pair,
    const EgBootW11Qword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern u64 CRT____fixunssfdi(f32 value);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline u32 egboot_w11_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline EgBootW11Qword *egboot_w11_gif_buf(u32 buf_idx) {
    return (EgBootW11Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w11_qwc_diff(const EgBootW11Qword *end_ptr, const EgBootW11Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w11_remaining_qwc(const EgBootW11Qword *base_ptr, const EgBootW11Qword *cur_ptr) {
    uintptr_t base_addr = (uintptr_t)base_ptr;
    uintptr_t cur_addr = (uintptr_t)cur_ptr;
    s32 byte_diff = (s32)(u32)(base_addr - (cur_addr - (uintptr_t)EGBOOT_W11_GIF_BUF_BYTES));
    return byte_diff >> 4;
}

static inline const EgBootW11StripVertex *egboot_w11_strip_vertices(const EgBootW11StripHeader *strip) {
    return (const EgBootW11StripVertex *)(const void *)(strip + 1);
}

static inline const EgBootW11StripHeader *egboot_w11_next_strip(const EgBootW11StripVertex *vtx_end) {
    return (const EgBootW11StripHeader *)(const void *)vtx_end;
}

static inline void egboot_w11_copy_qwords(EgBootW11Qword *dst, const EgBootW11Qword *src, u32 count) {
    u32 i;
    for (i = 0U; i < count; i++) {
        dst[i] = src[i];
    }
}

static inline void egboot_w11_copy_vec4_to_qword(EgBootW11Qword *dst, const EgBootW11Vec4 *src) {
    dst->floats[0] = src->x;
    dst->floats[1] = src->y;
    dst->floats[2] = src->z;
    dst->floats[3] = src->w;
}

static inline void egboot_w11_copy_vertex_stq(EgBootW11Qword *dst, const EgBootW11StripVertex *src) {
    dst->floats[0] = src->u_00;
    dst->floats[1] = src->v_04;
    dst->floats[2] = src->q_08;
    dst->words[3] = ((u32)(u16)src->pos_idx_0c) | (((u32)(u16)src->color_idx_0e) << 16);
}

static inline s32 egboot_w11_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline void egboot_w11_vftoi0_qword(EgBootW11Qword *dst, const EgBootW11Vec4 *src) {
    dst->swords[0] = egboot_w11_ftoi0_lane(src->x);
    dst->swords[1] = egboot_w11_ftoi0_lane(src->y);
    dst->swords[2] = egboot_w11_ftoi0_lane(src->z);
    dst->swords[3] = egboot_w11_ftoi0_lane(src->w);
}

static inline EgBootW11Qword egboot_w11_vu0_pack_stq(f32 u, f32 v, f32 q) {
    EgBootW11Qword out;
    out.floats[0] = u * q;
    out.floats[1] = v * q;
    out.floats[2] = q;
    out.floats[3] = 0.0f;
    return out;
}

static inline EgBootW11Qword egboot_w11_vu0_pack_lit_rgbaq(EgBootW11Vec4 light_col, EgBootW11Vec4 vtx_col) {
    EgBootW11Qword out;
    f32 r = light_col.x * vtx_col.x;
    f32 g = light_col.y * vtx_col.y;
    f32 b = light_col.z * vtx_col.z;
    f32 cap = light_col.w;
    if (cap < r) {
        r = cap;
    }
    if (cap < g) {
        g = cap;
    }
    if (cap < b) {
        b = cap;
    }
    out.swords[0] = egboot_w11_ftoi0_lane(r);
    out.swords[1] = egboot_w11_ftoi0_lane(g);
    out.swords[2] = egboot_w11_ftoi0_lane(b);
    out.swords[3] = egboot_w11_ftoi0_lane(vtx_col.w);
    return out;
}

/* Lifted Wave 11 functions */
void EgBoot_ProcessOtSceneNodes(void);
EgBootW11Qword *EgBoot_BuildNodeVifChainAlt(
    EgBootW11SceneNode *node,
    EgBootW11OtBucket *ot_bucket,
    EgBootW11Qword *out_pkt);
EgBootW11Qword *EgBoot_BuildNodeVifChainScaled(
    EgBootW11SceneNode *node,
    EgBootW11OtBucket *ot_bucket,
    EgBootW11Qword *out_pkt);
void EgBoot_DrawPauseFadeOverlay(void);
void EgBoot_DrawOverlayRect(const EgBootW11OverlayCmd *cmd);
void EgBoot_SubmitEntityGifLitUnprojected(
    const EgBootW11SceneNode *entity,
    EgBootW11Qword *gif_tag_buf,
    const EgBootW11Qword *prim_gif_tag,
    const EgBootW11MeshDesc *mesh_desc,
    const EgBootW11Qword *vtx_positions,
    const EgBootW11Vec4 *vtx_colors);
void EgBoot_SubmitEntityGifTexturedProj(
    const EgBootW11SceneNode *entity,
    EgBootW11Qword *gif_tag_buf,
    const EgBootW11Qword *prim_gif_tag,
    const EgBootW11MeshDesc *mesh_desc,
    const EgBootW11Qword *vtx_positions,
    const EgBootW11Qword *vtx_colors,
    const EgBootW11Vec4 *vtx_proj);

#endif /* EG_BOOT_NODE_VIF_CHAIN_H */
