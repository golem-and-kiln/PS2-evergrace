#include "common.h"
#include "field/state_positive_mod16000.h"
#include "field/state_dialog_turn.h"

static f32 EgField_PositiveMod16000(f32 value) {
    f32 quotient = value / 16000.0f;
    f32 truncated = (f32)(s32)quotient * 16000.0f;
    f32 remainder = value - truncated;

    if (value < 0.0f) {
        remainder += 16000.0f;
    }
    return remainder;
}

void EgField_InitActorSkeleton(EgFieldActor *actor) {
    StatePositiveMod16000EgFieldVec4 zero_pos;
    StatePositiveMod16000EgFieldVec4 zero_rot;
    StatePositiveMod16000EgFieldVec4 unit_scale;
    EgFieldActorRigFull *rig;
    EgFieldSkeletonDesc *skel_desc;
    EgFieldAnimWork *anim_work;
    u8 bone_count;
    u8 i;

    memset(&zero_pos, 0, sizeof(zero_pos));
    bone_count = ((EgFieldActorRigFull *)actor->rig)->skel_desc->bone_count;
    zero_pos.w = 1.0f;

    memset(&zero_rot, 0, sizeof(zero_rot));
    unit_scale = g_egfield_unit_vec4;
    (void)unit_scale;
    zero_rot.w = 1.0f;

    anim_work = (EgFieldAnimWork *)Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10);
    g_egcore_draw_slice_cursor = (u8 *)anim_work + 0x20;
    actor->anim_ctrl = (EgFieldAnimController *)anim_work;
    Memory_ZeroWords(anim_work, 8);
    anim_work->scale_w = 1.0f;

    anim_work->bones = (EgFieldAnimBone *)Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10);
    g_egcore_draw_slice_cursor = (u8 *)anim_work->bones + ((u32)bone_count * 0xC0U);
    Memory_ZeroWords(anim_work->bones, (s32)bone_count * 0x30);

    for (i = 0; i < bone_count; i++) {
        EgFieldAnimBone *bone = &anim_work->bones[i];
        EgFieldSkeletonNode *node;
        u8 keyed_count;

        rig = (EgFieldActorRigFull *)actor->rig;
        skel_desc = rig->skel_desc;
        keyed_count = *skel_desc->keyed_count_ptr;

        if (i < keyed_count) {
            bone->flags &= ~0x01U;
            node = &skel_desc->nodes[i];
        } else {
            node = skel_desc->extra_nodes[i - keyed_count];
            bone->pos = zero_pos;
            bone->rot = zero_rot;
            bone->flags |= 0x01U;
        }

        bone->bone_type = node->bone_type;
        bone->bone_id = node->bone_id;

        if (node->parent_index != -1) {
            bone->parent = &anim_work->bones[node->parent_index];
        }
        if (node->child_index != -1) {
            bone->child = &anim_work->bones[node->child_index];
        }
        if (node->sibling_index != -1) {
            bone->sibling = &anim_work->bones[node->sibling_index];
        }

        bone->flags = (u8)((bone->flags & ~0x02U) | ((node->flags & 1U) << 1));
    }

    rig = (EgFieldActorRigFull *)actor->rig;
    skel_desc = rig->skel_desc;
    if (skel_desc->sub_info != 0) {
        EgFieldClothSubWork *sub_ctrl = (EgFieldClothSubWork *)g_egcore_draw_slice_cursor;
        void *entries;

        anim_work->sub_ctrl = sub_ctrl;
        g_egcore_draw_slice_cursor += 0x10;
        *(u32 *)sub_ctrl = 0;
        *((u32 *)sub_ctrl + 1) = 0;
        entries = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10);
        sub_ctrl->extra_ptr = entries;

        rig = (EgFieldActorRigFull *)actor->rig;
        skel_desc = rig->skel_desc;
        g_egcore_draw_slice_cursor = (u8 *)entries + ((u32)skel_desc->sub_count * 0x60U);
    }

    skel_desc = ((EgFieldActorRigFull *)actor->rig)->skel_desc;
    if (skel_desc->extra_flag != 0xFF) {
        anim_work->extra_block = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor += 0x30;
    } else {
        anim_work->extra_block = NULL;
    }

    EgCore_UpdateModelMatrixAndQuad(actor, 0);
    EgField_TagNodeChains(actor);
}

void EgField_InitClothWork(EgFieldClothHolder *holder, EgFieldClothMeta *meta, s32 is_compact) {
    EgFieldClothStreamHead *stream_head;
    EgFieldClothStreamNode *stream_node;
    EgFieldClothSubWork *sub_work;
    u32 *weight_src;
    s32 i;

    stream_head = (EgFieldClothStreamHead *)g_egcore_draw_pool_cursor;
    Memory_ZeroWords(g_egcore_draw_slice_cursor, 9);

    sub_work = (EgFieldClothSubWork *)g_egcore_draw_slice_cursor;
    holder->sub_work = sub_work;
    g_egcore_draw_slice_cursor += 0x24;

    sub_work->count_01 = stream_head->count_01;
    sub_work->has_extra_data_02 = stream_head->has_extra_data_02;
    sub_work->node_count = meta->node_count;
    sub_work->type_03 = stream_head->type_03;
    sub_work->src_header = stream_head;
    sub_work->extra_ptr = (sub_work->has_extra_data_02 != 0) ? stream_head->extra_data : NULL;

    if (is_compact != 0) {
        sub_work->nodes = (EgFieldClothNode *)g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor += (u32)meta->node_count * 0x18U;
        Memory_ZeroWords(sub_work->nodes, (s32)meta->node_count * 6);

        sub_work->weights = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor += (u32)sub_work->count_01 * 0x10U;
        weight_src = (u32 *)stream_head + stream_head->weight_word_offset;
        Memory_CopyWords(sub_work->weights, weight_src, (s32)sub_work->count_01 << 2);

        stream_node = (EgFieldClothStreamNode *)((u8 *)weight_src + ((u32)sub_work->count_01 << 4));
        for (i = 0; i < (s32)meta->node_count; i++) {
            EgFieldClothNode *dst_node = &sub_work->nodes[i];
            u16 id_b = stream_node->id_b;

            if (id_b == 0) {
                id_b = stream_node->id_a;
            }
            dst_node->index = stream_node->index;
            dst_node->id_a = stream_node->id_a;
            dst_node->id_b = id_b;
            dst_node->param_x = stream_node->param_x;
            dst_node->param_y = stream_node->param_y;
            dst_node->param_z = stream_node->param_z;
            dst_node->payload = stream_node->payload;
            stream_node = (EgFieldClothStreamNode *)((u32 *)stream_node + stream_node->word_stride);
        }
    } else {
        sub_work->nodes = (EgFieldClothNode *)g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor += 0xF00;
        Memory_ZeroWords(sub_work->nodes, 0x3C0);

        sub_work->weights = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor += (u32)sub_work->count_01 * 0x10U;
        weight_src = (u32 *)stream_head + stream_head->weight_word_offset;
        Memory_CopyWords(sub_work->weights, weight_src, (s32)sub_work->count_01 << 2);

        stream_node = (EgFieldClothStreamNode *)((u8 *)weight_src + ((u32)sub_work->count_01 << 4));
        for (i = 0; i < (s32)meta->node_count; i++) {
            EgFieldClothNode *dst_node = &sub_work->nodes[stream_node->index];
            u16 id_b = stream_node->id_b;

            if (id_b == 0) {
                id_b = stream_node->id_a;
            }
            dst_node->index = stream_node->index;
            dst_node->id_a = stream_node->id_a;
            dst_node->id_b = id_b;
            dst_node->param_x = stream_node->param_x;
            dst_node->param_y = stream_node->param_y;
            dst_node->param_z = stream_node->param_z;
            dst_node->payload = stream_node->payload;
            stream_node = (EgFieldClothStreamNode *)((u32 *)stream_node + stream_node->word_stride);
        }

        sub_work->node_count = 0x50;
        Memory_CopyWords(&sub_work->nodes[0x50], sub_work->nodes, 0x1E0);
    }

    g_egcore_draw_pool_cursor += (u32)meta->word_count << 2;
}

void *EgField_UploadTexClut(EgFieldGsTexHeader *tex_header) {
    u64 tex0;
    s32 psm;
    u32 *clut;
    s32 entry_count;
    s32 i;
    s32 csm;
    s32 cpsm;
    s32 cbp;

    sceGsSyncPath(0, 0);
    tex0 = tex_header->tex0;
    psm = (s32)((tex0 >> 20) & 0x3F);
    clut = (u32 *)(tex_header->data + tex_header->clut_offset);

    if (psm == 0x13) {
        entry_count = 0x100;
    } else if (psm == 0x14) {
        entry_count = 0x10;
    } else {
        return tex_header->data + tex_header->end_offset - 0x20;
    }

    for (i = 0; i < entry_count; i++) {
        u32 color = clut[i];
        if ((color & 0xFF000000U) == 0x80000000U) {
            clut[i] = (color & 0x00FFFFFFU) | 0x7F000000U;
        }
    }

    csm = (s32)((tex0 >> 55) & 1);
    cpsm = (s32)((tex0 >> 51) & 0xF);
    cbp = (s32)((tex0 >> 37) & 0x3FFF);

    if (psm == 0x13) {
        if (csm == 0) {
            sceGsSetDefLoadImage(&g_egfield_gs_load_image, (s16)cbp, 1, (s16)cpsm, 0, 0, 16, 16);
        } else {
            sceGsSetDefLoadImage(&g_egfield_gs_load_image, (s16)cbp, 4, (s16)cpsm, 0, 0, 256, 1);
        }
    } else {
        if (csm == 0) {
            sceGsSetDefLoadImage(&g_egfield_gs_load_image, (s16)cbp, 1, (s16)cpsm, 0, 0, 8, 2);
        } else {
            sceGsSetDefLoadImage(&g_egfield_gs_load_image, (s16)cbp, 1, (s16)cpsm, 0, 0, 16, 1);
        }
    }

    FlushCache(0);
    sceGsExecLoadImage(&g_egfield_gs_load_image, clut);

    while ((EGFIELD_DMAC_D2_CHCR & 0x100U) != 0 || (EGFIELD_GIF_STAT & 0xC00U) != 0) {
    }

    return tex_header->data + tex_header->end_offset - 0x20;
}

void EgField_ComputeRigBounds(EgFieldActorRig *rig, u32 *mesh_table, s32 table_index) {
    EgFieldFullBounds *bounds;
    EgFieldMeshHeader *mesh;
    StatePositiveMod16000EgFieldVec4 *vertices;
    f32 max_xz = 0.0f;
    f32 max_xyz = 0.0f;
    f32 max_y = g_egfield_bounds_max_y_init;
    f32 min_y = g_egfield_bounds_min_y_init;
    s32 vertex_count;
    s32 prim_count;
    s32 i;

    bounds = (EgFieldFullBounds *)g_egcore_draw_slice_cursor;
    ((EgFieldActorRigFull *)rig)->bounds = bounds;
    mesh = (EgFieldMeshHeader *)g_egcore_draw_pool_cursor;
    ((EgFieldActorRigFull *)rig)->model_data = mesh;

    g_egcore_draw_slice_cursor += 0x20;
    Memory_ZeroWords(bounds, 8);

    vertices = (StatePositiveMod16000EgFieldVec4 *)((u32 *)mesh + mesh->vertex_word_offset);
    vertex_count = (s32)mesh->vertex_count;
    prim_count = (s32)mesh->tri_count + (s32)mesh->quad_count;

    for (i = 0; i < vertex_count; i++) {
        f32 vx = vertices[i].x;
        f32 vy = vertices[i].y;
        f32 vz = vertices[i].z;
        f32 xz_radius;
        f32 xyz_radius;

        if (vy < min_y) {
            min_y = vy;
        }
        if (max_y < vy) {
            max_y = vy;
        }

        xz_radius = (f32)(s32)sqrtf((vx * vx) + (vz * vz));
        if (max_xz < xz_radius) {
            max_xz = xz_radius;
        }

        xyz_radius = (f32)(s32)sqrtf((vx * vx) + (vy * vy) + (vz * vz));
        (void)xyz_radius;
        if (max_xyz < xz_radius) {
            max_xyz = xyz_radius;
        }
    }

    bounds->xz_radius = max_xz;
    bounds->xz_radius_sq = max_xz * max_xz;
    bounds->xyz_radius_sq = max_xyz * max_xyz;
    bounds->min_y = min_y;
    bounds->max_y = max_y;
    bounds->mid_y = (max_y + min_y) * 0.5f;
    bounds->prim_a_count_18 = 0;
    bounds->collidable = 0;

    for (i = 0; i < prim_count; i++) {
        if (mesh->prims[i].flag_a == 0xFF) {
            bounds->prim_a_count_18 += 1;
        }
        if (mesh->prims[i].flag_b == 0xFF) {
            bounds->collidable += 1;
        }
    }

    g_egcore_draw_pool_cursor += mesh_table[4 + table_index] << 2;
}

void EgField_UpdateUpperBodyAim(s32 mode_param) {
    EgFieldAnimWork *anim_work = (EgFieldAnimWork *)g_egfield_spawn_pos.anim_ctrl;
    EgFieldAnimBone *bone_a = &anim_work->bones[g_egfield_upper_bone_indices[0]];
    EgFieldAnimBone *bone_b = &anim_work->bones[g_egfield_upper_bone_indices[1]];
    StatePositiveMod16000EgFieldVec4 target_rot;
    StatePositiveMod16000EgFieldVec4 bone_angles;

    if (g_egcore_overlay_locked != 0) {
        target_rot.x = 0.0f;
        target_rot.y = 0.0f;
        target_rot.z = 0.0f;
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_a->rot, g_egfield_aim_reset_factor_a, g_egfield_aim_reset_max_a);
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_b->rot, g_egfield_aim_reset_factor_a, g_egfield_aim_reset_max_a);
        return;
    }

    if (mode_param == -1) {
        target_rot.x = 0.0f;
        target_rot.y = 0.0f;
        target_rot.z = 0.0f;
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_a->rot, 1.0f, g_egfield_aim_reset_max_b);
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_b->rot, 1.0f, g_egfield_aim_reset_max_b);
        return;
    }

    if (g_egfield_player_status.lockon_active == 1 && g_egfield_player_status.move_mode == 7) {
        EgField_ComputeBoneWorldTransform(&g_egfield_spawn_pos, bone_b->sibling, 0, &bone_angles);
        if (g_egfield_camera_ptr->flags->aim_active != 0) {
            target_rot.x = 0.0f;
            target_rot.y = 0.0f;
            target_rot.z = -EgUtil_AngleSignedDiff(g_egfield_player_status.aim_pitch, bone_angles.x);
            EgUtil_StepAngleVec3Linear(&target_rot, &bone_b->rot, g_egfield_aim_pitch_factor_a, g_egfield_aim_pitch_max_a);
        } else {
            target_rot.x = 0.0f;
            target_rot.y = 0.0f;
            target_rot.z = 0.0f;
            EgUtil_StepAngleVec3Linear(&target_rot, &bone_b->rot, g_egfield_aim_pitch_factor_b, g_egfield_aim_pitch_max_b);
        }
    } else {
        target_rot.x = 0.0f;
        target_rot.y = 0.0f;
        target_rot.z = 0.0f;
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_b->rot, g_egfield_aim_pitch_factor_c, g_egfield_aim_pitch_max_c);
    }

    if (g_egworld_slot_value_12 != 0) {
        EgField_ComputeBoneWorldTransform(&g_egfield_spawn_pos, bone_a->sibling, 0, &bone_angles);
        target_rot.x = -EgUtil_AngleSignedDiff(g_egfield_env_matrices.look_pitch, bone_angles.x) * 0.5f;
        target_rot.y = EgUtil_AngleSignedDiff(g_egfield_env_matrices.look_yaw, bone_angles.y) * 0.5f;
        target_rot.z = 0.0f;
        EgUtil_StepAngleVec3Linear(&target_rot, &bone_a->rot, g_egfield_look_factor_a, g_egfield_look_max_a);
        return;
    }

    EgField_ComputeBoneWorldTransform(&g_egfield_spawn_pos, bone_a->sibling, 0, &bone_angles);
    if (g_egfield_player_status.lockon_active == 1 || g_egfield_player_status.look_enable == 1) {
        if (g_egfield_camera_ptr->flags->aim_active != 0) {
            target_rot.x = -(g_egfield_player_status.aim_pitch - bone_b->rot.x) * 0.5f;
        } else {
            target_rot.x = -g_egfield_player_status.aim_pitch * 0.5f;
        }
        target_rot.y = EgUtil_AngleSignedDiff(g_egfield_player_status.aim_yaw, g_egfield_spawn_pos.facing_angle) * 0.5f;
    } else {
        target_rot.x = 0.0f;
        target_rot.y = 0.0f;
    }
    target_rot.z = 0.0f;
    EgUtil_StepAngleVec3Linear(&target_rot, &bone_a->rot, g_egfield_look_factor_b, g_egfield_look_max_b);
}

void EgField_HandleGuardHit(EgFieldCombatActor *self_actor, EgFieldCombatActor *attacker, EgFieldHitPayload *hit_info) {
    s8 next_guard_state = -1;
    u8 attacker_state;
    u8 anim_state;
    s8 guard_anim;

    if (self_actor->hit_state != 0) {
        return;
    }

    attacker_state = attacker->hit_state;
    if (attacker_state == 0 || attacker_state > 3) {
        g_egfield_player_status.guard_hit_state = -1;
        return;
    }

    if (attacker_state == 3 && EgEquip_CheckSpecialActionCondition(attacker) == 0) {
        g_egfield_player_status.guard_timer = g_egequip_default_state_id;
        g_egfield_player_status.guard_hit_flag = 1;
        EgWorld_PlaySoundEffectAtPos(hit_info->pos_data, g_egfield_guard_effect_id, 4, -1, 0, 0x3F, -1, -1, 0);
        g_egfield_player_status.guard_hit_state = -1;
        return;
    }

    if (g_egfield_player_status.move_mode != 7) {
        g_egfield_player_status.guard_hit_state = -1;
        return;
    }

    anim_state = g_egfield_spawn_pos.anim_ctrl->state_flag;
    if (anim_state == 0x21) {
        if (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x2B) == -1) {
            g_egfield_player_status.guard_hit_state = -1;
            return;
        }
        guard_anim = 0x2B;
    } else {
        if (ActorModel_HasPartTag(&g_egfield_spawn_pos, 0x2A) == -1) {
            g_egfield_player_status.guard_hit_state = -1;
            return;
        }
        guard_anim = 0x2A;
    }

    g_egfield_player_status.move_mode = 8;
    g_egfield_player_status.action_anim_id = guard_anim;
    EgWorld_EnqueuePendingEntry(
        (s32)((g_egfield_player_status.action_power * 20.0f) + 10.0f),
        (s32)((g_egfield_player_status.action_power * 80.0f) + 20.0f)
    );
    EgMenu_CancelDefaultTask();
    next_guard_state = (s8)attacker->hit_state;
    g_egfield_player_status.guard_hit_state = next_guard_state;
}

s32 EgField_UpdateCombatAttackState(s32 state_id) {
    s32 timer = g_egfield_player_status.action_timer;

    g_egfield_player_status.action_timer = timer + 1;
    if (timer < 6) {
        f32 target_power;

        if (g_egfield_pad_mode == 2 && g_egfield_player_status.action_substate != 2) {
            target_power = (f32)(*g_egfield_pad_pressure_ptr) / 255.0f;
        } else {
            target_power = 1.0f;
        }
        if (g_egfield_player_status.action_power < target_power) {
            g_egfield_player_status.action_power = target_power;
        }
    }

    if (g_egfield_player_status.combo_next_anim == -1) {
        if (EgField_UpdateEntityAnim(&g_egfield_spawn_pos, (s32)g_egfield_player_status.combo_cur_anim, 0) != 0) {
            g_egfield_player_status.action_substate = -1;
            state_id = 0;
            g_egfield_player_status.action_active = 0;
            g_egfield_player_status.action_state = -1;
        }
    } else {
        if (EgField_UpdateEntityAnim(&g_egfield_spawn_pos, (s32)g_egfield_player_status.combo_cur_anim, 2) != 0) {
            g_egfield_player_status.combo_cur_anim = g_egfield_player_status.combo_next_anim;
            g_egfield_player_status.combo_next_anim = -1;
        }
    }

    if (g_egfield_player_status.lockon_active != 0) {
        EgWorld_LerpStepFloatClamped(
            &g_egfield_player_status.target_angle,
            g_egfield_player_status.aim_yaw,
            g_egfield_combat_turn_factor,
            g_egfield_combat_turn_max_step,
            g_egfield_combat_turn_min_step
        );
    }

    if (g_egfield_player_status.recoil_speed != 0.0f) {
        EgField_OffsetSpawnPosXZ(-g_egfield_player_status.recoil_speed);
        EgWorld_LerpStepFloatTowards(&g_egfield_player_status.recoil_speed, 0.0f, 0.25f, 8.0f);
    }

    if (g_egfield_player_status.move_velocity != 0.0f) {
        if (EgWorld_LerpStepFloatTowards(&g_egfield_player_status.move_velocity, 0.0f, 0.5f, 32.0f) == 0) {
            EgField_OffsetSpawnPosXZ(
                (g_egfield_player_status.speed_scale * g_egfield_player_status.move_velocity) * (1.0f / 512.0f)
            );
        }
    }

    return state_id;
}

s32 EgField_UpdateClimbJumpState(s32 state_id) {
    f32 next_y;
    s32 do_forward_step = 0;

    g_egfield_player_status.jump_speed += 30.0f;
    if (g_egfield_player_status.jump_speed > 400.0f) {
        g_egfield_player_status.jump_speed = 400.0f;
    }

    next_y = g_egfield_spawn_pos.y + g_egfield_player_status.jump_speed;
    g_egfield_spawn_pos.y = next_y;
    if (next_y >= g_egfield_spawn_pos.ground_y && g_egfield_spawn_pos.ground_lock == 0) {
        g_egfield_spawn_pos.y = g_egfield_spawn_pos.ground_y;
    }

    switch (g_egfield_player_status.jump_anim_id) {
        case 0x0A:
        case 0x0C:
            if (EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, (s32)g_egfield_player_status.jump_anim_id, 0) != 0) {
                g_egfield_player_status.jump_anim_id += 1;
            }
            do_forward_step = 1;
            break;
        case 0x0B:
        case 0x0D:
            if (EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, (s32)g_egfield_player_status.jump_anim_id, 0) != 0) {
                g_egfield_player_status.climb_timer = 0;
                state_id = 0;
            }
            break;
        default:
            break;
    }

    if (do_forward_step != 0) {
        EgFieldAnimWork *anim_work = (EgFieldAnimWork *)g_egfield_spawn_pos.anim_ctrl;
        EgFieldAnimBone *root_bone = &anim_work->bones[g_egfield_upper_bone_indices[0]];
        StatePositiveMod16000EgFieldVec4 bone_pos;

        EgField_ComputeBoneWorldTransform(&g_egfield_spawn_pos, root_bone->sibling, 0, &bone_pos);
        if ((g_egfield_spawn_pos.y - 200.0f) < bone_pos.y) {
            EgWorld_LerpStepFloatTowards(&g_egfield_player_status.climb_speed, 0.0f, g_egfield_climb_decel_factor, 1.0f);
        }
        EgField_OffsetSpawnPosXZ(g_egfield_player_status.climb_speed);
    }

    return state_id;
}

void EgField_ResolveActorCollisions(EgFieldActor *actor, EgFieldPushWork *push_work, f32 diameter, f32 step_height) {
    f32 radius;
    f32 mod_x;
    f32 mod_z;
    f32 edge_dist_x;
    f32 edge_dist_z;
    s32 step_x;
    s32 step_z;
    s32 base_x;
    s32 base_z;
    s32 grid_x;
    s32 grid_z;
    s32 i;

    if (push_work->skip_flag != 0) {
        push_work->y = actor->y;
        return;
    }

    g_egfield_push_impulses.hit_flag = 0;

    radius = diameter * 0.5f;
    g_egfield_push_radius_x = radius;
    g_egfield_push_radius_z = radius;
    g_egfield_push_radius_sq = radius * radius;

    mod_x = EgField_PositiveMod16000(actor->x + 256000.0f);
    mod_z = EgField_PositiveMod16000(actor->z + 256000.0f);

    edge_dist_x = (mod_x < 8000.0f) ? mod_x : (16000.0f - mod_x);
    edge_dist_z = (mod_z < 8000.0f) ? mod_z : (16000.0f - mod_z);

    step_x = (radius < edge_dist_x) ? 0 : 1;
    step_z = (radius < edge_dist_z) ? 0 : 1;

    base_x = (s32)(actor->x / 16000.0f) + 0x0F;
    if (mod_x < 8000.0f) {
        base_x -= step_x;
    }
    if (actor->x >= 0.0f) {
        base_x += 1;
    }

    base_z = (s32)(actor->z / 16000.0f) + 0x0F;
    if (mod_z < 8000.0f) {
        base_z -= step_z;
    }
    if (actor->z >= 0.0f) {
        base_z += 1;
    }

    for (grid_x = base_x; grid_x <= base_x + step_x; grid_x++) {
        for (grid_z = base_z; grid_z <= base_z + step_z; grid_z++) {
            if ((u32)grid_x < 32U && grid_z >= 0 && grid_z < 32) {
                EgFieldGridBucket *bucket = &g_egfield_grid_buckets[grid_x][grid_z];
                u8 *indices = bucket->indices;

                if (indices != NULL) {
                    u32 count = bucket->count;
                    u32 k;

                    for (k = 0; k < count; k++) {
                        EgFieldActor *other = &g_egboot_entity_a_list[indices[k]];
                        EgFieldFullBounds *other_bounds = ((EgFieldActorRigFull *)other->rig)->bounds;

                        if (other_bounds->collidable != 0) {
                            StatePositiveMod16000EgFieldVec4 delta;

                            delta.x = actor->x - other->x;
                            delta.y = actor->y - other->y;
                            delta.z = actor->z - other->z;
                            delta.w = 0.0f;
                            EgEquip_CollectSurfaceContacts(actor, other, &delta);
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgFieldDynActor *dyn = &g_egboot_entity_b_list[i];

        if (dyn->inactive == 0 && dyn->rig != NULL && dyn->rig->model_data != NULL &&
            dyn->rig->bounds != NULL && dyn->rig->bounds->collidable != 0 && dyn->skip_collision == 0) {
            f32 diff_x = dyn->x - actor->x;
            f32 diff_z = dyn->z - actor->z;
            f32 abs_x = (diff_x < 0.0f) ? -diff_x : diff_x;
            f32 abs_z = (diff_z < 0.0f) ? -diff_z : diff_z;
            f32 range = g_egfield_push_radius_x + (dyn->rig->bounds->xz_radius * dyn->scale);

            if (abs_x < range && abs_z < range) {
                StatePositiveMod16000EgFieldVec4 delta;

                delta.x = actor->x - dyn->x;
                delta.y = actor->y - dyn->y;
                delta.z = actor->z - dyn->z;
                delta.w = 0.0f;
                EgEquip_CollectSurfaceContacts(actor, dyn, &delta);
            }
        }
    }

    EgEquip_ResolveGroundAndCeilingHits(actor, push_work, step_height);
}
