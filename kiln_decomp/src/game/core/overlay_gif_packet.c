#include "common.h"
#include "core/overlay_gif_packet.h"

u32 *EgCore_BeginGifTexPacket(const u64 *tex0_data) {
    u32 *packet_base = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    u32 *cursor = packet_base;
    u64 tex0_value = *tex0_data;

    *cursor++ = 1U;
    g_egcore_gif_cursor = cursor;
    *cursor++ = 0x102B4000U;
    g_egcore_gif_cursor = cursor;
    *cursor++ = 0xEU;
    g_egcore_gif_cursor = cursor;
    *cursor++ = 0U;
    g_egcore_gif_cursor = cursor;
    *cursor++ = (u32)tex0_value;
    *cursor++ = (u32)(tex0_value >> 32);
    g_egcore_gif_cursor = cursor;
    *cursor++ = 6U;
    *cursor++ = 0U;
    g_egcore_gif_cursor = cursor;
    return packet_base;
}

void EgCore_ClearTransientTaskSlots(void) {
    u32 i;

    for (i = 0; i < EGCORE_TASK_SLOT_COUNT; i++) {
        if (g_egcore_task_slots[i].active != 0U && (g_egcore_task_slots[i].slot_flags & 1U) == 0U) {
            g_egcore_task_slots[i].active = 0U;
        }
    }
}

void EgCore_ClearAllTaskSlots(void) {
    u32 i;

    for (i = 0; i < EGCORE_TASK_SLOT_COUNT; i++) {
        g_egcore_task_slots[i].active = 0U;
    }
}

void EgCore_ResetHudOverlay(void) {
    g_egcore_hud_overlay.scale = g_egcore_hud_default_scale;
    g_egcore_hud_overlay.pos_x = 0x144;
    g_egcore_hud_overlay.pos_y = 0x174;
    g_egcore_hud_overlay.alpha = 0x80U;
    g_egcore_hud_overlay.primary_timer = 0U;
    g_egcore_hud_overlay.secondary_timer = 0U;
    g_egcore_hud_overlay.active_flag = 0U;
}

s32 EgCore_HasMatchingSubEntry(const void *unused_ctx, const EgCoreMemberHolder *holder, s32 index) {
    const EgCoreIndexMember * const *members;
    s32 count;

    (void)unused_ctx;
    if (holder == NULL) {
        return -1;
    }
    members = holder->members;
    if (members == NULL) {
        return -1;
    }
    count = (s32)members[0]->member_count;
    if (index >= count) {
        return -1;
    }
    if ((s32)members[index]->member_index == index) {
        return 1;
    }
    return -1;
}

void EgCore_RegisterActorAttachment(OverlayGifPacketEgCoreEntityBody *entity, s32 param_id) {
    u32 i;

    for (i = 0; i < EGCORE_ATTACH_SLOT_COUNT; i++) {
        OverlayGifPacketEgCoreAttachSlot *slot = &g_egcore_attach_slots[i];

        if (slot->status == 1U && slot->owner == entity) {
            slot->status = 2U;
        }
        if (slot->status == 0U) {
            slot->status = 1U;
            slot->owner = entity;
            slot->attach_id = (s16)param_id;
            slot->timer = 0;
            slot->slot_attr = g_egcore_model_specs[entity->model_id].slot_attr;
            return;
        }
    }
}

void EgCore_AddOverlayPoints(s32 tier) {
    u32 side_index = g_egcore_party_status.active_side & 1U;

    switch (tier) {
        case 0:
            g_egcore_party_status.scores[side_index] += 100;
            break;
        case 1:
            g_egcore_party_status.scores[side_index] += 30;
            break;
        case 2:
            g_egcore_party_status.scores[side_index] += 10;
            break;
        default:
            break;
    }

    side_index = g_egcore_party_status.active_side & 1U;
    if (g_egcore_party_status.scores[side_index] >= 10000) {
        g_egcore_party_status.scores[side_index] = 9999;
    }
    g_egcore_hud_overlay.primary_timer = 0x50U;
}

void EgCore_FlushGifPacket(s32 eop_back_words) {
    u32 *packet_base = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    s32 qword_count = (s32)(g_egcore_gif_cursor - packet_base) >> 2;

    if (qword_count < 3) {
        return;
    }
    g_egcore_gif_cursor[-eop_back_words] |= 0x8000U;
    EgCore_SendGifPacketWordsBase(packet_base, qword_count);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0U) ? 1U : 0U;
}

void EgCore_UpdateModelMatrixAndQuad(void *model_unit_raw) {
    EgCoreModelUnit *model_unit = model_unit_raw;
    EgCoreMeshCtrl *mesh_ctrl = model_unit->mesh_ctrl;
    EgCoreMeshPacket *dma_packet;
    u8 frame_index;

    if (mesh_ctrl == NULL) {
        return;
    }
    EgCore_SelectModelAnimClip(model_unit, 0);
    EgField_CancelActiveEntityAction(model_unit, 1);
    dma_packet = mesh_ctrl->dma_packet;
    if (dma_packet != NULL) {
        frame_index = model_unit->anim_ctrl->active_track->frame_index;
        dma_packet->primary_quad = model_unit->mesh_ctrl->frame_buffer[frame_index].matrix_quad;
        dma_packet->default_quad = g_egcore_default_quad;
    }
}

void EgCore_TriggerOverlaySlotCheck(void) {
    u32 side_index;
    u32 slot_id;
    s32 action_result;

    if (g_egcore_overlay_locked != 0) {
        return;
    }
    if (g_egcore_overlay_timer <= 0) {
        return;
    }
    side_index = g_egcore_party_status.active_side & 1U;
    slot_id = g_egcore_hud_overlay.slot_ids[side_index];
    if (slot_id == 0xFFU) {
        return;
    }
    action_result = EgScript_ConsumeSlotActionCharge((s32)side_index, 8, (s32)slot_id);
    if (action_result != -1) {
        g_egcore_hud_overlay.secondary_timer = 0x50U;
    }
}
