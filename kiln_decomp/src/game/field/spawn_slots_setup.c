#include "field/spawn_slots_setup.h"

void EgField_UpdateOcclusionFade(const EgFieldDualVec4 *pos, const EgFieldContactLink *contact, EgFieldFadeCtrl *fade_ctrl) {
    const EgFieldFadeTargetActor *actor;

    if (pos->cur.x == pos->prev.x && pos->cur.y == pos->prev.y && pos->cur.z == pos->prev.z) {
        return;
    }

    actor = contact->actor;
    if (actor != NULL && actor->state_141 == 2U && (actor->rig->properties->flags_11 & 0x04U) == 0U) {
        EgWorld_StepFloatTowards(&fade_ctrl->alpha, 0.5f, g_egfield_fade_step_slow);
        return;
    }

    EgWorld_StepFloatTowards(&fade_ctrl->alpha, 1.0f, g_egfield_fade_step_fast);
}

void EgField_UpdateRootSceneVisibility(void) {
    EgFieldRootSceneOverlay *root = (EgFieldRootSceneOverlay *)&g_egboot_root_scene_node;
    const EgFieldQuadPair *spawn_quads;

    if (root->child_list == NULL) {
        return;
    }

    spawn_quads = (const EgFieldQuadPair *)&g_egfield_spawn_pos;
    root->vec_00 = spawn_quads->vec_00;
    root->vec_20 = spawn_quads->vec_20;
    root->vec_10 = root->vec_00;

    root->range_2a8 = g_egfield_scene_cull_dist_max;
    root->range_2ac = 700.0f;
    root->range_2b0 = 250.0f;
    root->range_2b4 = g_egfield_scene_cull_dist_mid;

    root->dead_flag_143 = 0U;
    root->node_mask_148 = 0U;
    root->gif_render_mode_13f = 0U;
    root->culled_flag_142 = 0U;
    root->short_2a6 = 0U;
    root->short_2b8 = 0U;
    root->short_2ba = 0U;

    Memory_ZeroWords(root->work_150, 0x0CU);
    Memory_ZeroWords((u32 *)root->probe_1a0, 0x10U);
    root->probe_y_1a4 = root->vec_00.y;
    EgBoot_MarkSceneNodesDirty();

    EgField_UpdateAndResolveCollisions((struct EgFieldActor *)root, (struct EgFieldPushWork *)root->probe_1a0, root->range_2ac, root->range_2a8);
    if (root->probe_1a0[0] != 0) {
        root->vec_00.y = root->probe_y_1a4;
    }

    EgBoot_UpdateSceneNodeVisibility();
}

void EgField_TriggerWarpMarkerEffect(void) {
    const EgFieldPartyStageOverlay *party = (const EgFieldPartyStageOverlay *)&g_egcore_party_status;
    const EgFieldWarpMarkerExt *warp = (const EgFieldWarpMarkerExt *)&g_egfield_spawn_marker;
    EgFieldWarpStatusOverlay *status = (EgFieldWarpStatusOverlay *)&g_egfield_player_status;

    g_egcore_overlay_timer = (s16)party->stage_id;
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 8, -1, 0, 0x3F, -1);

    status->warp_timer_a_320 = 0x3CU;
    status->vec_360.x = warp->target_x;
    status->vec_360.y = warp->target_y;
    status->vec_360.z = warp->target_z;
    status->vec_360.w = 120.0f;
    status->duration_338 = 0x48;
    status->warp_timer_b_330 = 0x3CU;
}

s32 EgField_TriggerStepAndSnapPos(s32 result) {
    EgFieldEntity *player = (EgFieldEntity *)&g_egfield_spawn_pos;
    EgFieldPlayerMoveOverlay *status = (EgFieldPlayerMoveOverlay *)&g_egfield_player_status;

    EgField_UpdateEntityAnim(player, 0x24, 1);
    if (status->step_dist_50 == 0.0f) {
        return result;
    }

    EgField_OffsetSpawnPosXZ(status->step_dist_50);
    EgWorld_LerpStepFloatTowards(&status->step_dist_50, 0.0f, 0.25f, 8.0f);
    return result;
}

s32 EgField_TriggerTurnAndAdvancePos(s32 result) {
    EgFieldEntity *player = (EgFieldEntity *)&g_egfield_spawn_pos;
    EgFieldPlayerMoveOverlay *status = (EgFieldPlayerMoveOverlay *)&g_egfield_player_status;

    EgField_UpdateEntityAnim(player, 2, 1);
    EgWorld_LerpStepFloatTowards(&status->move_velocity, 512.0f, 0.25f, 16.0f);
    EgField_OffsetSpawnPosXZ((status->stat_b * status->move_velocity) * 0.001953125f);
    return result;
}

s32 EgField_CancelActionIfActive(s32 result) {
    EgFieldActionTimerOverlay *status = (EgFieldActionTimerOverlay *)&g_egfield_player_status;
    EgFieldEntity *player = (EgFieldEntity *)&g_egfield_spawn_pos;

    if ((status->action_timer_150 >> 1) == 0U) {
        status->action_timer_150 = 0U;
    } else if (EgField_CancelActiveEntityAction(player, 0) != 0) {
        status->action_timer_150 = 0U;
    } else {
        status->action_timer_150 = (u16)(status->action_timer_150 - 2U);
    }

    return (status->action_timer_150 != 0U) ? result : 0;
}

void EgField_InitAllSpawnSlots(void) {
    EgField_SetupSpawnSlotsJ();
    EgField_ResetAreaFlags();
    EgField_SetupSpawnSlotsG();
    EgField_SetupSpawnSlotsB();
    EgField_SetupSpawnSlotsI();
    EgField_SetupSpawnSlotsK();
    EgField_SetupSpawnSlotsL();
    EgField_SetupSpawnSlotsF();
    EgField_SetupSpawnSlotsC();
    EgField_SetupSpawnSlotsM();
    EgField_SetupSpawnSlotsN();
    EgField_SetupSpawnSlotsA();
    EgField_SetupSpawnSlotsO();
    EgField_SetupSpawnSlotsD();
    EgField_SetupSpawnSlotsE();
    EgField_SetupSpawnSlotsH();
}

void EgField_SetupSpawnSlotsJ(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_j, 0x0AU);
    g_egfield_spawn_slots_j[3] = 2U;
    g_egfield_spawn_slots_j[9] = 3U;
    g_egfield_spawn_slots_j[17] = 1U;
    g_egfield_spawn_slots_j[7] = 1U;
    g_egfield_spawn_slots_j[8] = 1U;
    g_egfield_spawn_slots_j[13] = 1U;
    g_egfield_spawn_slots_j[14] = 1U;
    g_egfield_spawn_slots_j[10] = 2U;
    g_egfield_spawn_slots_j[4] = 2U;
    g_egfield_spawn_slots_j[11] = 1U;
    g_egfield_spawn_slots_j[12] = 1U;
    g_egfield_spawn_slots_j[15] = 1U;
    g_egfield_spawn_slots_j[16] = 1U;
}

void EgField_SetupSpawnSlotsK(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_k, 0x0AU);
    g_egfield_spawn_slots_k[15] = 1U;
    g_egfield_spawn_slots_k[16] = 1U;
    g_egfield_spawn_slots_k[4] = 1U;
    g_egfield_spawn_slots_k[3] = 1U;
    g_egfield_spawn_slots_k[7] = 1U;
    g_egfield_spawn_slots_k[8] = 1U;
    g_egfield_spawn_slots_k[17] = 1U;
    g_egfield_spawn_slots_k[11] = 1U;
    g_egfield_spawn_slots_k[12] = 1U;
    g_egfield_spawn_slots_k[13] = 1U;
    g_egfield_spawn_slots_k[10] = 1U;
    g_egfield_spawn_slots_k[14] = 1U;
}

void EgField_SetupSpawnSlotsL(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_l, 0x0AU);
    g_egfield_spawn_slots_l[15] = 1U;
    g_egfield_spawn_slots_l[16] = 1U;
    g_egfield_spawn_slots_l[4] = 1U;
    g_egfield_spawn_slots_l[3] = 1U;
    g_egfield_spawn_slots_l[11] = 1U;
    g_egfield_spawn_slots_l[12] = 1U;
    g_egfield_spawn_slots_l[17] = 1U;
    g_egfield_spawn_slots_l[8] = 1U;
    g_egfield_spawn_slots_l[13] = 1U;
    g_egfield_spawn_slots_l[10] = 1U;
    g_egfield_spawn_slots_l[14] = 1U;
}

void EgField_SetupSpawnSlotsM(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_m, 0x0AU);
    g_egfield_spawn_slots_m[2] = 1U;
    g_egfield_spawn_slots_m[0] = 1U;
    g_egfield_spawn_slots_m[1] = 1U;
}

void EgField_SetupSpawnSlotsN(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_n, 0x0AU);
    g_egfield_spawn_slots_n[15] = 1U;
    g_egfield_spawn_slots_n[0] = 1U;
    g_egfield_spawn_slots_n[14] = 1U;
}

void EgField_SetupSpawnSlotsO(void) {
    Memory_ZeroWords((u32 *)g_egfield_spawn_slots_o, 0x0AU);
    g_egfield_spawn_slots_o[2] = 1U;
    g_egfield_spawn_slots_o[0] = 1U;
    g_egfield_spawn_slots_o[1] = 1U;
}

void EgField_SubmitRenderCommand3D(const EgFieldRenderActor *actor, EgMenuRootContext *root_ctx) {
    EgMenuDrawPacketFull packet;
    const EgFieldModelRenderDesc *desc;
    const EgFieldRootCtxVecView *ctx_vecs;

    if (actor->state_141 != 2U) {
        return;
    }

    desc = actor->rig->properties;
    ctx_vecs = (const EgFieldRootCtxVecView *)root_ctx;
    packet.tag.parts.half_lo = desc->tag_id_90;
    packet.tag.parts.flags_byte = 4U;
    packet.tag.parts.attr_byte = 0U;
    packet.tag.parts.result_half = desc->mode_half_22;
    packet.entity = (EgMenuEntityFull *)actor;
    packet.depth = 1000.0f;
    packet.vec_primary = ctx_vecs->vec_00;
    packet.vec_secondary = ctx_vecs->vec_20;
    packet.callback = NULL;
    packet.pad_alpha = 0U;

    EgMenu_BuildRenderCommand(&packet, root_ctx, &root_ctx->cmd);
    EgAnim_EnqueueRenderPacket(&packet);
}

void EgField_UpdateAndResolveCollisions(struct EgFieldActor *actor, struct EgFieldPushWork *push_work, f32 diameter, f32 step_height) {
    EgField_ProcessActorGroundProbe(actor, push_work, diameter, step_height);
    EgField_ResolveActorCollisions(actor, push_work, diameter, step_height);
}
