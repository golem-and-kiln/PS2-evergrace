#ifndef EG_BOOT_DRAW_OVERLAY_VIF_H
#define EG_BOOT_DRAW_OVERLAY_VIF_H

#include "common.h"

typedef union EgBootW7Qword {
    u32 words[4];
    u64 dwords[2];
    f32 floats[4];
} EgBootW7Qword;

_Static_assert(sizeof(EgBootW7Qword) == 0x10, "EgBootW7Qword must be 16 bytes");

typedef struct EgBootSpriteQword {
    u32 words[4];
} EgBootSpriteQword;

_Static_assert(sizeof(EgBootSpriteQword) == 0x10, "EgBootSpriteQword must be 16 bytes");

typedef struct EgBootW7OtBucket {
    u32 reserved_00;
    u32 head;
} EgBootW7OtBucket;

_Static_assert(sizeof(EgBootW7OtBucket) == 0x8, "EgBootW7OtBucket must be 8 bytes");

typedef struct EgBootW7TransformHolder {
    u8 reserved_00[0x14];
    const EgBootW7Qword *matrix;
} EgBootW7TransformHolder;

typedef struct EgBootW7MeshPart {
    u8 reserved_00[0xAE];
    u8 group_id;
    u8 reserved_AF[0x11];
} EgBootW7MeshPart;

_Static_assert(sizeof(EgBootW7MeshPart) == 0xC0, "EgBootW7MeshPart must be 192 bytes");

typedef struct EgBootW7MaterialEntry {
    u8 reserved_00[0x38];
    u16 active_flag;
    u8 reserved_3A[0x16];
} EgBootW7MaterialEntry;

_Static_assert(sizeof(EgBootW7MaterialEntry) == 0x50, "EgBootW7MaterialEntry must be 80 bytes");

typedef struct EgBootW7SubGroup {
    u8 reserved_00;
    u8 part_count;
} EgBootW7SubGroup;

_Static_assert(sizeof(EgBootW7SubGroup) == 0x2, "EgBootW7SubGroup must be 2 bytes");

typedef struct EgBootW7ModelRef {
    u32 reserved_00;
    u32 vif_addr;
} EgBootW7ModelRef;

_Static_assert(sizeof(EgBootW7ModelRef) == 0x8, "EgBootW7ModelRef must be 8 bytes");

typedef struct EgBootW7ModelHeader {
    u8 group_count;
    u8 flags_01;
    u8 reserved_02[0x0E];
    EgBootW7MaterialEntry *const *materials;
    EgBootW7ModelRef *ref_10;
    EgBootW7ModelRef *ref_14;
    u8 reserved_18[0x08];
    EgBootW7SubGroup *sub_group;
} EgBootW7ModelHeader;

typedef struct EgBootW7StripVertex {
    u32 stq[3];
    s16 pos_idx;
    s16 nrm_idx;
    u32 reserved_10[4];
} EgBootW7StripVertex;

_Static_assert(sizeof(EgBootW7StripVertex) == 0x20, "EgBootW7StripVertex must be 32 bytes");

typedef struct EgBootW7StripHeader {
    u16 prim_flags;
    u16 vertex_count;
    u32 reserved_04;
    u64 tex1_val;
    u64 tex0_alpha_val;
    u64 tex0_tex_val;
    u64 reserved_20;
    u64 clamp_val;
    EgBootW7StripVertex vertices[1];
} EgBootW7StripHeader;

typedef struct EgBootW7StripMesh {
    u8 reserved_00[0x30];
    u16 strip_count;
    u16 reserved_32;
    const EgBootW7StripHeader *first_strip;
} EgBootW7StripMesh;

typedef struct EgBootW7SceneNode EgBootW7SceneNode;

typedef void (*EgBootW7RenderCallback)(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array);

struct EgBootW7SceneNode {
    EgBootW7Qword reserved_00[3];
    EgBootW7Qword pos_block[1];
    EgBootW7Qword matrix_40[4];
    EgBootW7Qword rot_matrix[4];
    EgBootW7Qword reserved_C0[4];
    EgBootW7Qword qword_100;
    EgBootW7ModelHeader *model;
    u32 reserved_114;
    EgBootW7MeshPart *const *mesh_parts;
    EgBootW7TransformHolder *transform_holder;
    void *probe_volume;
    u32 reserved_124[3];
    EgBootW7RenderCallback render_fn;
    s32 ot_index;
    u8 reserved_138[7];
    u8 render_flags;
    u8 reserved_140[12];
    EgBootW7SceneNode *next_node;
};

typedef struct EgBootW7DisplayEnv {
    u8 reserved_00[0x70];
    u64 dispfb2;
    u64 display2;
    u8 reserved_80[0x160];
    u64 dispfb_alt;
    u64 display_alt;
} EgBootW7DisplayEnv;

_Static_assert(sizeof(EgBootW7DisplayEnv) == 0x1F0, "EgBootW7DisplayEnv must be 496 bytes");

typedef struct EgBootW7OverlayConfig {
    u32 active_mask;
} EgBootW7OverlayConfig;

typedef struct EgBootW7PartyStatus {
    u32 flags;
} EgBootW7PartyStatus;

/* Existing canonical globals */
extern s32 g_egcore_display_env_flag;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern EgBootW7DisplayEnv g_egcore_display_env;
extern EgBootW7OverlayConfig g_egscript_overlay_config;
extern EgBootW7PartyStatus g_egcore_party_status;
extern u8 g_eganim_overlay_bank_slots[2][8];
extern EgBootW7SceneNode g_egfield_spawn_pos;

/* New Wave 7 globals */
extern EgBootSpriteQword g_egboot_w7_fullscreen_uv_pair[2];
extern const s32 g_egboot_w7_overlay_slot_order[4];
extern const s32 g_egboot_w7_overlay_flag_bits[4];
extern f32 g_egboot_w7_spawn_depth_step;
extern EgBootW7SceneNode g_egboot_w7_overlay_nodes[4];
extern EgBootW7SceneNode *g_egboot_w7_ot_heads[];
extern const u32 g_egcore_w7_tex_env_targets_a[2];
extern const u32 g_egcore_w7_tex_env_targets_b[2];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_mode1[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_alt_a[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_alt_b[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_mode5[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_common[3];
extern EgBootW7Qword g_egboot_w7_vif_tmpl_node_tail[3];
extern EgBootW7Qword g_egboot_w7_vif_tmpl_node_head[3];
extern EgBootW7Qword g_egboot_w7_vif_tmpl_mesh[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_fallback[3];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_setup_a[4];
extern const EgBootW7Qword g_egboot_w7_vif_tmpl_setup_b[4];

/* External callees */
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern EgBootSpriteQword *EgBoot_AppendSpriteGifQuad(
    EgBootSpriteQword *out_pkt,
    const EgBootSpriteQword *uv_pair,
    const EgBootSpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);
extern void EgCore_CollectTaskSlotContacts(void *entity, void *probe);
extern void func_00109210(void *node);
extern void *func_00121778(void *tex_data);
extern s32 func_0014EEE8(s32 slot_idx, u32 bank_slot, s32 op);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline u32 egboot_w7_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline EgBootW7Qword *egboot_w7_gif_buf(u32 buf_idx) {
    return (EgBootW7Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w7_qwc_diff(const EgBootW7Qword *end_ptr, const EgBootW7Qword *start_ptr) {
    return (u32)(end_ptr - start_ptr);
}

static inline s32 egboot_w7_remaining_qwc(const EgBootW7Qword *cur_ptr, const EgBootW7Qword *base_ptr) {
    return (s32)0x180 - (s32)(cur_ptr - base_ptr);
}

static inline EgBootSpriteQword *egboot_w7_qword_to_sprite(EgBootW7Qword *qw) {
    return (EgBootSpriteQword *)(void *)qw;
}

static inline EgBootW7Qword *egboot_w7_sprite_to_qword(EgBootSpriteQword *sq) {
    return (EgBootW7Qword *)(void *)sq;
}

static inline const EgBootW7StripHeader *egboot_w7_next_strip(const EgBootW7StripVertex *end_vertex) {
    return (const EgBootW7StripHeader *)(const void *)end_vertex;
}

static inline void egboot_w7_copy_qwords(EgBootW7Qword *dst, const EgBootW7Qword *src, u32 count) {
    for (u32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

static inline void egboot_w7_copy_vertex_stq(EgBootW7Qword *dst, const EgBootW7StripVertex *src) {
    dst->words[0] = src->stq[0];
    dst->words[1] = src->stq[1];
    dst->words[2] = src->stq[2];
    dst->words[3] = ((u32)(u16)src->pos_idx) | (((u32)(u16)src->nrm_idx) << 16);
}

/* Lifted Wave 7 functions */
void EgBoot_DrawFullscreenTextureQuad(s32 tbp_offset, void *tex_data, u32 alpha);
void EgBoot_DrawCenterFadeOverlay(u32 r, u32 g, u32 b);
void EgBoot_UpdatePlayerOverlayNodes(void);
EgBootW7Qword *EgBoot_BuildActorVifChain(
    EgBootW7SceneNode *node,
    EgBootW7OtBucket *ot_bucket,
    EgBootW7Qword *out_pkt,
    u32 tag_flags,
    s32 mode);
EgBootW7Qword *EgBoot_BuildActorVifChainAlt(
    EgBootW7SceneNode *node,
    EgBootW7OtBucket *ot_bucket,
    EgBootW7Qword *out_pkt,
    s32 alt_mode);
void EgBoot_SubmitMeshGifTextured(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array);
void EgBoot_SubmitMeshGifAlpha(
    EgBootW7SceneNode *entity,
    EgBootW7Qword *gif_tag_buf,
    const EgBootW7Qword *header_qword,
    const EgBootW7StripMesh *mesh,
    const EgBootW7Qword *pos_array,
    const EgBootW7Qword *nrm_array);

#endif /* EG_BOOT_DRAW_OVERLAY_VIF_H */
