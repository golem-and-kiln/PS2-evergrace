#ifndef EG_BOOT_SCENE_NODE_PARTS_H
#define EG_BOOT_SCENE_NODE_PARTS_H

#include "common.h"

#define EGBOOT_W13_MODEL_FLAG_SKINNED 0x1U
#define EGBOOT_W13_SKIP_GROUP_ID 0xFFU
#define EGBOOT_W13_GIF_TAG_LO_TAG 0x412U
#define EGBOOT_W13_GIF_NLOOP_ONE 4U
#define EGBOOT_W13_GIF_FLAG_PRIM 0x10000000U
#define EGBOOT_W13_GIF_REGS_AD 0xEU

typedef struct EgBootW13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW13Vec4;

_Static_assert(sizeof(EgBootW13Vec4) == 0x10, "EgBootW13Vec4 must be 16 bytes");

typedef struct EgBootW13Mat44 {
    EgBootW13Vec4 cols[4];
} EgBootW13Mat44;

_Static_assert(sizeof(EgBootW13Mat44) == 0x40, "EgBootW13Mat44 must be 64 bytes");

typedef union EgBootW13Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW13Qword;

_Static_assert(sizeof(EgBootW13Qword) == 0x10, "EgBootW13Qword must be 16 bytes");

typedef struct EgBootW13LightBlock {
    EgBootW13Mat44 normal_light_mat;
    EgBootW13Mat44 color_light_mat;
} EgBootW13LightBlock;

_Static_assert(sizeof(EgBootW13LightBlock) == 0x80, "EgBootW13LightBlock must be 128 bytes");

typedef struct EgBootW13UserData11C {
    u32 pad_00[4];
    f32 color_scale_10;
} EgBootW13UserData11C;

_Static_assert(sizeof(EgBootW13UserData11C) == 0x14, "EgBootW13UserData11C must be 20 bytes");

typedef struct EgBootW13SubGroup {
    u8 reserved_00;
    u8 part_count;
} EgBootW13SubGroup;

_Static_assert(sizeof(EgBootW13SubGroup) == 0x2, "EgBootW13SubGroup must be 2 bytes");

typedef struct EgBootW13MaterialEntry {
    u8 pad_00[0x38];
    u16 vtx_count_38;
    u16 pad_3a;
    const void *vtx_positions_3c;
    u16 normal_count_40;
    u16 pad_42;
    const void *normals_44;
    u32 pad_48[2];
} EgBootW13MaterialEntry;

typedef struct EgBootW13ScratchSlot {
    void *pos_out_00;
    void *proj_out_04;
    void *color_out_08;
    void *extra_out_0c;
} EgBootW13ScratchSlot;

typedef struct EgBootW13ModelRef {
    EgBootW13MaterialEntry *materials;
    EgBootW13ScratchSlot *scratch_slots;
} EgBootW13ModelRef;

typedef struct EgBootW13ModelHeader {
    u8 group_count;
    u8 flags_01;
    u8 pad_02[6];
    EgBootW13ModelRef *refs_08[6];
    EgBootW13SubGroup *sub_group;
} EgBootW13ModelHeader;

typedef struct EgBootW13Bone EgBootW13Bone;

struct EgBootW13Bone {
    EgBootW13Mat44 local_matrix;
    EgBootW13Mat44 world_matrix;
    EgBootW13Vec4 pos;
    EgBootW13Vec4 rot;
    EgBootW13Bone *first_child;
    EgBootW13Bone *next_sibling;
    u32 flags_lo;
    u8 pad_ac;
    u8 chain_next_index;
    u8 group_id;
    u8 pad_af;
    u32 pad_b0[4];
};

typedef struct EgBootW13BoneTable {
    EgBootW13Bone *bones;
} EgBootW13BoneTable;

typedef struct EgBootW13SceneNode EgBootW13SceneNode;

typedef void (*EgBootW13TransformVertsFn)(
    const void *src_positions,
    void *dst_positions,
    void *dst_proj,
    u32 vtx_count);

typedef void (*EgBootW13NodePartHookFn)(
    EgBootW13SceneNode *node,
    EgBootW13MaterialEntry *mat_entry,
    s32 part_or_bone_idx,
    void *extra_out);

typedef void (*EgBootW13LightVertsFn)(
    const EgBootW13Vec4 *color_vec,
    const void *src_normals,
    void *dst_colors,
    u32 normal_count);

typedef void (*EgBootW13SubmitGifFn)(
    const EgBootW13SceneNode *node,
    EgBootW13Qword *gif_tag_buf,
    const EgBootW13Qword *prim_gif_tag,
    const EgBootW13MaterialEntry *mat_entry,
    const void *vtx_positions,
    const void *vtx_colors,
    const void *vtx_proj,
    const void *vtx_extra);

struct EgBootW13SceneNode {
    u8 pad_00[0x40];
    EgBootW13Mat44 model_view_matrix;
    EgBootW13Mat44 local_matrix;
    u8 pad_c0[0x40];
    EgBootW13Vec4 color_100;
    EgBootW13ModelHeader *skel_meta;
    u32 pad_114;
    EgBootW13BoneTable *bone_table;
    const EgBootW13UserData11C *user_data;
    const EgBootW13LightBlock *light_block;
    EgBootW13TransformVertsFn cb_124;
    EgBootW13NodePartHookFn cb_128;
    EgBootW13LightVertsFn cb_12c;
    EgBootW13SubmitGifFn cb_130;
    u8 pad_134[0x0D];
    u8 vis_stage;
    u8 pad_142[0x0E];
};

typedef struct EgBootW13Vu0State {
    EgBootW13Mat44 mvp_mat;
    EgBootW13Mat44 light_dir_mat;
    EgBootW13Mat44 light_col_mat;
    EgBootW13Vec4 light_col_tmp_a;
    EgBootW13Vec4 light_col_tmp_b;
} EgBootW13Vu0State;

_Static_assert(sizeof(EgBootW13Vu0State) == 0xE0, "EgBootW13Vu0State must be 224 bytes");

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern const EgBootW13Mat44 g_egboot_vif_init_block_a;
extern const EgBootW13Mat44 g_egboot_vif_init_block_b;

/* Static inline VU0 matrix helpers */
static inline EgBootW13Mat44 egboot_w13_vu0_mul_mat33(const EgBootW13Mat44 *lhs, const EgBootW13Mat44 *rhs) {
    EgBootW13Mat44 out;
    s32 col;

    for (col = 0; col < 3; col++) {
        f32 rx = rhs->cols[col].x;
        f32 ry = rhs->cols[col].y;
        f32 rz = rhs->cols[col].z;

        out.cols[col].x = (lhs->cols[0].x * rx) + (lhs->cols[1].x * ry) + (lhs->cols[2].x * rz);
        out.cols[col].y = (lhs->cols[0].y * rx) + (lhs->cols[1].y * ry) + (lhs->cols[2].y * rz);
        out.cols[col].z = (lhs->cols[0].z * rx) + (lhs->cols[1].z * ry) + (lhs->cols[2].z * rz);
        out.cols[col].w = 0.0f;
    }
    out.cols[3].x = 0.0f;
    out.cols[3].y = 0.0f;
    out.cols[3].z = 0.0f;
    out.cols[3].w = 0.0f;
    return out;
}

static inline EgBootW13Mat44 egboot_w13_vu0_mul_mat44(const EgBootW13Mat44 *lhs, const EgBootW13Mat44 *rhs) {
    EgBootW13Mat44 out;
    s32 col;

    for (col = 0; col < 4; col++) {
        f32 rx = rhs->cols[col].x;
        f32 ry = rhs->cols[col].y;
        f32 rz = rhs->cols[col].z;
        f32 rw = rhs->cols[col].w;

        out.cols[col].x = (lhs->cols[0].x * rx) + (lhs->cols[1].x * ry) + (lhs->cols[2].x * rz) + (lhs->cols[3].x * rw);
        out.cols[col].y = (lhs->cols[0].y * rx) + (lhs->cols[1].y * ry) + (lhs->cols[2].y * rz) + (lhs->cols[3].y * rw);
        out.cols[col].z = (lhs->cols[0].z * rx) + (lhs->cols[1].z * ry) + (lhs->cols[2].z * rz) + (lhs->cols[3].z * rw);
        out.cols[col].w = (lhs->cols[0].w * rx) + (lhs->cols[1].w * ry) + (lhs->cols[2].w * rz) + (lhs->cols[3].w * rw);
    }
    return out;
}

/* Lifted Wave 13 functions */
void EgBoot_RenderSceneNodeParts(EgBootW13SceneNode *node, s32 ref_idx);
void EgBoot_RenderSkinnedSceneNodeParts(EgBootW13SceneNode *node, s32 ref_idx);

#endif /* EG_BOOT_SCENE_NODE_PARTS_H */
