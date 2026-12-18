#include "boot/frame_iop_vif.h"

/* 0x001000B0 */
void EgBoot_ExitSuccess(void) {
    Exit(0);
}

/* 0x001000C0 */
void EgBoot_EntryMain(void) {
    CRT__internal_sub_001D67D8();
    g_egequip_reward_table = 1;
    g_egcore_party_status.flags &= ~1U;
    EgBoot_InitHardwareAndIop();
    EgBoot_InitDisplayBuffers();
    EgBoot_InitSubsystems();
    EgBoot_MainGameLoop();
}

/* 0x00100A90 */
void EgBoot_UpdateFrameScene(void) {
    Timer_GetTicks();
    EgBoot_ResetSlotTables();
    EgBoot_InitVif1MainChain(1);

    if (g_egrender_command_pending == 0) {
        EgCore_UpdateCompassStripQuads();
        if ((g_egscript_overlay_config.active_mask & 2U) != 0U) {
            EgBoot_CullAndSubmitEntityAList();
        }
        if ((g_egscript_overlay_config.active_mask & 4U) != 0U) {
            EgBoot_CullAndSubmitEntityBList();
        }
    }

    EgBoot_KickVif1MainChain();
}

/* 0x00100E38 */
void EgBoot_StepAndRenderFrame(s32 allow_stream_overlay) {
    EgBoot_UpdateFrameScene();
    EgBoot_RenderSceneFrame(allow_stream_overlay);
}

static void egboot_w14_load_iop_module_blocking(const char *path) {
    while (File_OpenUnflagged(path, 0, g_egboot_w14_iop_module_args) < 0) {
    }
}

/* 0x00100E60 */
void EgBoot_InitHardwareAndIop(void) {
    SCE__sceSifInitRpc(0U);
    SCE__sceCdInit(0);

    while (SCE__sceSifRebootIop(g_egboot_w14_iop_image_path) == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }

    SCE__sceSifInitRpc(0U);
    SCE__sceCdInit(0);
    SCE__sceCdMmode(2);
    sceFsReset();
    SCE__sceCdDiskReady(0);
    SCE__sceSifInitRpc(0U);

    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_sio2man);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_padman);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_libsd);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_modhsyn);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_modmidi);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_fsiopsnd);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_mcman);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_mcserv);
    egboot_w14_load_iop_module_blocking(g_egboot_w14_irx_sdrdrv);

    sceDmaReset(1);
    SCE__sceDevVif0Reset();
    sceDevVu0Reset();
    SCE__sceDevVif1Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    SCE__sceGsResetGraph(0, 1, 2, 1);
    SCE__sceSdRemoteInit();

    EgBoot_SendVif1Packet(0);
    EgBoot_SendVif1Packet(1);
    EgBoot_SendVif1Packet(2);
    EgBoot_PostIopInitHook();
}

/* 0x00101FA8 */
void EgBoot_PostIopInitHook(void) {
}

/* 0x00103AA8 */
void EgBoot_VifChainInitNoop(void) {
}

/* 0x00106648 */
void EgBoot_VifKickNoop(void) {
}

/* 0x00106778 */
void EgBoot_DispatchNodeRender(
    EgBootW14SceneNode *node,
    s32 ref_idx,
    EgBootW14NodePreRenderFn pre_render_cb) {
    GifDma_SendDefaultChain();

    if (node->material_frame_active_146 != 0U) {
        EgBoot_SelectNodeMaterialFrame(node, EGBOOT_W14_SELECT_DEFAULT_FRAME);
    }

    if (pre_render_cb != NULL) {
        pre_render_cb(node);
    }

    if ((node->skel_meta->ref_flags_04[ref_idx] & EGBOOT_W14_REF_FLAG_SKINNED) != 0U) {
        EgBoot_RenderSkinnedSceneNodeParts(node, ref_idx);
    } else {
        EgBoot_RenderSceneNodeParts(node, ref_idx);
    }
}

/* 0x0010B2B0 */
void EgBoot_SetOverlayCmdMode(u8 mode) {
    g_egscript_overlay_config.cmd.mode_00 = mode;
}

/* 0x0010B2D8 */
void EgBoot_DispatchOverlayCmd(void) {
    switch (g_egscript_overlay_config.cmd.mode_00) {
        case EGBOOT_W14_OVERLAY_CMD_SPRITE:
            EgBoot_SubmitSpriteOverlayGif(&g_egscript_overlay_config.cmd);
            break;

        case EGBOOT_W14_OVERLAY_CMD_RECT:
            EgBoot_DrawOverlayRect(&g_egscript_overlay_config.cmd);
            break;

        case EGBOOT_W14_OVERLAY_CMD_FADE:
            EgBoot_SubmitFadeBlendOverlay(&g_egscript_overlay_config.cmd);
            break;

        default:
            break;
    }
}
