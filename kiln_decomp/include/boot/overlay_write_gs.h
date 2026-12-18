#ifndef EG_BOOT_OVERLAY_WRITE_GS_H
#define EG_BOOT_OVERLAY_WRITE_GS_H

#include "common.h"

#define EGBOOT_W8_DMAC_CHCR_ACTIVE 0x100U
#define EGBOOT_W8_GIF_D2_CHCR ((volatile u32 *)0x1000A000U)
#define EGBOOT_W8_GIF_D2_MADR ((volatile u32 *)0x1000A010U)
#define EGBOOT_W8_GIF_D2_QWC ((volatile u32 *)0x1000A020U)

#define EGBOOT_W8_PKT_FRAME_PHYS 0x0177A1A0U
#define EGBOOT_W8_PKT_FRAME_UNCACHED ((volatile EgBootW8GsAdPacket *)0x2177A1A0U)

#define EGBOOT_W8_MIP_LOD_COUNT 32
#define EGBOOT_W8_STATIC_NODE_COUNT 32
#define EGBOOT_W8_OVERLAY_SLOT_COUNT 4
#define EGBOOT_W8_FADE_CHANNEL_COUNT 4
#define EGBOOT_W8_SCRIPT_PAUSE_LIMIT 198

typedef union EgBootW8Qword {
    u32 words[4];
    u64 dwords[2];
    f32 floats[4];
} EgBootW8Qword;

_Static_assert(sizeof(EgBootW8Qword) == 0x10, "EgBootW8Qword must be 16 bytes");

typedef struct EgBootW8GsAdPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 data;
    u64 addr;
} EgBootW8GsAdPacket;

_Static_assert(sizeof(EgBootW8GsAdPacket) == 0x20, "EgBootW8GsAdPacket must be 32 bytes");

typedef struct EgBootW8EquipEnvState {
    u8 reserved_00[0x38];
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    u8 reserved_3b;
} EgBootW8EquipEnvState;

_Static_assert(sizeof(EgBootW8EquipEnvState) == 0x3C, "EgBootW8EquipEnvState must be 60 bytes");

typedef struct EgBootW8OverlayConfig {
    u32 active_mask;
    u32 reserved_04[3];
    u8 active;
    u8 mode_flag;
    u8 reserved_12[14];
    f32 fade_target[EGBOOT_W8_FADE_CHANNEL_COUNT];
    f32 fade_step[EGBOOT_W8_FADE_CHANNEL_COUNT];
    f32 fade_cur[EGBOOT_W8_FADE_CHANNEL_COUNT];
} EgBootW8OverlayConfig;

_Static_assert(sizeof(EgBootW8OverlayConfig) == 0x50, "EgBootW8OverlayConfig must be 80 bytes");

typedef struct EgBootW8ScriptFlags {
    u8 active;
    u8 sub_flag;
    s16 timer;
} EgBootW8ScriptFlags;

_Static_assert(sizeof(EgBootW8ScriptFlags) == 0x4, "EgBootW8ScriptFlags must be 4 bytes");

typedef struct EgBootW8ModelHeader {
    u8 group_count;
    u8 flags_01;
    s16 id_02;
} EgBootW8ModelHeader;

_Static_assert(sizeof(EgBootW8ModelHeader) == 0x4, "EgBootW8ModelHeader must be 4 bytes");

typedef struct EgBootW8SceneNode150 EgBootW8SceneNode150;
typedef void (*EgBootW8RenderFn)(void);

struct EgBootW8SceneNode150 {
    EgBootW8Qword reserved_00[3];
    EgBootW8Qword pos_block[1];
    EgBootW8Qword matrix_40[4];
    EgBootW8Qword rot_matrix[4];
    EgBootW8Qword reserved_c0[4];
    EgBootW8Qword color_override_qword_100;
    EgBootW8ModelHeader *model;
    u32 reserved_114;
    void *reserved_118;
    void *reserved_11c;
    void *probe_volume;
    u32 reserved_124[3];
    EgBootW8RenderFn render_fn;
    s32 ot_index;
    u8 reserved_138[7];
    u8 gif_render_mode_13f;
    u8 reserved_140[2];
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 reserved_144;
    u8 dirty_state_145;
    u8 reserved_146[6];
    EgBootW8SceneNode150 *next_node;
};

typedef struct EgBootW8SceneNode1B0 {
    EgBootW8SceneNode150 base;
    u8 reserved_150[0x60];
} EgBootW8SceneNode1B0;

typedef struct EgBootW8SceneNode220 {
    EgBootW8SceneNode150 base;
    u8 reserved_150[0x50];
    u32 shadow_pass_enabled_1a0;
    u8 reserved_1a4[0x7C];
} EgBootW8SceneNode220;

/* Canonical globals */
extern s32 g_egrender_command_pending;
extern s32 g_egcore_overlay_locked;
extern EgBootW8OverlayConfig g_egscript_overlay_config;
extern EgBootW8ScriptFlags g_eganim_script_paused;
extern EgBootW8EquipEnvState g_egequip_env_state;
extern u32 g_egequip_default_state_id;
extern f32 g_egboot_mip_lod_table[EGBOOT_W8_MIP_LOD_COUNT];
extern EgBootW8Qword g_egboot_vif_init_block_d[EGBOOT_W8_MIP_LOD_COUNT];
extern const s32 g_egboot_w7_overlay_slot_order[EGBOOT_W8_OVERLAY_SLOT_COUNT];
extern const s32 g_egboot_w7_overlay_flag_bits[EGBOOT_W8_OVERLAY_SLOT_COUNT];
extern EgBootW8SceneNode220 g_egfield_spawn_pos;
extern EgBootW8SceneNode220 g_egboot_root_scene_node;
extern EgBootW8SceneNode220 g_egboot_static_nodes_220[EGBOOT_W8_STATIC_NODE_COUNT];
extern EgBootW8SceneNode1B0 g_egboot_static_nodes_1b0[EGBOOT_W8_STATIC_NODE_COUNT];
extern EgBootW8SceneNode150 g_egmenu_alt_sub_entities[EGBOOT_W8_OVERLAY_SLOT_COUNT];
extern EgBootW8SceneNode150 *g_egboot_slot_id_table_a[];

/* New Wave 8 globals */
extern s32 g_egboot_w8_mip_lod_int_table[EGBOOT_W8_MIP_LOD_COUNT];
extern f32 g_egboot_w8_deg_to_rad;
extern f32 g_egboot_w8_root_depth_step;

/* External callees */
extern f32 sinf(f32 angle);
extern void EgBoot_SetGsFogColor(u32 red, u32 green, u32 blue);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern void EgCore_CollectTaskSlotContacts(void *entity, void *probe);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_UpdatePlayerOverlayNodes(void);
extern void EgBoot_CullAndSubmitDynamicNodes220(void);
extern void EgBoot_CullAndSubmitStaticNodes1B0(void);
extern void EgBoot_CullAndSubmitEntityNodes250(void);
extern void EgBoot_SubmitParticleDrawTasks(void);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void EgAnim_PresentBufferedScreen(void);
extern void EgCore_DrawHudOverlayAndRadar(s32 mode);
extern void EgField_DrawWarpRingAndDialogWindow(void);
extern void EgAnim_RenderStreamOverlay(void);
extern void EgBoot_CullAndSubmitMenuSceneNodes(void);
extern void EgBoot_SubmitOtRenderBuckets(void);
extern void EgBoot_ProcessOtSceneNodes(void);
extern void EgBoot_RenderNodeShadowPass(void *node, s32 mode);
extern void EgBoot_UpdateNodeTransformPiZXY(void *node);
extern void EgBoot_DrawPauseFadeOverlay(void);
extern void EgBoot_DispatchOverlayCmd(void);
extern void EgActor_RenderTrailEffect(void);
extern void EgRender_RenderAmbientSlotPool(void);
extern void EgRender_FlushAndEnqueueEnvLayers(void);

static inline void egboot_w8_copy_qwords(EgBootW8Qword *dst, const EgBootW8Qword *src, u32 count) {
    for (u32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* Lifted Wave 8 functions */
void EgBoot_RenderSceneFrame(s32 allow_stream_overlay);
void EgBoot_WriteGsRegPacked16(s32 reg, s32 val_a, s32 val_b, s32 val_c, s32 val_d);
void EgBoot_UpdateFogMipAndOverlayState(void);
void EgBoot_SubmitRootOverlayNodes(void);

#endif /* EG_BOOT_OVERLAY_WRITE_GS_H */
