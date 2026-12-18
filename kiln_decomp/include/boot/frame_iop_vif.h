#ifndef EG_BOOT_FRAME_IOP_VIF_H
#define EG_BOOT_FRAME_IOP_VIF_H

#include "common.h"

#define EGBOOT_W14_OVERLAY_CMD_SPRITE 1U
#define EGBOOT_W14_OVERLAY_CMD_RECT 2U
#define EGBOOT_W14_OVERLAY_CMD_FADE 3U
#define EGBOOT_W14_REF_FLAG_SKINNED 0x10U
#define EGBOOT_W14_SELECT_DEFAULT_FRAME 0xFFFFFFFFU

typedef struct EgBootW14Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW14Vec4;

_Static_assert(sizeof(EgBootW14Vec4) == 0x10, "EgBootW14Vec4 must be 16 bytes");

typedef struct EgBootW14OverlayCmd {
    u8 mode_00;
    u8 vif_mode_flag_01;
    u8 pad_02[6];
    u64 alpha_reg_08;
    u32 pad_10[8];
    EgBootW14Vec4 color_vec_30;
} EgBootW14OverlayCmd;

_Static_assert(sizeof(EgBootW14OverlayCmd) == 0x40, "EgBootW14OverlayCmd must be 64 bytes");

typedef struct EgBootW14OverlayConfig {
    u32 active_mask;
    u32 pad_04[3];
    EgBootW14OverlayCmd cmd;
} EgBootW14OverlayConfig;

_Static_assert(sizeof(EgBootW14OverlayConfig) == 0x50, "EgBootW14OverlayConfig must be 80 bytes");

typedef struct EgBootW14PartyStatus {
    u32 flags;
} EgBootW14PartyStatus;

_Static_assert(sizeof(EgBootW14PartyStatus) == 0x04, "EgBootW14PartyStatus must be 4 bytes");

typedef struct EgBootW14ModelHeader {
    u8 group_count;
    u8 flags_01;
    u8 pad_02[2];
    u8 ref_flags_04[4];
    void *refs_08[6];
    void *sub_group;
} EgBootW14ModelHeader;

typedef struct EgBootW14SceneNode EgBootW14SceneNode;

struct EgBootW14SceneNode {
    u8 pad_000[0x110];
    EgBootW14ModelHeader *skel_meta;
    u8 pad_114[0x32];
    u8 material_frame_active_146;
    u8 pad_147[9];
};

typedef void (*EgBootW14NodePreRenderFn)(EgBootW14SceneNode *node);

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgBootW14OverlayConfig g_egscript_overlay_config;
extern EgBootW14PartyStatus g_egcore_party_status;
extern s32 g_egequip_reward_table;
extern s32 g_egrender_command_pending;

/* New Wave 14 globals */
extern const char g_egboot_w14_iop_image_path[];
extern const char g_egboot_w14_irx_sio2man[];
extern const char g_egboot_w14_irx_padman[];
extern const char g_egboot_w14_irx_libsd[];
extern const char g_egboot_w14_irx_modhsyn[];
extern const char g_egboot_w14_irx_modmidi[];
extern const char g_egboot_w14_irx_fsiopsnd[];
extern const char g_egboot_w14_irx_mcman[];
extern const char g_egboot_w14_irx_mcserv[];
extern const char g_egboot_w14_irx_sdrdrv[];
extern const char g_egboot_w14_iop_module_args[];

/* External callees */
extern void Exit(s32 status);
extern void CRT__internal_sub_001D67D8(void);
extern void EgBoot_InitDisplayBuffers(void);
extern void EgBoot_InitSubsystems(void);
extern void EgBoot_MainGameLoop(void);
extern u32 Timer_GetTicks(void);
extern void EgBoot_ResetSlotTables(void);
extern void EgBoot_InitVif1MainChain(s32 setup_first_tag);
extern void EgCore_UpdateCompassStripQuads(void);
extern void EgBoot_CullAndSubmitEntityAList(void);
extern void EgBoot_CullAndSubmitEntityBList(void);
extern void EgBoot_KickVif1MainChain(void);
extern void EgBoot_RenderSceneFrame(s32 allow_stream_overlay);
extern void SCE__sceSifInitRpc(u32 mode);
extern s32 SCE__sceCdInit(s32 mode);
extern s32 SCE__sceSifRebootIop(const char *arg);
extern s32 sceSifSyncIop(void);
extern s32 SCE__sceCdMmode(s32 media);
extern s32 sceFsReset(void);
extern s32 SCE__sceCdDiskReady(s32 mode);
extern s32 File_OpenUnflagged(const char *path, s32 arg_len, const char *args);
extern s32 sceDmaReset(s32 mode);
extern void SCE__sceDevVif0Reset(void);
extern void sceDevVu0Reset(void);
extern void SCE__sceDevVif1Reset(void);
extern void sceDevVu1Reset(void);
extern void sceGsResetPath(void);
extern void SCE__sceGsResetGraph(s32 mode, s32 interlace, s32 omode, s32 ffmode);
extern s32 SCE__sceSdRemoteInit(void);
extern void EgBoot_SendVif1Packet(s32 packet_index);
extern void GifDma_SendDefaultChain(void);
extern u32 EgBoot_SelectNodeMaterialFrame(EgBootW14SceneNode *node, u32 anim_frame);
extern void EgBoot_RenderSkinnedSceneNodeParts(EgBootW14SceneNode *node, s32 ref_idx);
extern void EgBoot_RenderSceneNodeParts(EgBootW14SceneNode *node, s32 ref_idx);
extern void EgBoot_SubmitSpriteOverlayGif(const EgBootW14OverlayCmd *cmd);
extern void EgBoot_DrawOverlayRect(const EgBootW14OverlayCmd *cmd);
extern void EgBoot_SubmitFadeBlendOverlay(const EgBootW14OverlayCmd *cmd);

/* Lifted Wave 14 functions */
void EgBoot_ExitSuccess(void);
void EgBoot_EntryMain(void);
void EgBoot_UpdateFrameScene(void);
void EgBoot_StepAndRenderFrame(s32 allow_stream_overlay);
void EgBoot_InitHardwareAndIop(void);
void EgBoot_PostIopInitHook(void);
void EgBoot_VifChainInitNoop(void);
void EgBoot_VifKickNoop(void);
void EgBoot_DispatchNodeRender(EgBootW14SceneNode *node, s32 ref_idx, EgBootW14NodePreRenderFn pre_render_cb);
void EgBoot_SetOverlayCmdMode(u8 mode);
void EgBoot_DispatchOverlayCmd(void);

#endif /* EG_BOOT_FRAME_IOP_VIF_H */
