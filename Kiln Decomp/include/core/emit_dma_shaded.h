#ifndef EG_CORE_EMIT_DMA_SHADED_H
#define EG_CORE_EMIT_DMA_SHADED_H

#include "common.h"
#include <string.h>

#define EGCORE_W16_SCREEN_X_BASE           0x6C0
#define EGCORE_W16_SCREEN_Y_BASE           0xF20
#define EGCORE_W16_ALPHA_OPAQUE            0x80
#define EGCORE_W16_GIF_PRIM_SPRITE         0x300B4000U
#define EGCORE_W16_GIF_PRIM_SPRITE_ABE     0x302B4000U
#define EGCORE_W16_GIF_PRIM_TEX_STRIP      0x300E4000U
#define EGCORE_W16_GIF_PRIM_TEX_STRIP_ABE  0x302E4000U
#define EGCORE_W16_GIF_PRIM_TRI            0x2005C000U
#define EGCORE_W16_GIF_PRIM_TRI_ABE        0x2025C000U
#define EGCORE_W16_GIF_PRIM_QUAD           0x20264000U
#define EGCORE_W16_GIF_PRIM_RECT           0x20064000U
#define EGCORE_W16_GIF_PRIM_RECT_ALT       0x20064001U
#define EGCORE_W16_GIF_REGS_RGBAQ_XYZ2     0x51U
#define EGCORE_W16_GIF_REGS_ST_RGBAQ_XYZ2  0x512U

typedef struct EgCoreW16BoxSpec {
    s16 width;
    s16 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCoreW16BoxSpec;

typedef struct EgCoreW16Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW16Vec4;

typedef struct EgCoreW16Keyframe {
    u16 frame;
    u16 duration;
    u32 reserved_04[3];
    EgCoreW16Vec4 pos;
    EgCoreW16Vec4 pos_in_tan;
    EgCoreW16Vec4 pos_out_tan;
    EgCoreW16Vec4 rot;
    EgCoreW16Vec4 rot_in_tan;
    EgCoreW16Vec4 rot_out_tan;
    EgCoreW16Vec4 morph_scale;
} EgCoreW16Keyframe;

typedef struct EgCoreW16TrackDesc {
    u16 keyframe_count;
    u16 reserved_02;
    u32 reserved_04;
    u32 key_offset;
    u32 reserved_0c[9];
} EgCoreW16TrackDesc;

typedef struct EgCoreW16AnimClip {
    u8 anim_id;
    u8 reserved_01[0x13];
    EgCoreW16TrackDesc *tracks;
} EgCoreW16AnimClip;

typedef struct EgCoreW16AnimCtrl {
    u8 clip_count;
    u8 bone_count;
    u8 reserved_02;
    u8 root_bone;
    EgCoreW16AnimClip *clips;
} EgCoreW16AnimCtrl;

typedef struct EgCoreW16ModelRig {
    u8 reserved_00;
    u8 flags;
    u8 reserved_02[0x1E];
    EgCoreW16AnimCtrl *anim_ctrl;
} EgCoreW16ModelRig;

struct EgCoreW16BoneTail;

typedef union EgCoreW16BoneLink {
    u64 flags_18;
    struct EgCoreW16BoneTail *target_tail;
    struct {
        u32 target_ptr;
        u8 key_idx;
        u8 reserved_1d[3];
    } fields;
} EgCoreW16BoneLink;

typedef struct EgCoreW16BoneTail {
    EgCoreW16Vec4 rot;
    u8 reserved_10[8];
    EgCoreW16BoneLink link;
    EgCoreW16Vec4 extra_angles;
} EgCoreW16BoneTail;

typedef struct EgCoreW16BoneNode {
    u8 body[0x80];
    EgCoreW16Vec4 pos;
    EgCoreW16BoneTail tail;
} EgCoreW16BoneNode;

typedef struct EgCoreW16RootMotion {
    EgCoreW16Vec4 pos;
    EgCoreW16Vec4 saved_pos;
    EgCoreW16Vec4 delta;
} EgCoreW16RootMotion;

typedef struct EgCoreW16AnimWork {
    EgCoreW16BoneNode *bones;
    u8 anim_id;
    u8 prev_anim_id;
    u16 cur_frame;
    u16 target_frame;
    u16 loop_frame;
    u32 reserved_0c[2];
    EgCoreW16RootMotion *root_motion;
    f32 cur_time;
    f32 step_speed;
} EgCoreW16AnimWork;

typedef struct EgCoreW16Entity {
    u8 reserved_000[0x110];
    EgCoreW16ModelRig *rig;
    u32 reserved_114;
    EgCoreW16AnimWork *anim_work;
} EgCoreW16Entity;

/* Existing canonical globals */
extern u32 *g_egcore_gif_cursor;

/* New Wave 16 globals */
extern f32 g_egcore_w16_rot_step_min_a;
extern f32 g_egcore_w16_rot_step_min_b;

/* Existing canonical callees */
extern s32 ActorModel_HasPartTag(const EgCoreW16Entity *entity, s32 target_tag);
extern void EgCore_SelectModelAnimClip(EgCoreW16Entity *entity, s32 clip_id);
extern void EgCore_UpdateModelMatrixAndQuad(EgCoreW16Entity *entity);
extern void EgField_EvalHermiteVec4(
    EgCoreW16Vec4 *out_vec,
    const EgCoreW16Vec4 *p0,
    const EgCoreW16Vec4 *p1,
    const EgCoreW16Vec4 *m0,
    const EgCoreW16Vec4 *m1,
    f32 t);
extern s32 EgUtil_StepAngleVec3Linear(
    EgCoreW16Vec4 *target,
    EgCoreW16Vec4 *current,
    f32 ratio,
    f32 min_step);
extern f32 EgUtil_WrapAngle(f32 angle);

/* Pure inline helpers */
static inline u32 egcore_w16_f32_to_bits(f32 value) {
    u32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline void egcore_w16_write_u64_words(u32 *dst, u64 value) {
    dst[0] = (u32)(value & 0xFFFFFFFFULL);
    dst[1] = (u32)(value >> 32);
}

static inline const EgCoreW16Keyframe *egcore_w16_keyframe_at(
    const EgCoreW16AnimClip *clip,
    u32 key_offset,
    u32 key_idx) {
    const u8 *base = (const u8 *)clip->tracks + key_offset;

    return (const EgCoreW16Keyframe *)(const void *)(base + (key_idx << 7));
}

static inline EgCoreW16Vec4 egcore_w16_vec_add_xyz(EgCoreW16Vec4 a, EgCoreW16Vec4 b) {
    EgCoreW16Vec4 out;

    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgCoreW16Vec4 egcore_w16_vec_sub_xyz(EgCoreW16Vec4 a, EgCoreW16Vec4 b) {
    EgCoreW16Vec4 out;

    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline const EgCoreW16Vec4 *egcore_w16_bone_delta_vec(
    const EgCoreW16BoneTail *target) {
    return (const EgCoreW16Vec4 *)(const void *)((const u8 *)target + 0xB0);
}

/* Lifted functions */
void EgCore_EmitDmaShadedAlphaQuad(
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 alpha0,
    s32 alpha1,
    s32 alpha2,
    s32 alpha3,
    s32 color,
    s32 z_val);

void EgCore_EmitDmaShadedColorRect(
    s32 x,
    s32 y,
    s32 w,
    s32 h,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 c3,
    s32 z_val);

void EgCore_EmitDmaTexSpriteBounds(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x0,
    s32 x1,
    s32 y0,
    s32 y1,
    s32 alpha,
    s32 color,
    s32 z_val);

void EgCore_EmitDmaShadedTexAlphaQuad(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 alpha0,
    s32 alpha1,
    s32 alpha2,
    s32 alpha3,
    s32 color,
    s32 z_val);

void EgCore_EmitDmaShadedTexRect(
    const u64 *tex0_data,
    const EgCoreW16BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 c3,
    s32 z_val);

void EgCore_EmitDmaShadedTriangle(
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 alpha,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 z_val);

s32 EgField_CancelActiveEntityAction(EgCoreW16Entity *entity, s32 mode);

#endif /* EG_CORE_EMIT_DMA_SHADED_H */
