#include "core/entity_eval_part.h"

static s32 egcore_eval_pulse_bright(s32 pulse_enable) {
    if (pulse_enable == 0) {
        return 0x70;
    }
    u32 mod_val = (u32)g_egequip_default_state_id % 0x58u;
    f32 s = sinf((f32)mod_val / 14.0f);
    return (s32)(s * 56.0f) + 0x70;
}

static const EgCoreShiftJisGlyphEntry *egcore_lookup_sjis_icon(u16 code) {
    static const EgCoreShiftJisGlyphEntry table[16] = {
        { 0x8E61u, 0u, 0x00000080, &g_egcore_w9_glyph_box_2fc8 },
        { 0x9240u, 0u, 0x00000080, &g_egcore_w9_glyph_box_2fdc },
        { 0x93CBu, 0u, 0x00000080, &g_egcore_w9_glyph_box_2ff0 },
        { 0x978Bu, 0u, 0x00000080, &g_egcore_w9_glyph_box_3004 },
        { 0x8EF7u, 0u, 0x00000080, &g_egcore_w9_glyph_box_3018 },
        { 0x898Au, 0u, 0x00000080, &g_egcore_w9_glyph_box_302c },
        { 0x9380u, 0u, 0x00000080, &g_egcore_w9_glyph_box_3040 },
        { 0x9590u, 1u, 0x00000080, &g_egcore_w9_glyph_box_3054 },
        { 0x8A95u, 1u, 0x00000080, &g_egcore_w9_glyph_box_3068 },
        { 0x8A5Au, 1u, 0x00000080, &g_egcore_w9_glyph_box_307c },
        { 0x91ABu, 1u, 0x00000080, &g_egcore_w9_glyph_box_3090 },
        { 0x8341u, 1u, 0x00000080, &g_egcore_w9_glyph_box_30a4 },
        { 0x93C5u, 2u, 0x00A546B9, &g_egcore_w9_glyph_box_30b8 },
        { 0xE183u, 2u, 0x005ADC00, &g_egcore_w9_glyph_box_30cc },
        { 0x8EF4u, 2u, 0x00E6C800, &g_egcore_w9_glyph_box_30e0 },
        { 0x9595u, 2u, 0x00DC3232, &g_egcore_w9_glyph_box_30f4 }
    };
    s32 i;
    for (i = 0; i < 16; i++) {
        if (table[i].code == code) {
            return &table[i];
        }
    }
    return NULL;
}

static void egcore_upload_glyph_scratch(EgCoreGlyphScratch *scratch) {
    u32 tag_word;
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x04u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x00u, 0x10000006u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x08u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x0Cu, 0u);
    sceGsSetDefLoadImage(egcore_spr_ptr(0x10u), 0x3FE0, 1, 0x14, 0, 0, 0x20, 0x20);
    tag_word = (u32)(egcore_mmio_read64(EGCORE_SPR_BASE + 0x60u) & 0x7FFFu) | 0x30000000u;
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x80u, EGCORE_SPR_BASE + 0x02u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x70u, tag_word);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x90u, 0x8001u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x94u, 0x10004000u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x98u, 0xEu);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0xA0u, 0xFFFFFFFFu);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0xA8u, 0x3Fu);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x74u, (u32)(uintptr_t)scratch);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x78u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x7Cu, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x84u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x88u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x8Cu, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0x9Cu, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0xA4u, 0u);
    egcore_mmio_write32(EGCORE_SPR_BASE + 0xACu, 0u);
    while ((egcore_mmio_read32(EGCORE_GIF_DMAC_CHCR) & 0x100u) != 0u) {
    }
    egcore_mmio_write32(EGCORE_GIF_DMAC_TADR, 0xF0000000u);
    egcore_mmio_write32(EGCORE_GIF_DMAC_CHCR, 0x105u);
}

static void egcore_build_bone_hierarchy_mat(const EgCoreEntity *entity, const EgCorePartDesc *part, EgCoreMat44 *out_mat) {
    const EgCoreBone *bone = &entity->bone_array->bones[part->bone_index];
    const EgCoreBone *parent;
    EgCoreMat44 child_mat;
    f32 rx = EgUtil_WrapAngle(bone->rot_x);
    f32 rz;
    f32 ry;
    sceVu0RotMatrixX(out_mat, &g_egfield_identity_matrix, rx);
    rz = EgUtil_WrapAngle(bone->rot_z);
    sceVu0RotMatrixZ(out_mat, out_mat, rz);
    ry = EgUtil_WrapAngle(bone->rot_y);
    sceVu0RotMatrixY(out_mat, out_mat, ry);
    sceVu0TransMatrix(out_mat, out_mat, &bone->pos);
    parent = bone->parent;
    while (parent != NULL) {
        f32 px = EgUtil_WrapAngle(parent->rot_x);
        f32 pz;
        f32 py;
        sceVu0RotMatrixX(&child_mat, &g_egfield_identity_matrix, px);
        pz = EgUtil_WrapAngle(parent->rot_z);
        sceVu0RotMatrixZ(&child_mat, &child_mat, pz);
        py = EgUtil_WrapAngle(parent->rot_y);
        sceVu0RotMatrixY(&child_mat, &child_mat, py);
        sceVu0TransMatrix(&child_mat, &child_mat, &parent->pos);
        *out_mat = egcore_vu0_mul_mat44(&child_mat, out_mat);
        parent = parent->parent;
    }
}

static const EgCorePartDesc *egcore_find_valid_part(const EgCoreModelHolder *holder, s32 part_id) {
    const EgCorePartDesc *part;
    if (holder == NULL || holder->parts == NULL) {
        return NULL;
    }
    part = holder->parts[part_id];
    if (part == NULL) {
        return NULL;
    }
    if (part_id >= (s32)part->max_parts || (s32)part->part_id != part_id) {
        return NULL;
    }
    return part;
}

static void egcore_apply_part_outputs(const EgCoreMat44 *final_mat, const EgCorePartDesc *part, EgCoreVec4 *out_pos, EgCoreVec4 *out_dir_angles, f32 clamp_pos, f32 clamp_neg) {
    EgCoreVec4 dir;
    f32 horiz;
    f32 pitch;
    f32 yaw;
    if (out_pos != NULL) {
        *out_pos = egcore_vu0_mul_mat_vec(final_mat->row[0], final_mat->row[1], final_mat->row[2], final_mat->row[3], part->local_pos);
    }
    if (out_dir_angles == NULL) {
        return;
    }
    dir = egcore_vu0_mul_mat3_vec_keep_w(final_mat->row[0], final_mat->row[1], final_mat->row[2], part->local_dir);
    horiz = sqrtf(dir.x * dir.x + dir.z * dir.z);
    pitch = atan2f(-dir.y, horiz);
    out_dir_angles->x = pitch;
    if (0.0f < pitch) {
        if (pitch == clamp_pos) {
            dir = egcore_vu0_mul_mat3_vec_keep_w(final_mat->row[0], final_mat->row[1], final_mat->row[2], g_egfield_w8_bone_aim_axis_b);
        }
    } else {
        f32 neg_pitch = -pitch;
        if (neg_pitch == clamp_neg) {
            dir = egcore_vu0_mul_mat3_vec_keep_w(final_mat->row[0], final_mat->row[1], final_mat->row[2], g_egfield_w8_bone_aim_axis_b);
        }
    }
    yaw = atan2f(dir.x, dir.z);
    out_dir_angles->y = EgUtil_WrapAngle(yaw);
    out_dir_angles->z = 0.0f;
    out_dir_angles->w = 1.0f;
}

void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 z, s32 flags, s32 skip_lines, s32 pulse_enable) {
    EgCoreGlyphScratch glyph_scratch;
    s32 color_base = egcore_eval_pulse_bright(pulse_enable);
    u32 line_skip = (u32)(skip_lines & 0xF);
    u32 remaining_skips = (line_skip - 1u) & 0xFFu;
    u32 line_count = 0u;
    s32 cur_x = x;
    s32 cur_y = y;
    s32 row_y = y + 2;
    u16 glyph_id;

    while (remaining_skips != 0xFFu) {
        while (*text++ != 0x2Fu) {
        }
        remaining_skips = (remaining_skips - 1u) & 0xFFu;
    }

    Memory_ZeroWords(egcore_glyph_word_ptr(&glyph_scratch, 0x10u), 0x10u);
    Memory_ZeroWords(egcore_glyph_word_ptr(&glyph_scratch, 0x160u), 0x10u);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

    while (*text != 0u) {
        u8 ch = *text;
        if (ch == 0x2Fu) {
            line_count = (line_count + 1u) & 0xFFu;
            if (line_count == 9u) {
                break;
            }
            text++;
            cur_y += 0x12;
            row_y += 0x12;
            cur_x = x;
            continue;
        }
        if (ch == 0x20u) {
            cur_x += 9;
            text++;
            continue;
        }
        if (ch == 0x81u && text[1] == 0x40u) {
            cur_x += 9;
            text += 2;
            continue;
        }
        if (ch == 0x28u) {
            s32 param_accum = 0;
            text++;
            while (*text != 0x29u) {
                u8 tag = *text++;
                if (tag == 0x74u) {
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e90, &g_egcore_w9_glyph_box_2f78, cur_x + 1, row_y, z, 0x80, flags);
                    param_accum += 0x12;
                } else if (tag == 0x73u) {
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e90, &g_egcore_w9_glyph_box_2f8c, cur_x + 1, row_y, z, 0x80, flags);
                    param_accum += 0x12;
                } else if (tag == 0x63u) {
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e90, &g_egcore_w9_glyph_box_2fa0, cur_x + 1, row_y, z, 0x80, flags);
                    param_accum += 0x12;
                } else if (tag == 0x66u) {
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e90, &g_egcore_w9_glyph_box_2fb4, cur_x + 1, row_y, z, 0x80, flags);
                    param_accum += 0x12;
                } else if (tag == 0x64u) {
                    color_base = egcore_eval_pulse_bright(pulse_enable);
                } else if (tag == 0x72u) {
                    color_base = 0x20;
                } else if (tag == 0x67u) {
                    s32 g_val = egcore_eval_pulse_bright(pulse_enable);
                    color_base = (g_val << 16) | 0x2020;
                } else if (tag == 0x62u) {
                    s32 b_val = egcore_eval_pulse_bright(pulse_enable);
                    color_base = (b_val << 8) | 0x300030;
                } else if (tag == 0x79u) {
                    s32 y_hi = (egcore_eval_pulse_bright(pulse_enable) << 16) | 0x20;
                    s32 y_mid = egcore_eval_pulse_bright(pulse_enable);
                    color_base = y_hi | (y_mid << 8);
                } else {
                    param_accum = param_accum * 10 + (s32)tag - 0x30;
                }
            }
            cur_x += param_accum;
            text++;
            continue;
        }
        if ((ch & 0x80u) != 0u) {
            u16 sjis = (u16)(((u16)text[0] << 8) | (u16)text[1]);
            const EgCoreShiftJisGlyphEntry *icon = egcore_lookup_sjis_icon(sjis);
            if (icon != NULL) {
                if (icon->group == 0u) {
                    cur_x += 9;
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2ea0, icon->box, cur_x + 1, row_y, z, icon->rgb, flags);
                    cur_x += 12;
                } else if (icon->group == 1u) {
                    cur_x += 9;
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e98, icon->box, cur_x + 3, cur_y + 4, z, icon->rgb, flags);
                    cur_x += 18;
                } else {
                    EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2ea8, icon->box, cur_x + 3, cur_y + 4, z, icon->rgb, flags);
                    cur_x += 18;
                    EgCore_FlushGifPacket(0x1C);
                    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
                }
                text += 2;
                continue;
            }
        }

        text = EgAnim_DecodeNextGlyph(text, &glyph_id);
        EgAnim_InitGridSpritesA(glyph_id, &glyph_scratch);
        SCE__internal_sub_001BECB8(&glyph_scratch, &glyph_id);
        egcore_upload_glyph_scratch(&glyph_scratch);
        EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e80, &g_egcore_w9_glyph_box_2eb0, cur_x + 2, cur_y + 3, z, 0x20, flags - 1);
        EgCore_EmitDmaTexSprite(&g_egcore_w9_tex0_2e80, &g_egcore_w9_glyph_box_2eb0, cur_x + 1, cur_y + 2, z, color_base, flags);
        cur_x += 9;
        EgCore_FlushGifPacket(0x1C);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    }
}

void EgCore_ApplyDynamicLightAttenuation(EgCoreEntity *entity, const EntityEvalPartEgCoreMeshDrawHeader *mesh, s32 bone_idx, EgCoreVec4 *dst_colors) {
    EgCoreAnimState *anim = entity->anim_state;
    EgCoreEntityLightState *light_state = entity->light_state;
    u8 flags = anim->flags;
    u8 light_count = light_state->count;
    EgCoreMat44 mat;
    s32 i;

    if ((flags & 1u) != 0u) {
        const EgCoreBone *bone = &entity->bone_array->bones[bone_idx];
        EgCoreVec4 inv_pos;
        inv_pos.x = -bone->pos.x;
        inv_pos.y = -bone->pos.y;
        inv_pos.z = -bone->pos.z;
        inv_pos.w = 1.0f;
        sceVu0TransMatrix(&mat, &g_egfield_identity_matrix, &inv_pos);
        for (i = 0; i < 4; i++) {
            mat.row[i] = egcore_vu0_mul_xyzw(mat.row[i], entity->mat_40.row[0]);
        }
    } else if (entity->rot.y != 0.0f) {
        f32 wrapped = EgUtil_WrapAngle(-entity->rot.y);
        sceVu0RotMatrixY(&mat, &g_egfield_identity_matrix, wrapped);
        for (i = 0; i < 4; i++) {
            mat.row[i] = egcore_vu0_mul_xyzw(mat.row[i], entity->scale);
        }
    } else {
        mat = entity->mat_40;
    }

    while (light_count != 0u) {
        u16 vert_count = mesh->vert_count;
        const EgCoreVec4 *src_verts = mesh->verts;
        EgCoreVec4 light_vec;
        f32 inv_radius;
        u8 cur_flags = anim->flags;

        light_count--;
        if ((cur_flags & 1u) != 0u) {
            EgCoreVec4 local_pos = light_state->lights[light_count];
            local_pos.w = 1.0f;
            light_vec = egcore_vu0_mul_mat_vec(mat.row[0], mat.row[1], mat.row[2], mat.row[2], local_pos);
            inv_radius = light_state->lights[light_count].w;
        } else {
            light_vec = light_state->lights[light_count];
            inv_radius = light_vec.w;
        }
        light_vec.w = (inv_radius != 0.0f) ? (1.0f / inv_radius) : 0.0f;

        if (light_count == 0u) {
            u16 v;
            for (v = 0u; v < vert_count; v++) {
                f32 dx = src_verts[v].x - light_vec.x;
                f32 dy = src_verts[v].y - light_vec.y;
                f32 dz = src_verts[v].z - light_vec.z;
                f32 dist_sq = dx * dx + dy * dy + dz * dz;
                f32 dist = sqrtf((dist_sq >= 0.0f) ? dist_sq : 0.0f);
                f32 atten = light_vec.w - dist;
                if (atten < 0.0f) {
                    atten = 0.0f;
                }
                dst_colors[v].x = atten * inv_radius;
            }
        } else if (light_count == 1u) {
            u16 v;
            for (v = 0u; v < vert_count; v++) {
                f32 dx = src_verts[v].x - light_vec.x;
                f32 dy = src_verts[v].y - light_vec.y;
                f32 dz = src_verts[v].z - light_vec.z;
                f32 dist_sq = dx * dx + dy * dy + dz * dz;
                f32 dist = sqrtf((dist_sq >= 0.0f) ? dist_sq : 0.0f);
                f32 atten = light_vec.w - dist;
                if (atten < 0.0f) {
                    atten = 0.0f;
                }
                dst_colors[v].y = atten * inv_radius;
            }
        }
    }
}

void EgCore_SetupEntityLights(EgCoreEntity *entity) {
    EgCoreAnimState *anim = entity->anim_state;
    EgCoreEntityLightState *light_state = entity->light_state;
    u8 found = 0u;
    s32 i;

    entity->light_cb = NULL;
    if (anim->active != 0u) {
        s32 pass;
        for (pass = 0; pass < 2; pass++) {
            s32 slot_idx;
            for (slot_idx = 0; slot_idx < 32; slot_idx++) {
                const EgCoreTaskSlot *slot = &g_egcore_task_slots[slot_idx];
                const EgCoreEntity *owner;
                const EgCoreEntityBounds *bounds;
                EgCoreVec4 diff;
                f32 dist_xz;
                f32 range;
                f32 ent_y_min;
                f32 ent_y_max;

                if (slot->active == 0u || (slot->flags & 4u) != 0u) {
                    continue;
                }
                owner = slot->owner;
                if (owner != NULL && owner->transform_mode == 2u && owner->hidden_flag != 0u) {
                    continue;
                }
                if (pass == 0) {
                    if ((slot->flags & 1u) != 0u) {
                        continue;
                    }
                } else {
                    if ((slot->flags & 1u) == 0u) {
                        continue;
                    }
                }

                diff.x = slot->pos.x - entity->pos.x;
                diff.y = slot->pos.y - entity->pos.y;
                diff.z = slot->pos.z - entity->pos.z;
                diff.w = slot->pos.w;
                dist_xz = sqrtf(diff.x * diff.x + diff.z * diff.z);
                bounds = anim->bounds;
                range = slot->radius + bounds->radius * entity->scale.x;
                if (range <= dist_xz) {
                    continue;
                }
                ent_y_min = entity->pos.y + bounds->min_y * entity->scale.y;
                if ((slot->pos.y + slot->radius) < ent_y_min) {
                    continue;
                }
                ent_y_max = entity->pos.y + bounds->max_y * entity->scale.y;
                if (ent_y_max < (slot->pos.y - slot->radius)) {
                    continue;
                }

                if (entity->rot.y != 0.0f) {
                    EgCoreMat44 rot_mat;
                    sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, -entity->rot.y);
                    light_state->lights[found] = egcore_vu0_mul_mat3_vec_keep_w(rot_mat.row[0], rot_mat.row[1], rot_mat.row[2], diff);
                } else {
                    light_state->lights[found] = diff;
                }
                light_state->lights[found].w = 1.0f / slot->radius;

                if ((slot->pulse_flag & 1u) != 0u) {
                    u32 phase = (u32)g_egequip_default_state_id % 0xAu;
                    f32 pulse = sinf((f32)phase * g_egcore_w9_float_a58c) * g_egcore_w9_float_a590 + 1.0f;
                    EgCoreVec4 scale_vec;
                    scale_vec.x = pulse;
                    scale_vec.y = pulse;
                    scale_vec.z = pulse;
                    scale_vec.w = 1.0f;
                    light_state->colors[found] = egcore_vu0_mul_xyz_keep_w(slot->color, scale_vec);
                } else {
                    light_state->colors[found] = slot->color;
                }

                found++;
                if (found >= 2u) {
                    break;
                }
            }
            if (found >= 2u) {
                break;
            }
        }
    }

    for (i = (s32)found; i < 2; i++) {
        light_state->colors[i] = g_egcore_default_quad;
    }
    light_state->count = found;
    if (found != 0u) {
        entity->light_cb = EgCore_ApplyDynamicLightAttenuation;
    }
}

void EgCore_EvalEntityPartTransformA(const EgCoreEntity *entity, const EgCoreModelHolder *holder, s32 part_id, EgCoreVec4 *out_pos, EgCoreVec4 *out_dir_angles) {
    const EgCorePartDesc *part = egcore_find_valid_part(holder, part_id);
    EgCoreMat44 world_mat;
    EgCoreMat44 local_mat;
    EgCoreMat44 final_mat;
    u8 mode;

    if (part == NULL) {
        if (out_pos != NULL) {
            *out_pos = entity->pos;
        }
        if (out_dir_angles != NULL) {
            *out_dir_angles = entity->rot;
        }
        return;
    }

    if ((entity->anim_state->flags & 1u) != 0u) {
        egcore_build_bone_hierarchy_mat(entity, part, &world_mat);
    } else {
        sceVu0RotMatrixY(&world_mat, &g_egfield_identity_matrix, 0.0f);
    }

    mode = entity->transform_mode;
    if (mode == 2u) {
        f32 ry = EgUtil_WrapAngle(entity->rot.y);
        s32 i;
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, ry);
        for (i = 0; i < 3; i++) {
            local_mat.row[i] = egcore_vu0_mul_xyz_keep_w(local_mat.row[i], entity->scale);
        }
    } else if (mode == 3u) {
        f32 rz;
        f32 rx;
        f32 ry;
        s32 i;
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, g_egcore_w9_angle_a5ac);
        rz = EgUtil_WrapAngle(entity->rot.z);
        sceVu0RotMatrixZ(&local_mat, &local_mat, rz);
        rx = EgUtil_WrapAngle(entity->rot.x);
        sceVu0RotMatrixX(&local_mat, &local_mat, rx);
        ry = EgUtil_WrapAngle(entity->rot.y);
        sceVu0RotMatrixY(&local_mat, &local_mat, ry);
        for (i = 0; i < 3; i++) {
            local_mat.row[i] = egcore_vu0_mul_xyz_keep_w(local_mat.row[i], entity->scale);
        }
        if (entity->flip_x != 0u) {
            local_mat.row[0].x = -local_mat.row[0].x;
            local_mat.row[0].z = -local_mat.row[0].z;
        }
    } else {
        f32 rz;
        f32 rx;
        f32 ry;
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, g_egcore_w9_angle_a5a8);
        rz = EgUtil_WrapAngle(entity->rot.z);
        sceVu0RotMatrixZ(&local_mat, &local_mat, rz);
        rx = EgUtil_WrapAngle(entity->rot.x);
        sceVu0RotMatrixX(&local_mat, &local_mat, rx);
        ry = EgUtil_WrapAngle(entity->rot.y);
        sceVu0RotMatrixY(&local_mat, &local_mat, ry);
    }

    final_mat = egcore_vu0_mul_mat44(&local_mat, &world_mat);
    egcore_apply_part_outputs(&final_mat, part, out_pos, out_dir_angles, g_egcore_w9_angle_a5b0, g_egcore_w9_angle_a5b4);
}

void EgCore_EvalEntityPartTransformB(const EgCoreEntity *entity, const EgCoreModelHolder *holder, s32 part_id, EgCoreVec4 *out_pos, EgCoreVec4 *out_dir_angles) {
    const EgCorePartDesc *part = egcore_find_valid_part(holder, part_id);
    EgCoreMat44 world_mat;
    EgCoreMat44 local_mat;
    u8 mode;

    if (part == NULL) {
        if (out_pos != NULL) {
            *out_pos = entity->pos;
        }
        if (out_dir_angles != NULL) {
            *out_dir_angles = entity->rot;
        }
        return;
    }

    if ((entity->anim_state->flags & 1u) != 0u) {
        egcore_build_bone_hierarchy_mat(entity, part, &world_mat);
    } else {
        sceVu0RotMatrixY(&world_mat, &g_egfield_identity_matrix, 0.0f);
    }

    mode = entity->transform_mode;
    if (mode == 2u) {
        f32 ry = EgUtil_WrapAngle(entity->rot.y);
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, ry);
    } else if (mode == 3u) {
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, g_egcore_w9_angle_a5bc);
        world_mat = egcore_vu0_mul_mat44(&local_mat, &world_mat);
        if (entity->flip_x != 0u) {
            local_mat.row[0].x = -local_mat.row[0].x;
            local_mat.row[0].z = -local_mat.row[0].z;
        }
    } else {
        sceVu0RotMatrixY(&local_mat, &g_egfield_identity_matrix, g_egcore_w9_angle_a5b8);
        world_mat = egcore_vu0_mul_mat44(&local_mat, &world_mat);
    }

    egcore_apply_part_outputs(&world_mat, part, out_pos, out_dir_angles, g_egcore_w9_angle_a5c0, g_egcore_w9_angle_a5c4);
}
