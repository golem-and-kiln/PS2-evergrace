#ifndef EG_BOOT_NODE_TRANSFORM_WRITE_H
#define EG_BOOT_NODE_TRANSFORM_WRITE_H

#include "common.h"

#define EGBOOT_W12_DMAC_CHCR_ACTIVE 0x100U
#define EGBOOT_W12_GIF_D2_CHCR ((volatile u32 *)(uintptr_t)0x1000A000U)
#define EGBOOT_W12_GIF_D2_MADR ((volatile u32 *)(uintptr_t)0x1000A010U)
#define EGBOOT_W12_GIF_D2_QWC ((volatile u32 *)(uintptr_t)0x1000A020U)

#define EGBOOT_W12_PKT_PACKED4X16_PHYS 0x0177A1C0U
#define EGBOOT_W12_PKT_PACKED4X16_UNCACHED ((volatile EgBootW12GsAdPacket *)(uintptr_t)0x2177A1C0U)

typedef struct EgBootW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW12Vec4;

_Static_assert(sizeof(EgBootW12Vec4) == 0x10, "EgBootW12Vec4 must be 16 bytes");

typedef struct EgBootW12Mat44 {
    EgBootW12Vec4 cols[4];
} EgBootW12Mat44;

_Static_assert(sizeof(EgBootW12Mat44) == 0x40, "EgBootW12Mat44 must be 64 bytes");

typedef union EgBootW12Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW12Qword;

_Static_assert(sizeof(EgBootW12Qword) == 0x10, "EgBootW12Qword must be 16 bytes");

typedef struct EgBootW12GsAdPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 data;
    u64 addr;
} EgBootW12GsAdPacket;

_Static_assert(sizeof(EgBootW12GsAdPacket) == 0x20, "EgBootW12GsAdPacket must be 32 bytes");

typedef struct EgBootW12DisplayEnv {
    u8 reserved_00[0x70];
    u64 dispfb2;
    u64 display2;
    u8 reserved_80[0x160];
    u64 dispfb_alt;
    u64 display_alt;
    u8 reserved_1f0[0x10];
} EgBootW12DisplayEnv;

_Static_assert(sizeof(EgBootW12DisplayEnv) == 0x200, "EgBootW12DisplayEnv must be 512 bytes");

typedef struct EgBootW12OverlayCmd {
    u64 pad_00;
    u64 alpha_reg_08;
    u32 pad_10[8];
    EgBootW12Vec4 color_vec_30;
} EgBootW12OverlayCmd;

_Static_assert(sizeof(EgBootW12OverlayCmd) == 0x40, "EgBootW12OverlayCmd must be 64 bytes");

typedef struct EgBootW12EnvMatrices {
    EgBootW12Mat44 mat_00;
    EgBootW12Mat44 mat_40;
    EgBootW12Mat44 mat_80;
    EgBootW12Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgBootW12EnvMatrices;

_Static_assert(sizeof(EgBootW12EnvMatrices) == 0xE0, "EgBootW12EnvMatrices must be 224 bytes");

typedef struct EgBootW12ModelFlags24 {
    u8 width_shift_00;
    u8 pad_01[0x17];
    u8 width_shift_18;
    u8 pad_19[0x118];
    u8 width_shift_131;
} EgBootW12ModelFlags24;

_Static_assert(sizeof(EgBootW12ModelFlags24) == 0x132, "EgBootW12ModelFlags24 must be 306 bytes");

typedef struct EgBootW12MaterialEntry {
    u8 reserved_00[0x38];
    u16 active_flag_38;
    u16 default_flag_3a;
    u8 reserved_3c[0x14];
} EgBootW12MaterialEntry;

_Static_assert(sizeof(EgBootW12MaterialEntry) == 0x50, "EgBootW12MaterialEntry must be 80 bytes");

typedef struct EgBootW12MaterialRef {
    EgBootW12MaterialEntry *materials;
} EgBootW12MaterialRef;

typedef struct EgBootW12RigPart {
    u8 group_count_00;
    u8 pad_01[7];
    EgBootW12MaterialRef *mat_ref_08;
    u8 pad_0c[0x18];
    const EgBootW12ModelFlags24 *flags_24;
    u32 pad_28[2];
    void *tex_ptr_30;
    u32 pad_34[3];
} EgBootW12RigPart;

typedef struct EgBootW12SceneNode {
    EgBootW12Vec4 pos;
    u32 pad_10[4];
    EgBootW12Vec4 rot;
    EgBootW12Vec4 scale;
    EgBootW12Mat44 model_view_matrix;
    EgBootW12Mat44 local_matrix;
    EgBootW12Mat44 world_view_matrix;
    u32 pad_100[4];
    EgBootW12RigPart *skel_meta;
    u8 pad_114[0x2D];
    u8 flag_141;
    u8 pad_142[4];
    u8 field_146;
    u8 pad_147[9];
} EgBootW12SceneNode;

typedef struct EgBootW12SceneNode220 {
    EgBootW12SceneNode base;
    u8 pad_150[0xC9];
    u8 sub_mode_219;
    u8 pad_21a[6];
} EgBootW12SceneNode220;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgBootW12RigPart *g_egfield_camera_ptr;
extern void *g_egmenu_w6_equip_bg_tex;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern EgBootW12DisplayEnv g_egcore_display_env;
extern s32 g_egcore_display_env_flag;
extern const EgBootW12Mat44 g_egfield_identity_matrix;
extern EgBootW12Vec4 g_egfield_w8_cam_pos;
extern EgBootW12EnvMatrices g_egfield_env_matrices;

/* New Wave 12 globals */
extern f32 g_egboot_w12_y_reflect_scale;

/* External callees */
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void sceVu0RotMatrixY(EgBootW12Mat44 *dst, const EgBootW12Mat44 *src, f32 angle);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline u8 egboot_w12_node_sub_mode(const EgBootW12SceneNode *node) {
    return ((const EgBootW12SceneNode220 *)(const void *)node)->sub_mode_219;
}

static inline EgBootW12Qword *egboot_w12_gif_buf(u32 buf_idx) {
    return (EgBootW12Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w12_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egboot_w12_qwc_diff(const EgBootW12Qword *end_ptr, const EgBootW12Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline void egboot_w12_vftoi0_qword(EgBootW12Qword *dst, const EgBootW12Vec4 *src) {
    dst->swords[0] = (s32)src->x;
    dst->swords[1] = (s32)src->y;
    dst->swords[2] = (s32)src->z;
    dst->swords[3] = (s32)src->w;
}

static inline EgBootW12Vec4 egboot_w12_vu0_sub_xyz(EgBootW12Vec4 a, EgBootW12Vec4 b) {
    EgBootW12Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW12Vec4 egboot_w12_vu0_add_xyz(EgBootW12Vec4 a, EgBootW12Vec4 b) {
    EgBootW12Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW12Mat44 egboot_w12_vu0_mul_mat44(const EgBootW12Mat44 *lhs, const EgBootW12Mat44 *rhs) {
    EgBootW12Mat44 out;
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

/* Lifted Wave 12 functions */
void EgBoot_WriteGsRegPacked4x16(s32 reg, s32 val_a, s32 val_b, s32 val_c, s32 val_d);
void EgBoot_UploadNodeEquipTexture(EgBootW12SceneNode *node);
void EgBoot_UpdateNodeTransformYReflect(EgBootW12SceneNode *node);
void EgBoot_UpdateNodeTransformFull(EgBootW12SceneNode *node);
u32 EgBoot_SelectNodeMaterialFrame(EgBootW12SceneNode *node, u32 anim_frame);
void EgBoot_SubmitSpriteOverlayGif(const EgBootW12OverlayCmd *cmd);

#endif /* EG_BOOT_NODE_TRANSFORM_WRITE_H */
