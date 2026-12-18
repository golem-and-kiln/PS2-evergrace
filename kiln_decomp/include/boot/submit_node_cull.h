#ifndef EG_BOOT_SUBMIT_NODE_CULL_H
#define EG_BOOT_SUBMIT_NODE_CULL_H

#include "common.h"

#define EGBOOT_DMAC_GIF_CHCR ((volatile EgBootDmacGifStatus *)0x1000A000)
#define EGBOOT_DMAC_CHCR_ACTIVE 0x100U
#define EGBOOT_SCREEN_CENTER_XY 2048.0f
#define EGBOOT_VIEW_ZMIN 20.0f
#define EGBOOT_VIEW_NEARZ 1.0f
#define EGBOOT_VIEW_FARZ 262144.0f
#define EGBOOT_BONE_BILLBOARD_FLAG 0x0200U
#define EGBOOT_OT_MIN_BUCKET 0x78
#define EGBOOT_OT_SPLIT_BUCKET 0xA2
#define EGBOOT_OT_MAX_BUCKET 0xC0
#define EGBOOT_ENTITY_COUNT_1B0 32
#define EGBOOT_ENTITY_COUNT_220 32
#define EGBOOT_ENTITY_COUNT_250 8

typedef void (*EgBootEntityCallback)(void);

typedef struct EgBootDmacGifStatus {
    u32 chcr;
} EgBootDmacGifStatus;

typedef struct EgBootW5Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW5Vec4;

typedef struct EgBootW5Matrix4x4 {
    EgBootW5Vec4 cols[4];
} EgBootW5Matrix4x4;

typedef struct EgBootW5CameraView {
    EgBootW5Matrix4x4 view_matrix;
    u32 pad_40[16];
    EgBootW5Vec4 camera_pos;
} EgBootW5CameraView;

typedef struct EgBootCameraControl {
    u32 pad_00[16];
    EgBootW5CameraView view;
    f32 pitch;
    f32 yaw;
} EgBootCameraControl;

typedef struct EgBootFrustumCone {
    s32 enable_cone_cull;
    f32 origin_x;
    f32 origin_z;
    f32 left_sin;
    f32 left_cos;
    f32 right_sin;
    f32 right_cos;
} EgBootFrustumCone;

typedef struct EgBootSkelHeader {
    u8 pad_00;
    u8 bone_count;
    u8 pad_02[14];
    const u8 *chain_count_ptr;
} EgBootSkelHeader;

typedef struct EgBootSkelMeta {
    u32 pad_00[8];
    EgBootSkelHeader *header;
} EgBootSkelMeta;

typedef struct EgBootBone {
    EgBootW5Matrix4x4 local_matrix;
    EgBootW5Matrix4x4 world_matrix;
    EgBootW5Vec4 pos;
    EgBootW5Vec4 rot;
    struct EgBootBone *first_child;
    struct EgBootBone *next_sibling;
    u32 flags_lo;
    u8 pad_ac;
    u8 chain_next_index;
    u16 flags_hi;
    u32 pad_b0[4];
} EgBootBone;

typedef struct EgBootBoneTable {
    EgBootBone *bones;
} EgBootBoneTable;

typedef struct EgBootSkelNode {
    EgBootW5Vec4 pos;
    u32 pad_10[4];
    EgBootW5Vec4 rot;
    EgBootW5Vec4 scale;
    EgBootW5Matrix4x4 model_view_matrix;
    EgBootW5Matrix4x4 local_matrix;
    u32 pad_c0[20];
    EgBootSkelMeta *skel_meta;
    u32 pad_114;
    EgBootBoneTable *bone_table;
} EgBootSkelNode;

typedef struct EgBootEntityFlags24 {
    u8 pad_00[26];
    u8 force_ot_table_b_1a;
    u8 pad_1b[0x118]; /* 280 bytes: places flag_133 at PS2 offset 0x133 and flag_13b at 0x13B */
    u8 alt_ot_table_b_133;
    u8 pad_134[7];
    u8 split_ot_bucket_13b;
} EgBootEntityFlags24;

typedef struct EgBootEntityMeta {
    u32 pad_00[6];
    const void *cull_box;
    u32 pad_1c[2];
    const EgBootEntityFlags24 *flags_24;
} EgBootEntityMeta;

typedef struct EgBootRenderEntityCommon {
    EgBootW5Vec4 pos;
    u32 pad_10[4];
    EgBootW5Vec4 rot;
    EgBootW5Vec4 scale;
    EgBootW5Matrix4x4 model_view_matrix;
    EgBootW5Matrix4x4 local_matrix;
    u32 pad_c0[20];
    EgBootEntityMeta *skel_meta;
    u32 pad_114[3];
    void *user_data;
    EgBootEntityCallback cb_124;
    EgBootEntityCallback cb_128;
    EgBootEntityCallback cb_12c;
    EgBootEntityCallback cb_130;
    s32 ot_bucket;
    u8 pad_138[6];
    u8 ot_split_mode_13e;
    u8 ot_list_flag;
    u8 pad_140[2];
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 needs_subdiv_144;
    u8 vis_stage;
    u8 pad_146[6];
    void *ot_next;
    u32 pad_150[24];
} EgBootRenderEntityCommon;

typedef struct EgBootRenderEntity220 {
    EgBootRenderEntityCommon base;
    u8 pad_1b0[64];
    u8 active_flag_1f0;
    u8 pad_1f1[33];
    s8 signed_flag_212;
    u8 pad_213[13];
} EgBootRenderEntity220;

typedef struct EgBootRenderEntity250 {
    EgBootRenderEntityCommon base;
    u8 pad_1b0[160];
} EgBootRenderEntity250;

typedef struct EgBootUiOverlayState {
    u32 flags_00;
    u8 pad_04[11];
    u8 active_0f;
    u8 pad_10[21];
    u8 exit_flag_25;
    u8 pad_26[20];
    s16 timer_3a;
    u8 pad_3c[10];
    s16 state_46;
} EgBootUiOverlayState;

typedef struct EgBootLoadMenuState {
    u8 pad_00[913];
    u8 mode_391;
    u8 pad_392[104];
    u8 load_menu_flag_3fa;
    u8 pad_3fb[239];
    u8 confirm_lock_4ea;
} EgBootLoadMenuState;

typedef struct EgBootMenuGraphics {
    s32 status;
    u32 pad_04[3];
    union {
        u8 active;
        u8 active_10;
    };
    u8 pad_11[3];
} EgBootMenuGraphics;

typedef struct EgBootMenuSpriteDim {
    u32 pad_00;
    s32 height_04;
} EgBootMenuSpriteDim;

extern const EgBootW5Matrix4x4 g_egfield_identity_matrix;
extern EgBootW5Matrix4x4 g_egfield_proj_basis_b;
extern EgBootW5Matrix4x4 g_egfield_proj_basis_a;
extern f32 g_eganim_shared_scalar;
extern f32 g_egboot_aspect_y_a;
extern f32 g_egboot_zmax_a;
extern f32 g_egboot_zmax_b;
extern f32 g_egboot_aspect_y_b;
extern f32 g_egboot_zmax_c;
extern f32 g_egboot_zmax_d;
extern f32 g_egboot_screen_offset_x;
extern f32 g_egboot_screen_offset_y;

extern EgBootCameraControl g_egfield_env_matrices;
extern f32 g_egboot_billboard_yaw_offset;
extern f32 g_egboot_cull_draw_distance;
extern s32 g_egcore_overlay_locked;

extern f32 g_egboot_cull_pitch_limit_220;
extern f32 g_egboot_cull_fov_base_220;
extern f32 g_egboot_cull_back_offset_220;
extern f32 g_egboot_ot_depth_scale_220;

extern f32 g_egboot_cull_pitch_limit_1b0;
extern f32 g_egboot_cull_fov_base_1b0;
extern f32 g_egboot_cull_back_offset_1b0;
extern f32 g_egboot_ot_depth_scale_1b0;

extern f32 g_egboot_cull_pitch_limit_250;
extern f32 g_egboot_cull_fov_base_250;
extern f32 g_egboot_cull_back_offset_250;
extern f32 g_egboot_ot_depth_scale_250;

extern EgBootRenderEntity220 g_egboot_static_nodes_220[EGBOOT_ENTITY_COUNT_220];
extern EgBootRenderEntityCommon g_egboot_static_nodes_1b0[EGBOOT_ENTITY_COUNT_1B0];
extern EgBootRenderEntity250 g_egrender_effect_slots[EGBOOT_ENTITY_COUNT_250];
extern void *g_egboot_slot_id_table_a[EGBOOT_OT_MAX_BUCKET];
extern void *g_egboot_slot_id_table_b[EGBOOT_OT_MAX_BUCKET];

extern s32 g_egequip_default_state_id;
extern s32 g_egrender_active_command_id;
extern EgBootUiOverlayState g_eganim_stream_monitor;
extern const char g_egboot_load_exit_prompt[];
extern const char g_egboot_diag_fmt_0[];
extern const char g_egboot_diag_fmt_1[];
extern const char g_egboot_diag_fmt_2[];
extern const char g_egboot_diag_fmt_3[];
extern const char g_egboot_diag_fmt_4[];
extern s32 g_egboot_boot_status_arg;
extern EgBootLoadMenuState g_egcombat_submenu;
extern u8 g_eganim_subsys_request;
extern void *g_egboot_tex_data_ptr;
extern s32 g_egcore_gif_buffers[];
extern u32 g_egcore_gif_buffer_index;
extern s32 g_egcore_gif_cursor;
extern EgBootMenuSpriteDim g_egcore_hud_overlay;
extern EgBootMenuGraphics g_egscript_overlay_config;
extern u32 g_egcore_party_status;
extern s32 g_eganim_scene_slot;

extern void sceVu0RotMatrixX(EgBootW5Matrix4x4 *dst, const EgBootW5Matrix4x4 *src, f32 angle);
extern void sceVu0RotMatrixY(EgBootW5Matrix4x4 *dst, const EgBootW5Matrix4x4 *src, f32 angle);
extern void sceVu0RotMatrixZ(EgBootW5Matrix4x4 *dst, const EgBootW5Matrix4x4 *src, f32 angle);
extern void sceVu0TransMatrix(EgBootW5Matrix4x4 *dst, const EgBootW5Matrix4x4 *src, const EgBootW5Vec4 *trans);
extern void sceVu0ViewScreenMatrix(EgBootW5Matrix4x4 *mat, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy, f32 zmin, f32 zmax, f32 nearz, f32 farz);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern s32 sprintf(char *dst, const char *fmt, ...);
extern s32 sceGsSyncPath(s32 mode, u16 timeout);
extern void FlushCache(s32 mode);

extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgBoot_UpdateNodeTransformFlip(EgBootRenderEntityCommon *node);
extern void EgBoot_UpdateNodeTransformModeB(EgBootRenderEntityCommon *node);
extern void EgBoot_UpdateNodeTransformYawOffset(EgBootRenderEntityCommon *node);

extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c);
extern void EgBoot_DrawFullscreenTextureQuad(s32 slot, s32 status_arg, s32 pad_state);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgBoot_DrawCenterFadeOverlay(s32 param_a, s32 param_b, s32 param_c);
extern void EgBoot_LightClampVerts(void);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_TransformProjectClipVerts(void);
extern void EgCore_CollectTaskSlotContacts(EgBootRenderEntityCommon *node, void *user_data);
extern void EgCore_EmitDmaAaLine(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 stride, s32 tex_h, s32 mode);
extern void EgCore_FlushGifPacket(s32 param_a);
extern s32 EgField_IsCullBoxVisible(const void *cull_box);
extern s32 EgScript_CalcSlotGroupCompletionPercent(s32 slot);
extern s32 EgScript_CalcFlagCompletionPercent(void);
extern void EgCombat_UpdateLoadMenuOverlay(EgBootLoadMenuState *menu_state);
extern void EgRender_ResetCommandSlots(void);
extern void EgAnim_InitDefaultStreamLayout(void);
extern void EgAnim_SetFrameLimit(s32 mode);
extern void EgAnim_InitStreamDialogBox(const char *msg, s32 param_b, s32 param_c, s32 param_d, s32 param_e);
extern void EgAnim_StepStreamMonitor(void);
extern void EgAnim_RenderStreamOverlay(void);
extern void EgAnim_ResetDrawQueueCount(void);
extern void EgWorld_UpdateSoundChannels(void);
extern void EgWorld_FlushFadeOutChannels(void);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern s32 Math_StepTowardS32(s32 mask, s32 *out_pad, s32 count);
extern void EgUtil_StartCdRead(s32 slot, s32 buf_addr, s32 size, s32 stride);
extern void EgUtil_PollCdStream(s32 slot);

void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset);
s32 EgBoot_RunLoadOrExitMenu(void);
void EgBoot_RunMemoryCardBootCheck(void);
void EgBoot_CullAndSubmitDynamicNodes220(void);
void EgBoot_CullAndSubmitStaticNodes1B0(void);
void EgBoot_CullAndSubmitEntityNodes250(void);
void EgBoot_UpdateNodeSkeleton(EgBootSkelNode *node);

#endif /* EG_BOOT_SUBMIT_NODE_CULL_H */
