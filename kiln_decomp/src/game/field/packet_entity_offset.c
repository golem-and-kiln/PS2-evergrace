#include "common.h"
#include "field/packet_entity_offset.h"

void EgField_TagNodeChains(EgFieldEntity *entity) {
    EgFieldAnimCtrl *anim_ctrl = entity->anim_ctrl;
    EgFieldModelRig *model_rig;
    EgFieldTrackStream *track_stream;
    EgFieldSceneJoint *joints;
    u8 *stream_cursor;
    u32 group_count;
    u32 i;

    if (anim_ctrl->enabled == 0U) {
        return;
    }
    joints = anim_ctrl->joints;
    model_rig = entity->model_rig;
    track_stream = model_rig->track_stream;
    group_count = track_stream->group_count;
    if (group_count == 0U) {
        return;
    }
    stream_cursor = track_stream->stream_bytes;
    for (i = 0; i < group_count; i++) {
        u32 chain_count = stream_cursor[0];
        u32 start_index = stream_cursor[1];
        EgFieldSceneJoint *joint = &joints[start_index];
        u32 j;

        stream_cursor += 4;
        for (j = 0; j < chain_count; j++) {
            u64 tag_value = (j == 0U) ? 3ULL : 2ULL;

            joint->tag_bits = (joint->tag_bits & 0x03FFFFFFFFFFFFFFULL) | (tag_value << 58);
            stream_cursor += 16;
            joint = joint->next;
        }
    }
}

s32 EgField_IsEntityAnimSynced(EgFieldEntity *entity) {
    EgFieldAnimCtrl *anim_ctrl = entity->anim_ctrl;

    if (anim_ctrl == NULL) {
        return 0;
    }
    if (anim_ctrl->anim_id == 0x7F) {
        return 0;
    }
    return (anim_ctrl->current_frame == anim_ctrl->target_frame) ? 1 : 0;
}

u8 *EgField_ResetAreaFlags(void) {
    s32 i;

    for (i = 39; i >= 0; i--) {
        g_egfield_area_flags[i] = 1;
    }
    g_egfield_area_flags[9] = 0;
    return g_egfield_area_flags;
}

void EgField_OffsetSpawnPosXZ(f32 distance) {
    f32 angle = EgUtil_WrapAngle(g_egfield_scatter_angle_range);

    g_egfield_spawn_pos.x += distance * sinf(angle);
    g_egfield_spawn_pos.z += distance * CRT__cosf(angle);
}

EgFieldTexPacket *EgField_OffsetTexPacket(EgFieldTexPacket *packet, u32 tbp_offset, u32 cbp_offset) {
    u64 tex0 = packet->tex0;
    u32 tbp0 = (u32)(tex0 & 0x3FFFU);
    u32 cbp = (u32)((tex0 >> 37) & 0x3FFFU);

    tbp0 = (tbp0 + tbp_offset) & 0x3FFFU;
    cbp = (cbp + cbp_offset) & 0x3FFFU;
    tex0 = (tex0 & ~0x3FFFULL) | (u64)tbp0;
    tex0 = (tex0 & ~(0x3FFFULL << 37)) | ((u64)cbp << 37);
    packet->tex0 = tex0;
    FlushCache(0);
    return packet;
}

EgFieldTexPacket *EgField_SetTexPacketVram(EgFieldTexPacket *packet, u32 tbp0, u32 cbp) {
    u64 tex0 = packet->tex0;
    u64 masked_tbp = (u64)(tbp0 & 0x3FFFU);
    u64 masked_cbp = (u64)(cbp & 0x3FFFU);

    tex0 = (tex0 & ~0x3FFFULL) | masked_tbp;
    tex0 = (tex0 & ~(0x3FFFULL << 37)) | (masked_cbp << 37);
    packet->tex0 = tex0;
    FlushCache(0);
    return packet;
}

s32 EgField_UpdateEntityAnim(EgFieldEntity *entity, s32 anim_id, s32 step_param) {
    EgFieldAnimCtrl *anim_ctrl = entity->anim_ctrl;

    if (anim_ctrl == NULL) {
        return 1;
    }
    if ((entity->model_rig->flags & 1) == 0) {
        return 1;
    }
    if ((s32)anim_ctrl->anim_id == anim_id) {
        return EgField_CancelActiveEntityAction(entity, step_param);
    }
    EgField_UpdateAnimAndModel(entity, anim_id);
    return 0;
}

s32 EgField_UpdateEntityAnimAlt(EgFieldEntity *entity, s32 anim_id, s32 step_param) {
    EgFieldAnimCtrl *anim_ctrl = entity->anim_ctrl;

    if (anim_ctrl == NULL) {
        return 1;
    }
    if ((entity->model_rig->flags & 1) == 0) {
        return 1;
    }
    if ((s32)anim_ctrl->anim_id == anim_id) {
        return EgField_CancelActiveEntityAction(entity, step_param);
    }
    EgCore_UpdateModelMatrixAndQuad(entity);
    return 0;
}

void *EgField_AdvancePacketChainA(void *packet, u32 count) {
    void *cursor = packet;
    u32 i;

    for (i = 0; i < count; i++) {
        cursor = EgField_UploadTexAndClut(cursor);
    }
    return cursor;
}

EgFieldTexPacket *EgField_OffsetTexPacketChain(EgFieldTexPacket *head, u32 tbp_offset, u32 cbp_offset, u32 count) {
    u8 *packet_bytes = (u8 *)head;
    u32 i;

    for (i = 0; i < count; i++) {
        EgFieldTexPacket *packet = (EgFieldTexPacket *)packet_bytes;

        EgField_OffsetTexPacket(packet, tbp_offset, cbp_offset);
        packet_bytes += packet->byte_stride;
    }
    return head;
}

void *EgField_AdvancePacketChainB(void *packet, u32 count) {
    void *cursor = packet;
    u32 i;

    for (i = 0; i < count; i++) {
        cursor = EgField_UploadTexOnly(cursor);
    }
    return cursor;
}

void EgField_StepEntityAnimRepeat(EgFieldEntity *entity, u32 step_count, s32 step_param) {
    u32 i;

    for (i = 0; i < step_count; i++) {
        EgField_CancelActiveEntityAction(entity, step_param);
    }
}

void EgField_SetupSpawnSlotsA(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_a, 10);
    g_egfield_spawn_slots_a[2] = 1;
    g_egfield_spawn_slots_a[1] = 1;
}

void EgField_SetupSpawnSlotsB(void) {
    Memory_ZeroWords(g_egfield_spawn_slots_b, 10);
    g_egfield_spawn_slots_b[12] = 2;
    g_egfield_spawn_slots_b[13] = 1;
    g_egfield_spawn_slots_b[3] = 1;
    g_egfield_spawn_slots_b[16] = 2;
}
