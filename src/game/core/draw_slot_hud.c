#include "core/draw_slot_hud.h"

void EgCore_UpdateHudStripQuads(void) {
    u32 indices[EGCORE_W11_HUD_INDEX_COUNT];
    EgCoreW11HudStripQuad *quad;
    s32 timer;
    s32 phase;
    s32 phase_base;
    s32 unchanged;
    s32 triplet;
    u32 idx;
    u32 tex_u;
    u32 x_coord;

    quad = g_egcore_hud_strip_quads;
    for (idx = 0U; idx < EGCORE_W11_HUD_INDEX_COUNT; idx++) {
        indices[idx] = g_egcore_w11_hud_strip_indices[idx];
    }

    if (g_egequip_reward_table != 0x25) {
        return;
    }

    if (FlagTable_GetBit(0x25, 0) == 0) {
        g_egcore_w11_hud_strip_timer = 0;
        return;
    }

    timer = g_egcore_w11_hud_strip_timer + 1;
    g_egcore_w11_hud_strip_timer = timer;
    phase = (timer / 0x2A3) % 8;
    phase_base = phase * 0x1B;
    unchanged = 1;

    for (triplet = 8; triplet >= 0; triplet--) {
        s32 byte_idx;
        for (byte_idx = 2; byte_idx >= 0; byte_idx--) {
            s32 pal_idx = (triplet * 3) + byte_idx;
            u8 target = g_egcore_w10_hud_strip_palette_src[phase_base + pal_idx];
            if (Math_StepTowardU8((s32)target, &g_egcore_w7_hud_strip_palette[pal_idx], 2) != -1) {
                unchanged = 0;
            }
        }
    }

    if (unchanged != 0) {
        return;
    }

    tex_u = 0x790U;
    x_coord = 0x7D00U;
    for (idx = 0U; idx < EGCORE_W11_HUD_STRIP_COUNT; idx++) {
        u32 idx0;
        u32 idx1;
        u32 pal0_off;
        u32 pal1_off;
        u32 u_shifted;

        if (idx == 5U) {
            continue;
        }

        idx0 = indices[idx];
        idx1 = indices[idx + 1U];
        pal0_off = idx0 * 3U;
        pal1_off = idx1 * 3U;
        u_shifted = tex_u << 4;
        tex_u += 0x40U;

        quad->header.words[0] = 0x00008004U;
        quad->header.words[1] = 0x20064000U;
        quad->header.words[2] = 0x00000041U;
        quad->header.words[3] = 0U;

        quad->verts[0].r = g_egcore_w7_hud_strip_palette[pal1_off + 0U];
        quad->verts[0].g = g_egcore_w7_hud_strip_palette[pal1_off + 1U];
        quad->verts[0].b = g_egcore_w7_hud_strip_palette[pal1_off + 2U];
        quad->verts[0].a = 0x7FU;
        quad->verts[0].flags_x = 0x6C00U;
        quad->verts[0].y_coord = x_coord;
        quad->verts[0].z_depth = 0x10U;
        quad->verts[0].pad_1c = 0U;

        quad->verts[1].r = g_egcore_w7_hud_strip_palette[pal0_off + 0U];
        quad->verts[1].g = g_egcore_w7_hud_strip_palette[pal0_off + 1U];
        quad->verts[1].b = g_egcore_w7_hud_strip_palette[pal0_off + 2U];
        quad->verts[1].a = 0x7FU;
        quad->verts[1].flags_x = 0x6C00U;
        quad->verts[1].y_coord = u_shifted;
        quad->verts[1].z_depth = 0x10U;
        quad->verts[1].pad_1c = 0U;

        quad->verts[2].r = g_egcore_w7_hud_strip_palette[pal1_off + 0U];
        quad->verts[2].g = g_egcore_w7_hud_strip_palette[pal1_off + 1U];
        quad->verts[2].b = g_egcore_w7_hud_strip_palette[pal1_off + 2U];
        quad->verts[2].a = 0x7FU;
        quad->verts[2].flags_x = 0x9400U;
        quad->verts[2].y_coord = x_coord;
        x_coord += 0x400U;
        quad->verts[2].z_depth = 0x10U;
        quad->verts[2].pad_1c = 0U;

        quad->verts[3].r = g_egcore_w7_hud_strip_palette[pal0_off + 0U];
        quad->verts[3].g = g_egcore_w7_hud_strip_palette[pal0_off + 1U];
        quad->verts[3].b = g_egcore_w7_hud_strip_palette[pal0_off + 2U];
        quad->verts[3].a = 0x7FU;
        quad->verts[3].flags_x = 0x9400U;
        quad->verts[3].y_coord = u_shifted;
        quad->verts[3].z_depth = 0x10U;
        quad->verts[3].pad_1c = 0U;

        quad++;
    }
}

void EgCore_InitDrawSlot(EgCoreW11DrawSlot *slot, s32 mode, s32 item_id, s32 slot_idx) {
    const EgCoreW11DrawDesc *desc = egcore_w11_pool_as_desc(g_egcore_draw_pool_cursor);
    u32 tex_count;
    u32 part_count;
    u32 tex_upload_count;
    u32 idx;

    slot->flags_01 = desc->flags_02;
    slot->part_count = desc->part_count;
    slot->part_flags[0] = desc->part_flags[0];
    slot->part_flags[1] = desc->part_flags[1];
    slot->part_flags[2] = desc->part_flags[2];
    slot->part_flags[3] = desc->part_flags[3];
    slot->item_id = (s16)item_id;
    slot->tex_table = NULL;

    g_egcore_draw_pool_cursor += 12;

    tex_count = desc->tex_count;
    if (tex_count != 0U) {
        EgCoreW11TexSlot *tex_units = egcore_w11_pool_as_tex_slot(g_egcore_draw_pool_cursor);
        s32 max_slot = 0;
        u32 table_len;

        for (idx = 0U; idx < tex_count; idx++) {
            s32 id = tex_units[idx].slot_id;
            if (max_slot < id) {
                max_slot = id;
            }
        }
        table_len = (u32)(max_slot + 1);
        slot->tex_table = egcore_w11_alloc_tex_table(table_len);

        for (idx = 0U; idx < desc->tex_count; idx++) {
            EgCoreW11TexSlot *unit = egcore_w11_pool_as_tex_slot(g_egcore_draw_pool_cursor);
            slot->tex_table[unit->slot_id] = unit;
            slot->tex_table[unit->slot_id]->table_size = (u8)table_len;
            g_egcore_draw_pool_cursor += 12;
        }
    }

    slot->slice_a[1] = NULL;
    slot->slice_a[0] = NULL;
    slot->slice_b[1] = NULL;
    slot->slice_b[0] = NULL;
    slot->model_data = 0U;
    slot->draw_state = 0U;

    part_count = desc->part_count_alt;
    for (idx = 0U; idx < part_count; idx++) {
        if ((desc->part_flags[idx] & 2U) == 0U) {
            EgCore_AllocDrawPartSlice(slot, desc, mode, (s32)idx);
        } else {
            EgField_ComputeRigBounds(slot, desc, (s32)idx);
        }
    }

    if (desc->cloth_flag != 0U) {
        EgField_InitClothWork(slot, desc, mode);
    }

    tex_upload_count = desc->tex_upload_count;
    if (tex_upload_count != 0U) {
        u32 *tex_hdr = g_egcore_draw_pool_cursor;
        for (idx = 0U; idx < desc->tex_upload_count; idx++) {
            tex_hdr = EgField_UploadTexAndClut(tex_hdr);
        }
    }

    EgBoot_WriteGroupTag(slot, 0);

    if ((u32)mode >= 10U) {
        slot->sound_handle_ptr = &g_egfield_warp_sound_handle;
        return;
    }

    switch (mode) {
        case 1:
        case 2:
            slot->sound_handle_ptr = &g_egstage_w9_sound_handle_1;
            break;
        case 3:
            slot->sound_handle_ptr = &g_egstage_w9_sound_handle_tbl[slot_idx];
            break;
        case 6:
            if (slot_idx == 10) {
                slot->sound_handle_ptr = &g_egfield_warp_sound_handle;
            } else {
                s32 tbl_idx = (slot_idx < 1) ? 3 : 4;
                if (slot_idx >= 4) {
                    tbl_idx++;
                }
                if (slot_idx >= 6) {
                    tbl_idx++;
                }
                slot->sound_handle_ptr = &g_egscript_gs_packet_table[tbl_idx];
            }
            break;
        case 0:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        default:
            slot->sound_handle_ptr = &g_egfield_warp_sound_handle;
            break;
    }
}

void EgCore_UpdateDrawSlotTex0(EgCoreW11DrawSlot *slot, u32 tbp0, u32 cbp) {
    u32 part_count = slot->part_count;
    u32 masked_tbp0 = tbp0 & 0x3FFFU;
    u32 masked_cbp = cbp & 0x3FFFU;
    u32 slice_idx;

    for (slice_idx = 0U; slice_idx < 2U; slice_idx++) {
        EgCoreW11DrawSlice *slice_a = slot->slice_a[slice_idx];
        EgCoreW11DrawSlice *slice_b;

        if (slice_a != NULL && part_count != 0U) {
            EgCoreW11DrawUnit *unit = slice_a->pool_start;
            u32 part_idx;

            for (part_idx = 0U; part_idx < part_count; part_idx++) {
                u32 sub_count = unit->sub_count;
                if (sub_count != 0U) {
                    u8 *sub = unit->sub_data_start;
                    u32 sub_idx;

                    for (sub_idx = 0U; sub_idx < sub_count; sub_idx++) {
                        u32 word_cnt = egcore_w11_read_u16_at(sub, 0x02U);
                        egcore_w11_patch_tex0_u64(sub, 0x18U, masked_tbp0, masked_cbp);
                        sub += 0x30U + (word_cnt << 5);
                    }
                }
                unit++;
            }
        }

        slice_b = slot->slice_b[slice_idx];
        if (slice_b != NULL && part_count != 0U) {
            EgCoreW11DrawUnit *units = slice_b->pool_start;
            u8 *cur = slice_b->tail_data;
            u32 part_idx;

            for (part_idx = 0U; part_idx < part_count; part_idx++) {
                u32 sub_count = units[part_idx].sub_count;
                u32 sub_idx;

                for (sub_idx = 0U; sub_idx < sub_count; sub_idx++) {
                    u32 word_cnt;

                    if (sub_idx == 0U) {
                        cur += 0x30U;
                    }
                    cur += 0x30U;
                    egcore_w11_patch_tex0_u64(cur, 0x30U, masked_tbp0, masked_cbp);
                    cur += 0x60U;
                    word_cnt = egcore_w11_read_u32_at(cur, 0U) & 0x7FFFU;
                    cur += 0x10U + (word_cnt * 0x40U) + 0x20U;
                }
            }
        }
    }
}

s32 EgCore_AddEnvContact(
    const EgCoreW11Vec4 *origin,
    EgCoreW11ContactOut *out_list,
    const EgCoreW11ContactSource *src,
    s32 index,
    f32 radius_bias,
    f32 y_bias
) {
    f32 thresh = src->radius + radius_bias;
    f32 dx = src->center.x - origin->x;
    f32 dy = (src->center.y - origin->y) + y_bias;
    f32 dz = src->center.z - origin->z;
    f32 dist_sq;
    f32 dist;
    EgCoreW11Vec4 dir;
    f32 weight;

    if (thresh <= dx || thresh <= dy || thresh <= dz) {
        return index;
    }

    dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    dist = sqrtf(dist_sq);
    if (thresh <= dist) {
        return index;
    }

    if (y_bias < dist) {
        f32 raw_x = src->center.x - origin->x;
        f32 raw_y = src->center.y - origin->y;
        f32 raw_z = src->center.z - origin->z;
        f32 raw_len = sqrtf((raw_x * raw_x) + (raw_y * raw_y) + (raw_z * raw_z));
        f32 inv_len = 1.0f / raw_len;
        dir.x = raw_x * inv_len;
        dir.y = raw_y * inv_len;
        dir.z = raw_z * inv_len;
        dir.w = 0.0f;
    } else {
        dir = egcore_w11_vu0_mul_mat3_vec(&g_egfield_env_matrices.mat_a, g_egcore_w11_contact_back_axis);
    }

    out_list->dir_x[index] = dir.x;
    out_list->dir_y[index] = dir.y;
    out_list->dir_z[index] = dir.z;

    weight = ((thresh - dist) / thresh) * 0.0078125f;
    if ((src->flags_01 & 1U) != 0U) {
        u32 phase_idx = g_egequip_default_state_id % 10U;
        f32 jitter_amp = weight * g_egcore_w11_contact_jitter_amp;
        f32 angle = (f32)phase_idx * g_egcore_w11_contact_jitter_phase;
        weight += jitter_amp * sinf(angle);
    }

    out_list->forces[index].x = src->force_x * weight;
    out_list->forces[index].y = src->force_y * weight;
    out_list->forces[index].z = src->force_z * weight;

    return index + 1;
}
