#include "core/entity_slot_emit.h"

void EgCore_InitEntitySlot(
    EgCoreW12EntitySlot *entity,
    EgCoreW12DrawSlot *draw_slot,
    s32 kind,
    const EgCoreW12Vec4 *pos,
    const EgCoreW12Vec4 *rot,
    const EgCoreW12Vec4 *scale) {
    u32 kind_u;

    entity->draw_slot = draw_slot;
    entity->kind = (u8)kind;
    if (pos != NULL) {
        entity->pos = *pos;
    }
    if (rot != NULL) {
        entity->rot = *rot;
    }
    if (scale != NULL) {
        entity->scale = *scale;
    }

    entity->color.x = 128.0f;
    entity->color.y = 128.0f;
    entity->color.z = 128.0f;
    entity->color.w = 128.0f;

    if ((draw_slot->flags_01 & 1U) != 0U) {
        EgField_InitActorSkeleton(entity);
    }

    kind_u = (u32)kind;
    if (kind_u >= 10U) {
        return;
    }

    switch (kind_u) {
        case 0U:
        case 3U:
        case 4U:
        case 9U: {
            u32 aligned = Memory_AlignUp(egcore_w12_ptr_to_u32(g_egcore_draw_slice_cursor), 0x10U);
            EgCoreW12ProbeVolume *probe = egcore_w12_u32_to_probe(aligned);
            g_egcore_draw_slice_cursor = egcore_w12_advance_ptr(probe, 0x80U);
            entity->probe_volume = probe;
            EgCore_InitProbeVolume(entity, probe);
            break;
        }
        case 1U:
        case 2U: {
            u32 aligned = Memory_AlignUp(egcore_w12_ptr_to_u32(g_egcore_draw_slice_cursor), 0x10U);
            EgCoreW12ProbeVolume *probe = egcore_w12_u32_to_probe(aligned);
            entity->probe_volume = probe;
            g_egcore_draw_slice_cursor = egcore_w12_advance_ptr(probe, 0x90U);
            break;
        }
        case 5U:
        case 6U:
        case 7U:
        case 8U:
        default:
            break;
    }

    switch (kind_u) {
        case 0U:
        case 2U:
        case 3U:
        case 4U:
        case 9U:
            EgField_InitEntityShadowWork(entity);
            break;
        case 1U:
        case 5U:
        case 6U:
        case 7U:
        case 8U:
        default:
            break;
    }
}

void EgCore_EmitDmaPoint(s32 x, s32 y, s32 alpha, s32 color, s32 z_val) {
    u32 *cur;
    u32 *vert;
    u32 vx;
    u32 vy;

    cur = g_egcore_gif_cursor;
    cur[0] = 1U;
    cur[1] = (alpha == EGCORE_W12_ALPHA_OPAQUE) ? EGCORE_W12_GIF_PRIM_POINT : EGCORE_W12_GIF_PRIM_POINT_ABE;
    cur[2] = EGCORE_W12_GIF_REGS_XYZ2_RGBAQ;
    cur[3] = 0U;
    vert = cur + 4;

    vx = (u32)(x + EGCORE_W12_SCREEN_X_BASE) << 4;
    vy = (u32)(y + EGCORE_W12_SCREEN_Y_BASE) << 3;

    if (color < 0x100) {
        vert[0] = (u32)color;
        vert[1] = (u32)color;
        vert[2] = (u32)color;
    } else {
        vert[0] = (u32)color >> 16;
        vert[1] = ((u32)color >> 8) & 0xFFU;
        vert[2] = (u32)color & 0xFFU;
    }
    vert[3] = (u32)alpha;
    vert[4] = vx;
    vert[5] = vy;
    vert[6] = (u32)z_val;
    vert[7] = 0U;

    g_egcore_gif_cursor = vert + 8;
}

void EgCore_AllocDrawPartSlice(EgCoreW12DrawSlot *slot, const EgCoreW12DrawDesc *desc, s32 mode, s32 part_idx) {
    if ((desc->part_flags[part_idx] & 1U) != 0U) {
        EgCore_AllocDrawSlots(slot, desc, mode, part_idx);
        return;
    }
    EgCore_AllocDrawSliceWithScratchBanks(slot, desc, mode, part_idx);
}

void EgCore_NoopStub(void) {
}
