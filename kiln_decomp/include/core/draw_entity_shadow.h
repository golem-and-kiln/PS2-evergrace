#ifndef EG_CORE_DRAW_ENTITY_SHADOW_H
#define EG_CORE_DRAW_ENTITY_SHADOW_H

#include "common.h"
#include "eg_vu0_state.h"

#define EGCORE_W20_BATCH_SKIP_MESH      0xFFU
#define EGCORE_W20_SKEL_SKINNED_BIT     0x01U
#define EGCORE_W20_PASS_CLEAR_TARGET    0x01U
#define EGCORE_W20_PASS_DISPLAY_ENV     0x02U
#define EGCORE_W20_PASS_TEXTURED        0x04U
#define EGCORE_W20_GS_ADC_BIT           0x8000U
#define EGCORE_W20_GS_XY_OVERFLOW_MASK  0xFFFF0000U
#define EGCORE_W20_GS_Z_MAX             0x00FFFFFFU
#define EGCORE_W20_FIXED4_SCALE         16.0f
#define EGCORE_W20_SHADOW_GIF_WORD1     0x303A4000U
#define EGCORE_W20_SHADOW_GIF_WORD2     0x00000412U
#define EGCORE_W20_SHADOW_HDR_WORD0     0x00000002U
#define EGCORE_W20_SHADOW_HDR_WORD1     0x10000000U
#define EGCORE_W20_SHADOW_HDR_WORD2     0x0000000EU
#define EGCORE_W20_MESH_GIF_WORD1       0x10024000U
#define EGCORE_W20_MESH_GIF_WORD2       0x00000004U
#define EGCORE_W20_MESH_TEX_GIF_WORD2   0x00000042U
#define EGCORE_W20_MESH_HDR_WORD0       0x00000001U
#define EGCORE_W20_MESH_HDR_WORD1       0x10000000U
#define EGCORE_W20_MESH_HDR_WORD2       0x00000001U
#define EGCORE_W20_MESH_TEX_HDR_A_WORD0 0x00000004U
#define EGCORE_W20_MESH_TEX_HDR_A_WORD2 0x0000000EU
#define EGCORE_W20_MESH_DMATAG_TAG      0x00000080U

typedef struct EgCoreW20Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW20Vec4;

_Static_assert(sizeof(EgCoreW20Vec4) == 0x10U, "EgCoreW20Vec4 must be 16 bytes");

typedef struct EgCoreW20IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgCoreW20IVec4;

_Static_assert(sizeof(EgCoreW20IVec4) == 0x10U, "EgCoreW20IVec4 must be 16 bytes");

typedef union EgCoreW20Quadword {
    u64 dwords[2];
    u32 words[4];
    s32 swords[4];
    f32 floats[4];
} EgCoreW20Quadword;

_Static_assert(sizeof(EgCoreW20Quadword) == 0x10U, "EgCoreW20Quadword must be 16 bytes");

typedef struct EgCoreW20Mat44 {
    EgCoreW20Vec4 cols[4];
} EgCoreW20Mat44;

_Static_assert(sizeof(EgCoreW20Mat44) == 0x40U, "EgCoreW20Mat44 must be 64 bytes");

typedef struct EgCoreW20MeshDrawHeader {
    u8 pad_00[0x30];
    u16 batch_count;
    u16 pad_32;
    const void *first_batch;
    u16 vert_count;
    u16 pad_3a;
    const EgCoreW20Vec4 *src_verts;
    u8 pad_40[0x10];
} EgCoreW20MeshDrawHeader;

typedef struct EgCoreW20VertBufEntry {
    EgCoreW20IVec4 *dst_verts;
    EgCoreW20Vec4 *dst_stq;
    EgCoreW20Vec4 *aux_verts;
    EgCoreW20Vec4 *dst_proj;
} EgCoreW20VertBufEntry;

typedef struct EgCoreW20PartTable {
    EgCoreW20MeshDrawHeader *meshes;
    EgCoreW20VertBufEntry *vert_bufs;
} EgCoreW20PartTable;

typedef struct EgCoreW20RigDesc {
    u8 pad_00;
    u8 part_count;
    u8 pad_02[2];
} EgCoreW20RigDesc;

typedef struct EgCoreW20SkelMeta {
    u8 part_count;
    u8 flags;
    u8 pad_02[6];
    EgCoreW20PartTable *part_tables[2];
    u32 pad_10[2];
    const void *bounds;
    u32 pad_1c;
    const EgCoreW20RigDesc *rig_desc;
} EgCoreW20SkelMeta;

typedef struct EgCoreW20BoneMatrixEntry {
    EgCoreW20Mat44 matrix;
    u8 pad_40[0x6E];
    u8 mesh_idx;
    u8 pad_af[0x11];
} EgCoreW20BoneMatrixEntry;

_Static_assert(sizeof(EgCoreW20BoneMatrixEntry) == 0xC0U, "EgCoreW20BoneMatrixEntry must be 192 bytes");

typedef struct EgCoreW20BoneState {
    EgCoreW20BoneMatrixEntry *matrices;
} EgCoreW20BoneState;

typedef struct EgCoreW20UserData {
    u8 pad_00[0x14];
    EgCoreW20Mat44 *view_proj_mat;
} EgCoreW20UserData;

typedef struct EgCoreW20EntityNode {
    EgCoreW20Vec4 pos;
    u8 pad_10[0x14];
    f32 yaw;
    u8 pad_28[0x98];
    EgCoreW20Mat44 shadow_mat;
    u8 pad_100[0x10];
    EgCoreW20SkelMeta *skel_meta;
    u32 pad_114;
    EgCoreW20BoneState *bone_state;
    EgCoreW20UserData *user_data;
    u8 pad_120[0x24];
    u8 render_mode;
    u8 pad_145[0xDB];
} EgCoreW20EntityNode;

/* Existing canonical globals */
extern const EgCoreW20Mat44 g_egfield_identity_matrix;
extern EgCoreW20Vec4 g_egboot_vif_init_block_c;

/* Newly named Wave 20 globals */
extern const EgCoreW20Vec4 g_egcore_w20_shadow_uv_center;
extern const f32 g_egcore_w20_neg_half_pi;

/* External callees */
extern u32 Timer_GetTicks(void);
extern void sceVu0RotMatrixY(EgCoreW20Mat44 *dst, const EgCoreW20Mat44 *src, f32 angle);
extern void sceVu0TransMatrix(EgCoreW20Mat44 *dst, const EgCoreW20Mat44 *src, const EgCoreW20Vec4 *vec);
extern void sceVu0RotMatrixX(EgCoreW20Mat44 *dst, const EgCoreW20Mat44 *src, f32 angle);
extern void EgBoot_BuildNodeShadowMatrixScaled(
    EgCoreW20EntityNode *node,
    const EgCoreW20Vec4 *origin_pos,
    f32 uniform_scale);
extern s32 EgCore_IsCullBoxInViewport(const void *bounds);
extern void EgCore_SubmitBlendModePacket(void);
extern void EgCore_SubmitZBufMaskClearPacket(void);
extern void EgCore_ClearRenderTargetRegion(u32 frame_addr);
extern void EgCore_BuildEntityTransformMatrix(
    const EgCoreW20Vec4 *ref_pos,
    const EgCoreW20EntityNode *source,
    EgCoreW20Mat44 *out_matrix,
    f32 scale);
extern void EgCore_SubmitDisplayEnvPacket(void);
extern void EgCore_TransformProjectVertsNoFog(
    const EgCoreW20Vec4 *src_verts,
    EgCoreW20IVec4 *dst_verts,
    void *unused_proj,
    s32 vtx_count);
extern void EgCore_EmitMeshBatchPacket(
    EgCoreW20Quadword *gif_tag_quad,
    const EgCoreW20Quadword *hdr_quad,
    u32 dmatag_tag,
    const EgCoreW20MeshDrawHeader *mesh,
    const EgCoreW20IVec4 *vert_table);
extern void EgCore_EmitTexturedMeshBatchPacket(
    EgCoreW20Quadword *gif_tag_scratch,
    const EgCoreW20Quadword *hdr_quad_b,
    const EgCoreW20Quadword *hdr_quad_a,
    u32 dmatag_tag,
    const EgCoreW20MeshDrawHeader *mesh,
    const EgCoreW20IVec4 *vert_table);
extern void EgCore_EmitStqMeshBatchAtten(
    EgCoreW20Quadword *gif_tag_scratch,
    const EgCoreW20Quadword *hdr_quad,
    const EgCoreW20MeshDrawHeader *mesh,
    const EgCoreW20IVec4 *vert_table,
    const EgCoreW20Vec4 *unused_aux,
    const EgCoreW20Vec4 *uv_q_table,
    const EgCoreW20Vec4 *proj_coords);
extern void EgCore_EmitStqMeshBatch(
    EgCoreW20Quadword *gif_tag_scratch,
    const EgCoreW20Quadword *hdr_quad,
    const EgCoreW20MeshDrawHeader *mesh,
    const EgCoreW20IVec4 *vert_table,
    const EgCoreW20Vec4 *unused_aux,
    const EgCoreW20Vec4 *uv_q_table,
    const EgCoreW20Vec4 *proj_coords);
extern void EgCore_EmitStqMeshBatchSubdiv(
    EgCoreW20Quadword *gif_tag_scratch,
    const EgCoreW20Quadword *hdr_quad,
    const EgCoreW20MeshDrawHeader *mesh,
    const EgCoreW20IVec4 *vert_table,
    const EgCoreW20Vec4 *unused_aux,
    const EgCoreW20Vec4 *uv_q_table,
    const EgCoreW20Vec4 *proj_coords);

/* Static inline VU0 and struct helpers */
static inline void egcore_w20_load_mat1(const EgCoreW20Mat44 *mat) {
    eg_vu0_load_vec4(1, &mat->cols[0]);
    eg_vu0_load_vec4(2, &mat->cols[1]);
    eg_vu0_load_vec4(3, &mat->cols[2]);
    eg_vu0_load_vec4(4, &mat->cols[3]);
}

static inline void egcore_w20_load_mat2(const EgCoreW20Mat44 *mat) {
    eg_vu0_load_vec4(22, &mat->cols[0]);
    eg_vu0_load_vec4(23, &mat->cols[1]);
    eg_vu0_load_vec4(24, &mat->cols[2]);
    eg_vu0_load_vec4(25, &mat->cols[3]);
}

static inline void egcore_w20_load_mat16_19(const EgCoreW20Mat44 *mat) {
    eg_vu0_load_vec4(16, &mat->cols[0]);
    eg_vu0_load_vec4(17, &mat->cols[1]);
    eg_vu0_load_vec4(18, &mat->cols[2]);
    eg_vu0_load_vec4(19, &mat->cols[3]);
}

static inline void egcore_w20_store_ivec4_vf(s32 idx, const EgCoreW20IVec4 *ivec) {
    eg_vu0_load_vec4(idx, ivec);
}

static inline void egcore_w20_init_shadow_packet_quads(
    EgCoreW20Quadword *gif_tag_scratch,
    EgCoreW20Quadword *hdr_quad) {
    gif_tag_scratch->words[0] = 0U;
    gif_tag_scratch->words[1] = EGCORE_W20_SHADOW_GIF_WORD1;
    gif_tag_scratch->words[2] = EGCORE_W20_SHADOW_GIF_WORD2;
    gif_tag_scratch->words[3] = 0U;

    hdr_quad->words[0] = EGCORE_W20_SHADOW_HDR_WORD0;
    hdr_quad->words[1] = EGCORE_W20_SHADOW_HDR_WORD1;
    hdr_quad->words[2] = EGCORE_W20_SHADOW_HDR_WORD2;
    hdr_quad->words[3] = 0U;
}

static inline void egcore_w20_init_mesh_packet_quads(
    u32 textured,
    EgCoreW20Quadword *gif_tag_scratch,
    EgCoreW20Quadword *hdr_quad_b,
    EgCoreW20Quadword *hdr_quad_a) {
    if (textured == 0U) {
        gif_tag_scratch->words[0] = 0U;
        gif_tag_scratch->words[1] = EGCORE_W20_MESH_GIF_WORD1;
        gif_tag_scratch->words[2] = EGCORE_W20_MESH_GIF_WORD2;
        gif_tag_scratch->words[3] = 0U;

        hdr_quad_b->words[0] = EGCORE_W20_MESH_HDR_WORD0;
        hdr_quad_b->words[1] = EGCORE_W20_MESH_HDR_WORD1;
        hdr_quad_b->words[2] = EGCORE_W20_MESH_HDR_WORD2;
        hdr_quad_b->words[3] = 0U;
    } else {
        gif_tag_scratch->words[0] = 0U;
        gif_tag_scratch->words[1] = 0U;
        gif_tag_scratch->words[2] = EGCORE_W20_MESH_TEX_GIF_WORD2;
        gif_tag_scratch->words[3] = 0U;

        hdr_quad_b->words[0] = EGCORE_W20_MESH_HDR_WORD0;
        hdr_quad_b->words[1] = EGCORE_W20_MESH_HDR_WORD1;
        hdr_quad_b->words[2] = EGCORE_W20_MESH_HDR_WORD2;
        hdr_quad_b->words[3] = 0U;

        hdr_quad_a->words[0] = EGCORE_W20_MESH_TEX_HDR_A_WORD0;
        hdr_quad_a->words[1] = EGCORE_W20_MESH_HDR_WORD1;
        hdr_quad_a->words[2] = EGCORE_W20_MESH_TEX_HDR_A_WORD2;
        hdr_quad_a->words[3] = 0U;
    }
}

/* Lifted Wave 20 functions */
void EgCore_DrawEntityMeshPass(
    const EgCoreW20Vec4 *ref_pos,
    const EgCoreW20EntityNode *source,
    u32 frame_addr,
    u32 flags,
    f32 scale);
void EgCore_DrawEntityShadowVolume(
    EgCoreW20EntityNode *node,
    const EgCoreW20Vec4 *origin_pos,
    f32 scale);
void EgCore_DrawEntityShadowProjective(
    const EgCoreW20EntityNode *node,
    const EgCoreW20Vec4 *origin_pos,
    f32 scale);
void EgCore_TransformProjectDualVerts(
    const EgCoreW20Vec4 *src_positions,
    EgCoreW20IVec4 *dst_positions,
    EgCoreW20Vec4 *dst_stq,
    EgCoreW20Vec4 *dst_proj2,
    s32 vtx_count);
void EgCore_TransformProjectDualFogVerts(
    const EgCoreW20Vec4 *src_positions,
    EgCoreW20IVec4 *dst_positions,
    EgCoreW20Vec4 *dst_stq,
    EgCoreW20Vec4 *dst_proj2,
    s32 vtx_count);

#endif /* EG_CORE_DRAW_ENTITY_SHADOW_H */
