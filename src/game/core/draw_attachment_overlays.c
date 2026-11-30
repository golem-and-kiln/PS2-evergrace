#include "core/draw_attachment_overlays.h"

static const u8 s_hud_strip_palette[EGCORE_W10_HUD_PALETTE_SIZE] = {
    0x64, 0x23, 0x32, 0x96, 0x19, 0x1E, 0xAA, 0x32, 0x05, 0xBE, 0x50, 0x00,
    0xDC, 0xA5, 0x00, 0x96, 0x82, 0x3C, 0x78, 0x64, 0x14, 0x64, 0x3C, 0x14,
    0x50, 0x32, 0x14, 0x50, 0x1E, 0x28, 0x64, 0x19, 0x1E, 0x78, 0x28, 0x0A,
    0x82, 0x5A, 0x0F, 0x7D, 0x5A, 0x0F, 0x46, 0x50, 0x32, 0x46, 0x3C, 0x14,
    0x32, 0x1E, 0x0A, 0x28, 0x19, 0x0A, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14,
    0x14, 0x14, 0x14, 0x14, 0x1E, 0x28, 0x14, 0x1E, 0x46, 0x14, 0x1E, 0x28,
    0x14, 0x14, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x19, 0x19, 0x1E,
    0x1E, 0x1E, 0x1E, 0x23, 0x28, 0x28, 0x3C, 0x32, 0x32, 0x78, 0x6E, 0x46,
    0x2D, 0x50, 0x46, 0x28, 0x28, 0x37, 0x1E, 0x1E, 0x23, 0x14, 0x14, 0x19,
    0x23, 0x1E, 0x1E, 0x28, 0x28, 0x28, 0x3C, 0x3C, 0x3C, 0x78, 0x50, 0x3C,
    0xDC, 0xBE, 0x6E, 0x96, 0x78, 0x5A, 0x78, 0x64, 0x5A, 0x5A, 0x3C, 0x46,
    0x28, 0x28, 0x32, 0x0F, 0x23, 0x2D, 0x14, 0x32, 0x3C, 0x2D, 0x41, 0x50,
    0x50, 0x50, 0x5A, 0x78, 0xAA, 0x91, 0x32, 0x55, 0x5F, 0x4B, 0x46, 0x55,
    0x37, 0x2D, 0x3C, 0x1E, 0x1E, 0x23, 0x00, 0x28, 0x3C, 0x00, 0x3C, 0x50,
    0x1E, 0x46, 0x64, 0x28, 0x50, 0x78, 0x78, 0x96, 0xB4, 0x1E, 0x32, 0x64,
    0x1E, 0x28, 0x50, 0x14, 0x1E, 0x32, 0x14, 0x14, 0x14, 0x00, 0x28, 0x3C,
    0x00, 0x3C, 0x50, 0x1E, 0x46, 0x64, 0x28, 0x50, 0x78, 0x78, 0x96, 0xB4,
    0x1E, 0x32, 0x64, 0x1E, 0x28, 0x50, 0x14, 0x1E, 0x32, 0x14, 0x14, 0x14,
};

static s32 egcore_w10_project_owner_point(
    EgCoreW10AttachSlot *slot,
    f32 cam_x,
    f32 cam_z,
    f32 sin_left,
    f32 cos_left,
    f32 sin_right,
    f32 cos_right,
    f32 y_adjust
) {
    EgCoreW10EntityBody *owner = slot->owner;
    f32 dx;
    f32 dz;
    s32 sx;
    s32 sy;

    if (owner->sub == NULL) {
        slot->status = 0U;
        return 0;
    }

    dx = owner->pos.x - cam_x;
    dz = owner->pos.z - cam_z;
    if ((cos_left * dx) < (sin_left * dz)) {
        slot->status = 0U;
        return 0;
    }
    if ((sin_right * dz) < (cos_right * dx)) {
        slot->status = 0U;
        return 0;
    }

    sceVu0RotMatrixZ(&g_egcore_w10_attach_work_mat, &g_egfield_identity_matrix, g_egfield_env_matrices.rot_z);
    sceVu0RotMatrixX(&g_egcore_w10_attach_work_mat, &g_egcore_w10_attach_work_mat, g_egfield_env_matrices.rot_x);
    sceVu0RotMatrixY(&g_egcore_w10_attach_work_mat, &g_egcore_w10_attach_work_mat, g_egfield_env_matrices.rot_y);

    g_egcore_w10_attach_world_pos = owner->pos;
    g_egcore_w10_attach_world_pos.y -= y_adjust;
    g_egcore_w10_attach_world_pos = egcore_w10_vu0_sub_xyz_keep_w(
        g_egcore_w10_attach_world_pos,
        g_egfield_env_matrices.cam_pos
    );
    g_egcore_w10_attach_work_mat.cols[3] = egcore_w10_vu0_add_xyz_keep_w(
        g_egcore_w10_attach_work_mat.cols[3],
        g_egcore_w10_attach_world_pos
    );

    egcore_w10_vu0_mul_mat_mat(
        &g_egcore_w10_attach_proj_mat,
        &g_egfield_env_matrices.mat_b,
        &g_egcore_w10_attach_work_mat
    );
    g_egcore_w10_attach_screen_pts[0] = egcore_w10_vu0_project_ftoi4(
        &g_egcore_w10_attach_proj_mat,
        g_egcore_w10_attach_unit_vec
    );

    sx = g_egcore_w10_attach_screen_pts[0].x >> 4;
    if ((u32)(sx - 0x6C0) >= 0x281U) {
        slot->status = 0U;
        return 0;
    }

    sy = g_egcore_w10_attach_screen_pts[0].y >> 4;
    if ((sy - 0x790) < 0 || (sy - 0x790) >= 0x1C1) {
        slot->status = 0U;
        return 0;
    }

    if (g_egcore_w10_attach_screen_pts[0].z < 0) {
        slot->status = 0U;
        return 0;
    }

    return 1;
}

static void egcore_w10_emit_attach_sprite_pair(u32 uv_index, s32 pt_offset) {
    s32 i;

    egcore_w10_emit_gif_header4(2U, 0x302B4000U, 0x412U, 0U);
    for (i = 0; i < 2; i++) {
        egcore_w10_emit_gif_sprite_entry(
            &g_egcore_w10_attach_uv_quads[uv_index + (u32)i],
            &g_egcore_w10_attach_rgba,
            &g_egcore_w10_attach_screen_pts[pt_offset + i]
        );
    }
}

static s32 egcore_w10_wave_y_delta(s32 idx) {
    switch (idx) {
        case 2:
            return -0x30;
        case 1:
        case 3:
        case 13:
            return -0x20;
        case 0:
        case 4:
        case 12:
        case 14:
        case 20:
            return -0x10;
        case 6:
        case 10:
        case 16:
        case 18:
        case 22:
            return 0x10;
        case 7:
        case 9:
        case 17:
            return 0x20;
        case 8:
            return 0x30;
        default:
            return 0;
    }
}

static s32 egcore_w10_setup_status_badge_layout(const EgCoreW10AttachSlot *slot, s32 default_loops) {
    s32 timer = slot->timer;
    s32 loops = default_loops;

    switch (slot->status - 3U) {
        case 0U: {
            s32 rem = timer - ((timer / 4) * 4);
            s32 step_x = (rem == 3) ? 0 : (rem - 1);
            s32 cap = (timer > 4) ? 5 : timer;
            g_egcore_w10_attach_screen_pts[0].x -= ((cap * 2) - step_x) << 4;
            g_egcore_w10_attach_screen_pts[1].y += (cap * 6) << 3;
            g_egcore_w10_attach_screen_pts[0].y -= (cap * 6) << 3;
            loops = step_x;
            break;
        }
        case 1U: {
            s32 cap = (timer > 4) ? 5 : timer;
            g_egcore_w10_attach_screen_pts[0].x -= cap << 6;
            g_egcore_w10_attach_screen_pts[0].y -= (cap * 6) << 3;
            break;
        }
        case 2U:
            g_egcore_w10_attach_screen_pts[0].x -= 0x260;
            g_egcore_w10_attach_screen_pts[0].y -= 0x58;
            g_egcore_w10_attach_screen_pts[1].x -= 0x200;
            g_egcore_w10_attach_screen_pts[1].y -= 0x28;
            loops = timer >> 4;
            break;
        case 3U: {
            s32 val = (timer < 0x10) ? ((timer * 9) / 5) : 0x1B;
            g_egcore_w10_attach_uv_quads[11].y = (f32)(val + 3) * 0.0078125f;
            g_egcore_w10_attach_screen_pts[0].y -= 0xA0;
            g_egcore_w10_attach_screen_pts[1].y = g_egcore_w10_attach_screen_pts[0].y + (val << 3);
            g_egcore_w10_attach_screen_pts[0].x -= 0xC0;
            loops = val;
            break;
        }
        case 4U: {
            s32 rem = timer - ((timer / 4) * 4);
            s32 off = (rem == 3) ? 0 : (rem - 1);
            s32 width = (timer > 3) ? 0x20 : (timer << 3);
            s32 half_width = width / 2;
            g_egcore_w10_attach_screen_pts[1].y += half_width << 3;
            g_egcore_w10_attach_screen_pts[0].x -= (width - off) << 4;
            g_egcore_w10_attach_screen_pts[0].y -= half_width << 3;
            g_egcore_w10_attach_screen_pts[1].x += off << 4;
            loops = off;
            break;
        }
        case 5U: {
            s32 base_x = g_egcore_w10_attach_screen_pts[0].x;
            s32 base_y = g_egcore_w10_attach_screen_pts[0].y;
            g_egcore_w10_attach_screen_pts[2].x = base_x - 0x530;
            g_egcore_w10_attach_screen_pts[2].y = base_y - 0xB0;
            g_egcore_w10_attach_screen_pts[3].x = base_x + 0x140;
            g_egcore_w10_attach_screen_pts[3].y = base_y + 0xF0;

            if (timer < 10) {
                s32 delta = 10 - timer;
                s32 dy = (8 - (delta / 2)) << 3;
                g_egcore_w10_attach_screen_pts[0].x = base_x - ((0x4D - delta) << 4);
                g_egcore_w10_attach_screen_pts[1].x -= delta << 4;
                g_egcore_w10_attach_screen_pts[1].y += dy;
                g_egcore_w10_attach_screen_pts[0].y = base_y - dy;
                loops = delta;
            } else if (timer >= 0x33) {
                s32 delta = timer - 0x32;
                s32 dy = (8 - (delta / 2)) << 3;
                g_egcore_w10_attach_screen_pts[0].x = base_x - ((delta << 5) + 0x4D0);
                g_egcore_w10_attach_screen_pts[1].x += delta << 5;
                g_egcore_w10_attach_screen_pts[1].y += dy;
                g_egcore_w10_attach_screen_pts[0].y = base_y - dy;
                loops = delta;
            } else {
                g_egcore_w10_attach_screen_pts[0].x = base_x - 0x4D0;
                g_egcore_w10_attach_screen_pts[0].y = base_y - 0x40;
                g_egcore_w10_attach_screen_pts[1].y += 0x40;
            }
            break;
        }
        default:
            break;
    }

    return loops;
}

static void egcore_w10_draw_status_badge_pass(
    f32 cam_x,
    f32 cam_z,
    f32 sin_left,
    f32 cos_left,
    f32 sin_right,
    f32 cos_right
) {
    u32 idx;

    for (idx = 0U; idx < EGCORE_W10_ATTACH_SLOT_COUNT; idx++) {
        EgCoreW10AttachSlot *slot = &g_egcore_attach_slots[idx];
        u8 status = slot->status;
        s32 limit_ticks;
        s32 loop_count;
        EgCoreW10EntityBody *owner;
        f32 y_adjust;

        if (status < 3U || status >= 9U) {
            continue;
        }

        limit_ticks = (status == 8U) ? 0x40 : 0x30;
        slot->timer = (s16)(slot->timer + 1);
        if ((s32)slot->timer == limit_ticks) {
            slot->status = 0U;
            continue;
        }

        owner = slot->owner;
        if (owner->sub == NULL) {
            slot->status = 0U;
            continue;
        }

        y_adjust = owner->y_off_204 + owner->sub->info->y_off_128 + 64.0f;
        if (egcore_w10_project_owner_point(slot, cam_x, cam_z, sin_left, cos_left, sin_right, cos_right, y_adjust) == 0) {
            continue;
        }

        g_egcore_w10_attach_screen_pts[0].x -= 0xC0;
        g_egcore_w10_attach_screen_pts[0].z += 0x3E80;
        g_egcore_w10_attach_screen_pts[1] = g_egcore_w10_attach_screen_pts[0];

        loop_count = egcore_w10_setup_status_badge_layout(slot, limit_ticks);

        if (slot->status != 8U) {
            g_egcore_w10_attach_screen_pts[2].x = g_egcore_w10_attach_screen_pts[0].x - 0x80;
            g_egcore_w10_attach_screen_pts[2].y = g_egcore_w10_attach_screen_pts[0].y - 0x40;
            g_egcore_w10_attach_screen_pts[3].x = g_egcore_w10_attach_screen_pts[1].x + 0x100;
            g_egcore_w10_attach_screen_pts[3].y = g_egcore_w10_attach_screen_pts[1].y + 0x80;
        }

        g_egcore_w10_attach_screen_pts[2].z = g_egcore_w10_attach_screen_pts[0].z - 0x20;
        g_egcore_w10_attach_screen_pts[2].w = g_egcore_w10_attach_screen_pts[0].w;
        g_egcore_w10_attach_screen_pts[3].z = g_egcore_w10_attach_screen_pts[1].z - 0x20;
        g_egcore_w10_attach_screen_pts[3].w = g_egcore_w10_attach_screen_pts[1].w;

        if (slot->status == 5U) {
            g_egcore_w10_attach_screen_pts[3].x += 0x3C0;
        }
        if (slot->status == 6U) {
            g_egcore_w10_attach_screen_pts[3].y += 0x1E0;
        }

        g_egcore_w10_attach_rgba.w = 0x40;
        egcore_w10_emit_attach_sprite_pair(4U, 2);

        g_egcore_w10_attach_rgba.w = 0x7F;
        for (;;) {
            egcore_w10_emit_attach_sprite_pair((u32)slot->status * 2U, 0);
            loop_count--;
            if (slot->status != 5U || loop_count == -1) {
                break;
            }
            g_egcore_w10_attach_screen_pts[0].x += 0x100;
            g_egcore_w10_attach_screen_pts[1].x += 0x100;
        }
    }
}

static void egcore_w10_draw_wave_text_pass(
    f32 cam_x,
    f32 cam_z,
    f32 sin_left,
    f32 cos_left,
    f32 sin_right,
    f32 cos_right
) {
    u32 idx;

    for (idx = 0U; idx < EGCORE_W10_ATTACH_SLOT_COUNT; idx++) {
        EgCoreW10AttachSlot *slot = &g_egcore_attach_slots[idx];
        EgCoreW10EntityBody *owner;
        f32 y_adjust;
        s32 base_x;
        s32 base_y;
        s32 bars;
        s32 k;
        u16 timer_u16;

        if (slot->status < 9U) {
            continue;
        }

        slot->timer = (s16)(slot->timer + 1);
        if ((s32)slot->timer == 0x40) {
            slot->status = 0U;
            continue;
        }

        owner = slot->owner;
        y_adjust = (owner->mode_141 != 3U) ? owner->y_off_2b4 : owner->y_off_20c;
        if (egcore_w10_project_owner_point(slot, cam_x, cam_z, sin_left, cos_left, sin_right, cos_right, y_adjust) == 0) {
            continue;
        }

        base_x = g_egcore_w10_attach_screen_pts[0].x;
        base_y = g_egcore_w10_attach_screen_pts[0].y;
        g_egcore_w10_attach_screen_pts[1] = g_egcore_w10_attach_screen_pts[0];
        g_egcore_w10_attach_screen_pts[0].x = base_x - 0x320;
        g_egcore_w10_attach_screen_pts[0].z += 0x3E80;
        g_egcore_w10_attach_screen_pts[1].y = base_y + 0xA0;
        g_egcore_w10_attach_screen_pts[1].z += 0x3E80;
        g_egcore_w10_attach_screen_pts[2].y = base_y;

        timer_u16 = (u16)slot->timer;
        bars = ((s32)slot->timer >> 3) + 1;

        if (slot->status == 0x0FU) {
            g_egcore_w10_attach_screen_pts[3].y = base_y + 0x1A0;
            if (bars >= 7) {
                bars = 6;
            }
            for (k = 0; k < bars; k++) {
                s32 wave_idx;
                s32 delta_y;

                if (k == 2 || k == 0) {
                    g_egcore_w10_attach_screen_pts[1].x = g_egcore_w10_attach_screen_pts[0].x + 0x160;
                } else if (k >= 3 && k == 5) {
                    g_egcore_w10_attach_screen_pts[1].x = g_egcore_w10_attach_screen_pts[0].x + 0xA0;
                } else {
                    g_egcore_w10_attach_screen_pts[1].x = g_egcore_w10_attach_screen_pts[0].x + 0x1A0;
                }

                wave_idx = ((s32)(s16)timer_u16 - (k << 3)) - 1;
                delta_y = ((u32)wave_idx < 23U) ? egcore_w10_wave_y_delta(wave_idx) : 0;
                g_egcore_w10_attach_screen_pts[0].y = g_egcore_w10_attach_screen_pts[2].y + delta_y;
                g_egcore_w10_attach_screen_pts[1].y = g_egcore_w10_attach_screen_pts[3].y + delta_y;

                egcore_w10_emit_attach_sprite_pair(18U + ((u32)k * 2U), 0);

                switch (k) {
                    case 0:
                        g_egcore_w10_attach_screen_pts[0].x += 0x160;
                        break;
                    case 1:
                        g_egcore_w10_attach_screen_pts[0].x += 0x140;
                        break;
                    case 2:
                        g_egcore_w10_attach_screen_pts[0].x += 0x100;
                        break;
                    case 3:
                        g_egcore_w10_attach_screen_pts[0].x += 0x1A0;
                        break;
                    case 4:
                        g_egcore_w10_attach_screen_pts[0].x += 0x1E0;
                        break;
                    default:
                        break;
                }
            }
        } else {
            g_egcore_w10_attach_screen_pts[3].y = base_y + 0x1D0;
            if (bars >= 6) {
                bars = 5;
            }
            for (k = 0; k < bars; k++) {
                s32 wave_idx;
                s32 delta_y;

                g_egcore_w10_attach_screen_pts[1].x = (k == 0)
                    ? (g_egcore_w10_attach_screen_pts[0].x + 0x160)
                    : (g_egcore_w10_attach_screen_pts[0].x + 0x1A0);

                wave_idx = ((s32)(s16)timer_u16 - (k << 3)) - 1;
                delta_y = ((u32)wave_idx < 23U) ? egcore_w10_wave_y_delta(wave_idx) : 0;
                g_egcore_w10_attach_screen_pts[0].y = g_egcore_w10_attach_screen_pts[2].y + delta_y;
                g_egcore_w10_attach_screen_pts[1].y = g_egcore_w10_attach_screen_pts[3].y + delta_y;

                egcore_w10_emit_attach_sprite_pair(30U + ((u32)k * 2U), 0);

                if (k == 0) {
                    g_egcore_w10_attach_screen_pts[0].x += 0x160;
                } else if (k == 2) {
                    g_egcore_w10_attach_screen_pts[0].x += 0x180;
                } else if (k == 1 || k == 3) {
                    g_egcore_w10_attach_screen_pts[0].x += 0x140;
                }
            }
        }
    }
}

static void egcore_w10_draw_hp_gauge_pass(
    f32 cam_x,
    f32 cam_z,
    f32 sin_left,
    f32 cos_left,
    f32 sin_right,
    f32 cos_right
) {
    u32 idx;

    for (idx = 0U; idx < EGCORE_W10_ATTACH_SLOT_COUNT; idx++) {
        EgCoreW10AttachSlot *slot = &g_egcore_attach_slots[idx];
        EgCoreW10EntityBody *owner;
        s32 attach_val;
        s32 abs_val;
        s32 step;
        s32 model_cap;
        s32 target_val;
        s32 prev_val;
        s32 stat_max;

        if ((u32)(slot->status - 1U) >= 2U) {
            continue;
        }

        owner = slot->owner;
        if (egcore_w10_project_owner_point(slot, cam_x, cam_z, sin_left, cos_left, sin_right, cos_right, owner->y_off_20c) == 0) {
            continue;
        }

        attach_val = slot->attach_id;
        model_cap = g_egcore_model_specs[owner->model_id].attach_chance;
        if (attach_val > 0 && (s32)slot->slot_val_14 < model_cap) {
            continue;
        }

        abs_val = (attach_val >= 0) ? attach_val : -attach_val;
        step = abs_val >> 6;
        if (step <= 1) {
            step = 2;
        }

        if (model_cap <= 0) {
            target_val = 0;
        } else {
            target_val = ((s32)owner->stat_200 < model_cap) ? (s32)owner->stat_200 : model_cap;
        }

        Math_StepTowardS16(target_val, &slot->slot_val_14, step);
        g_egcore_w10_attach_screen_pts[1] = g_egcore_w10_attach_screen_pts[0];
        slot->screen_pos = g_egcore_w10_attach_screen_pts[1];

        if (slot->status == 2U) {
            continue;
        }

        g_egcore_w10_attach_screen_pts[0].y += 0x90;
        g_egcore_w10_attach_screen_pts[0].z += 0x7D00;
        g_egcore_w10_attach_screen_pts[1].z += 0x7D00;

        owner = slot->owner;
        model_cap = g_egcore_model_specs[owner->model_id].attach_chance;
        prev_val = (s32)slot->slot_val_14;

        if (model_cap > 0 && (s32)owner->stat_200 >= model_cap) {
            s32 cur_fill = (prev_val < model_cap) ? prev_val : model_cap;
            s32 stat_div = (s32)owner->stat_200;
            g_egcore_w10_attach_screen_pts[1].x += ((cur_fill * 0x50) / stat_div) << 4;
            egcore_w10_emit_attach_sprite_pair(2U, 0);
            g_egcore_w10_attach_screen_pts[0].x += ((model_cap * 0x50) / (s32)owner->stat_200) << 4;
        }

        model_cap = g_egcore_model_specs[owner->model_id].attach_chance;
        if (prev_val != model_cap) {
            s32 clamped_cap = (model_cap < 0) ? 0 : model_cap;
            stat_max = (s32)owner->stat_200;
            if (stat_max < clamped_cap) {
                clamped_cap = stat_max;
            }
            g_egcore_w10_attach_screen_pts[1].x = g_egcore_w10_attach_screen_pts[0].x +
                ((((model_cap - clamped_cap) * 0x50) / stat_max) << 4);
            egcore_w10_emit_attach_sprite_pair(0U, 0);
        }
    }
}

static void egcore_w10_draw_damage_digits_pass(void) {
    u32 idx;

    for (idx = 0U; idx < EGCORE_W10_ATTACH_SLOT_COUNT; idx++) {
        EgCoreW10AttachSlot *slot = &g_egcore_attach_slots[idx];
        u8 text_buf[16];
        s32 value;
        s32 x_pos;
        s32 char_idx;

        if ((u32)(slot->status - 1U) >= 2U) {
            continue;
        }

        slot->timer = (s16)(slot->timer + 1);
        if ((s32)slot->timer == 0x80) {
            slot->status = 0U;
            continue;
        }

        value = (s32)slot->attach_id;
        if (value < 0) {
            value = -value;
        }
        egcore_w10_format_s32(text_buf, g_egcore_w10_fmt_6d, value);

        x_pos = slot->screen_pos.x + 0x280;
        for (char_idx = 0; text_buf[char_idx] != 0U; char_idx++) {
            s32 phase;
            s32 bounce;
            s32 alpha;
            s32 digit;
            f32 u_base;
            f32 v_base;
            s32 y_off;
            s32 y0;
            s32 y1;
            s32 x1;
            s32 vert;

            if (text_buf[char_idx] == (u8)' ') {
                x_pos += 0x90;
                continue;
            }

            phase = (s32)slot->timer - (char_idx * 5);
            bounce = phase - 0x20;
            if (phase < 0x20) {
                alpha = phase << 2;
            } else {
                alpha = ((0x80 - phase) << 2) / 3;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x80) {
                alpha = 0x7F;
            }

            digit = (s32)text_buf[char_idx] - (s32)'0';
            u_base = (f32)((digit % 5) * 10) + 17.0f;
            v_base = (f32)((digit / 5) * 13) + 48.0f;
            y_off = ((bounce * bounce * bounce) >> 10) << 4;
            y0 = slot->screen_pos.y - y_off;
            y1 = y0 + 0xC0;
            x1 = x_pos + 0x90;

            for (vert = 0; vert < 4; vert++) {
                s32 odd_x = vert & 1;
                s32 fg_flag = vert & 2;
                f32 u_coord;
                f32 v_coord;
                u32 color;
                s32 base_vx;
                s32 base_vy;
                s32 vx;
                s32 vy;

                if (odd_x == 0) {
                    egcore_w10_emit_gif_header4(2U, 0x34000000U, 0x412U, 0U);
                    u_coord = u_base * 0.0078125f;
                    v_coord = v_base * 0.0078125f;
                } else {
                    u_coord = (u_base + 9.0f) * 0.0078125f;
                    v_coord = (v_base + 12.0f) * 0.0078125f;
                }

                if (fg_flag != 0) {
                    u32 rgb = (slot->attach_id >= 0) ? 0x009C9C9CU : 0x0020C020U;
                    color = ((u32)alpha << 24) | rgb;
                } else {
                    color = ((u32)alpha << 24) | 0x00303030U;
                }

                base_vx = (odd_x != 0) ? x1 : x_pos;
                base_vy = (odd_x != 0) ? y1 : y0;
                vx = (fg_flag != 0) ? base_vx : (base_vx + 0x10);
                vy = (fg_flag != 0) ? base_vy : (base_vy + 0x10);

                egcore_w10_emit_digit_vert(u_coord, v_coord, color, 1.0f, (s16)vx, (s16)vy, 0x001D4C00U);
            }

            x_pos = x1;
        }
    }
}

void EgCore_DrawAttachmentOverlays(s32 mode) {
    f32 pitch;
    f32 half_fov;
    f32 yaw;
    f32 cam_x;
    f32 cam_z;
    f32 sin_left;
    f32 cos_left;
    f32 sin_right;
    f32 cos_right;

    if (mode != 0 || g_egcore_overlay_locked != 0) {
        return;
    }

    func_001020E0(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    pitch = g_egfield_env_matrices.rot_x;
    if (!(0.0f <= pitch)) {
        pitch = -pitch;
    }
    half_fov = pitch + g_egcore_w10_fov_margin;
    yaw = g_egfield_env_matrices.rot_y;
    cam_x = g_egfield_env_matrices.cam_pos.x - (sinf(yaw) * 20480.0f);
    cam_z = g_egfield_env_matrices.cam_pos.z - (CRT__cosf(yaw) * 20480.0f);
    sin_left = sinf(yaw - half_fov);
    cos_left = CRT__cosf(yaw - half_fov);
    sin_right = sinf(yaw + half_fov);
    cos_right = CRT__cosf(yaw + half_fov);

    EgCore_BeginGifTexPacket(&g_egcore_w10_tex0_28e0);
    egcore_w10_draw_status_badge_pass(cam_x, cam_z, sin_left, cos_left, sin_right, cos_right);
    egcore_w10_draw_wave_text_pass(cam_x, cam_z, sin_left, cos_left, sin_right, cos_right);
    EgCore_FlushGifPacket(0x1C);

    EgCore_BeginGifTexPacket(&g_egcore_w8_tex0_28b8);
    egcore_w10_draw_hp_gauge_pass(cam_x, cam_z, sin_left, cos_left, sin_right, cos_right);
    EgCore_FlushGifPacket(0x1C);

    EgCore_BeginGifTexPacket(&g_egcore_w8_tex0_28c0);
    egcore_w10_draw_damage_digits_pass();
    EgCore_FlushGifPacket(0x10);
}

void EgCore_InitHudStripPalette(void) {
    u32 i;
    s32 triplet;

    if (g_egequip_reward_table != 0x25) {
        return;
    }

    for (i = 0U; i < EGCORE_W10_HUD_PALETTE_SIZE; i++) {
        g_egcore_w10_hud_strip_palette_src[i] = s_hud_strip_palette[i];
    }

    for (triplet = 8; triplet >= 0; triplet--) {
        s32 byte_idx;
        for (byte_idx = 2; byte_idx >= 0; byte_idx--) {
            s32 src_idx = (triplet * 3) + byte_idx;
            g_egequip_env_state[0x105 + src_idx] = g_egcore_w10_hud_strip_palette_src[src_idx];
        }
    }
}

static void egcore_w10_assign_per_unit_scratch_banks(
    const EgCoreW10DrawSlice *slice,
    u32 unit_count
) {
    EgCoreW10DrawUnit *unit = slice->pool_start;
    EgCoreW10DrawSliceEntry *entry = slice->unit_table;
    u32 spr_limit = egcore_w10_ptr_to_u32(g_egcore_gif_buffers[0]);
    u32 idx;

    for (idx = 0U; idx < unit_count; idx++) {
        u32 bank0 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_0);
        u32 bank2 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_2);
        u32 bank1 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_1);
        u32 bank3 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_3);
        u32 sz38 = (u32)unit->vert_count_38 << 4;
        u32 sz40 = (u32)unit->vert_count_40 << 4;
        u32 spr_cur = EGCORE_W10_SPR_BASE;

        entry->banks[0] = bank0;
        entry->banks[1] = bank2;
        entry->banks[2] = bank1;
        entry->banks[3] = bank3;

        if ((spr_cur + sz38) <= spr_limit) {
            entry->banks[0] = spr_cur;
            spr_cur += sz38;
            if ((spr_cur + sz38) <= spr_limit) {
                entry->banks[1] = spr_cur;
                spr_cur += sz38;
            }
        }
        if ((spr_cur + sz40) <= spr_limit) {
            entry->banks[2] = spr_cur;
            spr_cur += sz40;
        }
        if ((spr_cur + sz38) <= spr_limit) {
            entry->banks[3] = spr_cur;
        }

        unit++;
        entry++;
    }
}

static void egcore_w10_assign_packed_scratch_banks(
    const EgCoreW10DrawSlice *slice,
    u32 unit_count
) {
    EgCoreW10DrawUnit *unit = slice->pool_start;
    EgCoreW10DrawSliceEntry *entry;
    u32 spr_limit = egcore_w10_ptr_to_u32(g_egcore_gif_buffers[0]);
    u32 total_38 = 0U;
    u32 total_40 = 0U;
    u32 total_38_bytes;
    u32 total_40_bytes;
    u32 spr_cur = EGCORE_W10_SPR_BASE;
    u32 base0 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_0);
    u32 base1 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_2);
    u32 base2 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_1);
    u32 base3 = egcore_w10_ptr_to_u32(g_egboot_scratch_bank_ptr_3);
    u32 idx;

    for (idx = 0U; idx < unit_count; idx++) {
        total_38 += unit[idx].vert_count_38;
        total_40 += unit[idx].vert_count_40;
    }

    total_38_bytes = total_38 << 4;
    total_40_bytes = total_40 << 4;

    if ((spr_cur + total_38_bytes) <= spr_limit) {
        base0 = spr_cur;
        spr_cur += total_38_bytes;
    }
    entry = slice->unit_table;
    for (idx = 0U; idx < unit_count; idx++) {
        entry[idx].banks[0] = base0;
        base0 += (u32)unit[idx].vert_count_38 << 4;
    }

    if ((spr_cur + total_38_bytes) <= spr_limit) {
        base1 = spr_cur;
        spr_cur += total_38_bytes;
    }
    for (idx = 0U; idx < unit_count; idx++) {
        entry[idx].banks[1] = base1;
        base1 += (u32)unit[idx].vert_count_38 << 4;
    }

    if ((spr_cur + total_40_bytes) <= spr_limit) {
        base2 = spr_cur;
        spr_cur += total_40_bytes;
    }
    for (idx = 0U; idx < unit_count; idx++) {
        entry[idx].banks[2] = base2;
        base2 += (u32)unit[idx].vert_count_40 << 4;
    }

    if ((spr_cur + total_38_bytes) <= spr_limit) {
        base3 = spr_cur;
    }
    for (idx = 0U; idx < unit_count; idx++) {
        entry[idx].banks[3] = base3;
        base3 += (u32)unit[idx].vert_count_38 << 4;
    }
}

void EgCore_AllocDrawSliceWithScratchBanks(
    EgCoreW10DrawSlot *slot,
    const EgCoreW10DrawDesc *desc,
    s32 mode,
    s32 pass_idx
) {
    u32 slice_idx = (slot->slices[0] != NULL) ? 1U : 0U;
    u32 unit_count = desc->unit_count;
    u32 *pool_base = g_egcore_draw_pool_cursor;
    EgCoreW10DrawUnit *pool_units = egcore_w10_pool_as_units(pool_base);
    EgCoreW10DrawSliceEntry *slice_entries;
    EgCoreW10DrawSlice *slice = egcore_w10_alloc_slice_block(unit_count, &slice_entries);
    s32 mode_delta = mode - 3;
    s32 extra_idx = 0;
    u8 *sub_cursor;
    u32 unit_idx;

    slot->slices[slice_idx] = slice;
    slice->pool_start = pool_units;
    slice->unit_table = slice_entries;

    if ((u32)mode_delta < 2U) {
        f32 min_init = g_egcore_w10_bounds_min_init;
        f32 max_init = g_egcore_w10_bounds_max_init;
        slice->min_z = min_init;
        slice->max_z = max_init;
        slice->min_x = min_init;
        slice->max_x = max_init;
        slice->min_y = min_init;
        slice->max_y = max_init;
    }

    sub_cursor = egcore_w10_unit_offset_bytes(pool_units, mode_delta * (s32)(unit_count * 0x50U));

    for (unit_idx = 0U; unit_idx < unit_count; unit_idx++) {
        EgCoreW10DrawUnit *unit = &pool_units[unit_idx];
        u32 sub_count;
        u32 sub_idx;

        unit->sub_data_start = sub_cursor;
        if ((mode == 2 || mode == 9) && pass_idx == 0) {
            slot->extra_quads = egcore_w10_alloc_extra_quads();
            extra_idx = 0;
        }

        sub_count = unit->sub_count;
        for (sub_idx = 0U; sub_idx < sub_count; sub_idx++) {
            u8 *sub_entry = sub_cursor;
            EgCoreW10QuadwordWords *extra_quads = slot->extra_quads;

            sub_cursor += 0x30U;
            if (extra_quads != NULL && extra_idx < 4) {
                EgCoreW10QuadwordWords *dst = &extra_quads[extra_idx];
                dst->w0 = egcore_w10_ptr_to_u32(sub_entry + 0x30U);
                dst->w1 = egcore_w10_ptr_to_u32(sub_entry + 0x50U);
                dst->w2 = egcore_w10_ptr_to_u32(sub_entry + 0x70U);
                dst->w3 = egcore_w10_ptr_to_u32(sub_entry);
                if (extra_idx == 0) {
                    egcore_w10_copy_quad_words(&extra_quads[1], extra_quads);
                    egcore_w10_copy_quad_words(&extra_quads[2], extra_quads);
                    egcore_w10_copy_quad_words(&extra_quads[3], extra_quads);
                    sub_count = unit->sub_count;
                }
                extra_idx++;
            }

            sub_cursor += (u32)egcore_w10_sub_entry_word_count(sub_entry) << 5;
        }

        unit->vert_buf_3c = egcore_w10_bytes_as_vec4(sub_cursor);
        sub_cursor += (u32)unit->vert_count_38 << 4;
        unit->vert_buf_44 = sub_cursor;
        unit->vert_count_3a = unit->vert_count_38;
        sub_cursor += (u32)unit->vert_count_40 << 4;

        if ((u32)mode_delta < 2U && unit->vert_count_38 != 0U) {
            u32 vert_idx;
            for (vert_idx = 0U; vert_idx < unit->vert_count_38; vert_idx++) {
                const EgCoreW10Vec4 *vert = &unit->vert_buf_3c[vert_idx];
                if (vert->x < slice->min_x) {
                    slice->min_x = vert->x;
                }
                if (slice->max_x < vert->x) {
                    slice->max_x = vert->x;
                }
                if (vert->y < slice->min_y) {
                    slice->min_y = vert->y;
                }
                if (slice->max_y < vert->y) {
                    slice->max_y = vert->y;
                }
                if (vert->z < slice->min_z) {
                    slice->min_z = vert->z;
                }
                if (slice->max_z < vert->z) {
                    slice->max_z = vert->z;
                }
            }
        }
    }

    if ((slot->flags_01 & 1U) != 0U && (slot->pass_flags[pass_idx] & 0x10U) != 0U) {
        egcore_w10_assign_packed_scratch_banks(slice, unit_count);
    } else {
        egcore_w10_assign_per_unit_scratch_banks(slice, unit_count);
    }

    g_egcore_draw_pool_cursor = pool_base + desc->word_counts[pass_idx];
}
