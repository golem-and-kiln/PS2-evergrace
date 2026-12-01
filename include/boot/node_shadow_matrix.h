#ifndef EG_BOOT_NODE_SHADOW_MATRIX_H
#define EG_BOOT_NODE_SHADOW_MATRIX_H

#include "common.h"

#define EGBOOT_DMAC_VIF1 ((volatile EgBootDmacVif1Chan *)0x10009000)
#define EGBOOT_DMAC_CHCR_STR 0x100U
#define EGBOOT_DMAC_CHCR_TTE 0x40U
#define EGBOOT_DMA_CHAN_VIF1 1

#define EGBOOT_VSYNC_CYCLE_THRESHOLD 0x25863
#define EGBOOT_GS_HALF_OFFSET_CENTER 0x800
#define EGBOOT_CHILD_FLAG_UPDATE 0x1U

typedef struct EgBootDmacVif1Chan {
    u32 chcr;
    u32 pad_04[3];
    const void *madr;
    u32 pad_14[3];
    u32 qwc;
    u32 pad_24[3];
    const void *tadr;
} EgBootDmacVif1Chan;

typedef struct EgBootSceDmaChan {
    u32 chcr;
} EgBootSceDmaChan;

typedef struct EgBootGsDrawEnv {
    u64 pad_00[4];
    u64 xyoffset;
    u64 pad_28[11];
} EgBootGsDrawEnv;

typedef struct EgBootGsDBuffDc {
    u64 disp_pad[12];
    EgBootGsDrawEnv draw01;
    EgBootGsDrawEnv draw02;
    u64 clear_pad[14];
    EgBootGsDrawEnv draw11;
    EgBootGsDrawEnv draw12;
} EgBootGsDBuffDc;

typedef struct EgBootGsOffsetTarget {
    u64 pad_00[10];
    u64 xyoffset;
} EgBootGsOffsetTarget;

typedef struct EgBootVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootVec4;

typedef struct EgBootMatrix4x4 {
    EgBootVec4 cols[4];
} EgBootMatrix4x4;

typedef struct EgBootCameraView {
    EgBootMatrix4x4 view_matrix;
    u32 pad_40[16];
    EgBootVec4 camera_pos;
} EgBootCameraView;

typedef struct EgBootNodeChildHeader {
    u8 pad_00;
    u8 child_flags;
} EgBootNodeChildHeader;

typedef struct EgBootNodeRenderLink {
    u32 pad_00[5];
    EgBootMatrix4x4 *target_matrix;
} EgBootNodeRenderLink;

typedef struct EgBootTransformNode {
    EgBootVec4 pos;
    u32 pad_10[4];
    EgBootVec4 rot;
    EgBootVec4 scale;
    EgBootMatrix4x4 model_view_matrix;
    EgBootMatrix4x4 local_matrix;
    u32 pad_c0[20];
    EgBootNodeChildHeader *child_list;
    u32 pad_114[2];
    EgBootNodeRenderLink *render_link;
    u32 pad_120[55];
    f32 extra_yaw;
    u8 pad_200[25];
    u8 flip_x_flag;
    u8 pad_21a[6];
} EgBootTransformNode;

extern const u8 g_egboot_vif1_packet_0[];
extern const u8 g_egboot_vif1_packet_1[];
extern const u8 g_egboot_vif1_packet_2[];

extern s32 g_egcore_display_env_flag;
extern s32 g_eganim_active_buffer;
extern s32 g_egboot_field_skip_count;
extern EgBootGsOffsetTarget *g_egboot_gs_offset_target_b;
extern EgBootGsOffsetTarget *g_egboot_gs_offset_target_a;
extern EgBootGsDBuffDc g_egcore_display_env;

extern const EgBootMatrix4x4 g_egfield_identity_matrix;
extern EgBootCameraView g_egboot_camera_view;
extern f32 g_egboot_rot_yaw_offset_a;
extern f32 g_egboot_rot_yaw_offset_b;
extern f32 g_egboot_rot_yaw_offset_c;
extern f32 g_egboot_rot_yaw_offset_d;
extern f32 g_egboot_shadow_pitch_a;
extern f32 g_egboot_shadow_pitch_b;
extern f32 g_egboot_shadow_pitch_c;
extern const EgBootVec4 g_egboot_shadow_offset_vec;

extern EgBootSceDmaChan *sceDmaGetChan(s32 chan_id);
extern void SCE__sceDmaSend(EgBootSceDmaChan *chan, const void *addr);
extern s32 sceGsSyncV(s32 mode);
extern void SCE__internal_sub_001BD4F8(EgBootGsDrawEnv *draw_env, s32 center_x, s32 center_y, s16 half_offset);
extern void SCE__internal_sub_001BD580(EgBootGsDrawEnv *draw_env, s32 center_x, s32 center_y, s16 half_offset);
extern void FlushCache(s32 mode);
extern s32 sceGsSwapDBuffDc(EgBootGsDBuffDc *dbuff, s32 buff_id);
extern void sceVu0RotMatrixX(EgBootMatrix4x4 *dst, const EgBootMatrix4x4 *src, f32 angle);
extern void sceVu0RotMatrixY(EgBootMatrix4x4 *dst, const EgBootMatrix4x4 *src, f32 angle);
extern void sceVu0RotMatrixZ(EgBootMatrix4x4 *dst, const EgBootMatrix4x4 *src, f32 angle);
extern void sceVu0TransMatrix(EgBootMatrix4x4 *dst, const EgBootMatrix4x4 *src, const EgBootVec4 *trans);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgBoot_UpdateNodeSkeleton(EgBootTransformNode *node);

void EgBoot_SendVif1Packet(s32 packet_index);
s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
s32 EgBoot_SyncAndSwapDisplayBuffersNoFlush(s32 frame_cycles);
void EgBoot_UpdateNodeTransformFlip(EgBootTransformNode *node);
void EgBoot_UpdateNodeTransformModeB(EgBootTransformNode *node);
void EgBoot_UpdateNodeTransformModeC(EgBootTransformNode *node);
void EgBoot_UpdateNodeTransformYawOffset(EgBootTransformNode *node);
void EgBoot_BuildNodeShadowMatrixScaled(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale);
void EgBoot_BuildNodeShadowMatrixRelative(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale);
void EgBoot_BuildNodeShadowMatrixHeightOnly(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale);

#endif /* EG_BOOT_NODE_SHADOW_MATRIX_H */
