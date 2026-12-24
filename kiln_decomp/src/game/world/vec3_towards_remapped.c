#include "common.h"
#include "world/vec3_towards_remapped.h"

void EgWorld_ApplyRemappedTables(s32 mode) {
    s32 local_a[12];
    s32 local_b[12];
    EgWorldWideWord local_c[12];
    s32 i;

    for (i = 0; i < 12; i++) {
        local_a[i] = g_egworld_src_table_a[i];
        local_b[i] = g_egworld_src_table_b[i];
        local_c[i] = g_egworld_src_table_c[i];
    }

    for (i = 0; i < 12; i++) {
        if (mode == 0) {
            u8 remap_idx = g_egworld_remap_indices_a[i];
            g_egworld_mapped_table_a[remap_idx] = local_a[i];
            g_egworld_mapped_table_b[remap_idx] = local_b[i];
            g_egworld_mapped_table_c[remap_idx] = local_c[i].low_word;
        }
        if (mode == 1) {
            u8 remap_idx = g_egcore_hud_overlay.remap_indices_b[i];
            g_egworld_mapped_table_a[remap_idx] = local_a[i];
            g_egworld_mapped_table_b[remap_idx] = local_b[i];
            g_egworld_mapped_table_c[remap_idx] = local_c[i].low_word;
        }
    }
}

void EgWorld_WrapMoverPosition(EgWorldWrappedMover *mover) {
    mover->position.x += mover->velocity.x;
    mover->position.y += mover->velocity.y;
    mover->position.z += mover->velocity.z;

    while (mover->position.x < g_egworld_bound_min_x) {
        mover->position.x += g_egworld_bound_add_x;
    }
    while (mover->position.x > g_egworld_bound_max_x) {
        mover->position.x -= g_egworld_bound_sub_x;
    }

    while (mover->position.y < g_egworld_bound_min_y) {
        mover->position.y += g_egworld_bound_add_y;
    }
    while (mover->position.y > g_egworld_bound_max_y) {
        mover->position.y -= g_egworld_bound_sub_y;
    }

    while (mover->position.z < g_egworld_bound_min_z) {
        mover->position.z += g_egworld_bound_add_z;
    }
    while (mover->position.z > g_egworld_bound_max_z) {
        mover->position.z -= g_egworld_bound_sub_z;
    }
}

s32 EgWorld_StepVec3Towards(const Vec3TowardsRemappedEgWorldVec3 *target, Vec3TowardsRemappedEgWorldVec3 *current, f32 step) {
    f32 delta_x = current->x - target->x;
    f32 delta_y = current->y - target->y;
    f32 delta_z = current->z - target->z;
    f32 dist_sq;
    f32 dist;
    f32 horiz_dist;
    f32 pitch;
    f32 yaw;
    f32 horiz_step;
    Vec3TowardsRemappedEgWorldVec3 prev;

    if ((delta_x == 0.0f) && (delta_y == 0.0f) && (delta_z == 0.0f)) {
        return -1;
    }

    dist_sq = (delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z);
    dist = sqrtf(dist_sq);
    if (dist <= step) {
        *current = *target;
        return 1;
    }

    horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    pitch = atan2f(delta_y, horiz_dist);
    yaw = atan2f(delta_x, delta_z);

    prev = *current;
    horiz_step = step * cosf(pitch);
    current->x -= horiz_step * sinf(yaw);
    current->z -= horiz_step * cosf(yaw);
    current->y -= step * sinf(pitch);

    if (prev.x < current->x) {
        if (target->x < current->x) {
            current->x = target->x;
        }
    } else if (current->x < prev.x) {
        if (current->x < target->x) {
            current->x = target->x;
        }
    }

    if (prev.y < current->y) {
        if (target->y < current->y) {
            current->y = target->y;
        }
    } else if (current->y < prev.y) {
        if (current->y < target->y) {
            current->y = target->y;
        }
    }

    if (prev.z < current->z) {
        if (target->z < current->z) {
            current->z = target->z;
        }
    } else if (current->z < prev.z) {
        if (current->z < target->z) {
            current->z = target->z;
        }
    }

    return 0;
}

s32 EgWorld_LerpStepVec3Towards(const Vec3TowardsRemappedEgWorldVec3 *target, Vec3TowardsRemappedEgWorldVec3 *current, f32 ratio, f32 min_step) {
    f32 delta_x = current->x - target->x;
    f32 delta_y = current->y - target->y;
    f32 delta_z = current->z - target->z;
    f32 dist_sq;
    f32 dist;
    f32 step;
    f32 horiz_dist;
    f32 pitch;
    f32 yaw;
    f32 horiz_step;
    Vec3TowardsRemappedEgWorldVec3 prev;

    if ((delta_x == 0.0f) && (delta_y == 0.0f) && (delta_z == 0.0f)) {
        return -1;
    }

    dist_sq = (delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z);
    dist = sqrtf(dist_sq);
    if (dist <= min_step) {
        *current = *target;
        return 1;
    }

    step = dist * ratio;
    if (step < min_step) {
        step = min_step;
    }

    horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    pitch = atan2f(delta_y, horiz_dist);
    yaw = atan2f(delta_x, delta_z);

    prev = *current;
    horiz_step = step * cosf(pitch);
    current->x -= horiz_step * sinf(yaw);
    current->z -= horiz_step * cosf(yaw);
    current->y -= step * sinf(pitch);

    if (prev.x < current->x) {
        if (target->x < current->x) {
            current->x = target->x;
        }
    } else if (current->x < prev.x) {
        if (current->x < target->x) {
            current->x = target->x;
        }
    }

    if (prev.y < current->y) {
        if (target->y < current->y) {
            current->y = target->y;
        }
    } else if (current->y < prev.y) {
        if (current->y < target->y) {
            current->y = target->y;
        }
    }

    if (prev.z < current->z) {
        if (target->z < current->z) {
            current->z = target->z;
        }
    } else if (current->z < prev.z) {
        if (current->z < target->z) {
            current->z = target->z;
        }
    }

    return 0;
}

s32 EgWorld_StepMemCardLoad(EgWorldMemCardTask *task, u8 slot_index, u8 port_index) {
    char drive_prefix[4];
    s32 status;
    s32 sync_result;

    drive_prefix[0] = (char)g_egworld_mc_drive_char;
    drive_prefix[1] = '\0';
    drive_prefix[2] = '\0';
    drive_prefix[3] = '\0';

    switch (task->state) {
        case 0:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            task->state = 1;
            task->retry_count = 0;
            return 0;

        case 1:
            drive_prefix[0] = (char)((g_egworld_mc_port_info[port_index].slot_info >> 4) + 'A');
            sprintf(g_egworld_mc_path_buf, g_egworld_mc_format, g_egworld_mc_product, drive_prefix, g_egworld_mc_product, drive_prefix);
            task->retry_count = 0;
            task->state = 2;
            return 0;

        case 2:
            if (EgUtil_McQueueCmd6((s32)slot_index, 0, g_egworld_mc_path_buf, g_egworld_save_buffer, 0x2448) != 0) {
                task->retry_count++;
                if (task->retry_count == 5) {
                    return 100;
                }
                return 0;
            }
            task->retry_count = 0;
            task->state = 3;
            return 0;

        case 3:
            status = EgUtil_StepMemoryCard();
            if (status > 0) {
                return 0;
            }
            sync_result = EgUtil_GetCardErrorCode();
            if (status < 0) {
                return 0;
            }
            EgWorld_ApplyLoadedSaveState(g_egworld_save_buffer);
            task->loaded_flag = 1;
            return sync_result;

        default:
            return 0;
    }
}

void EgWorld_FlushFadeOutChannels(void) {
    s32 busy;
    s32 i;

    do {
        busy = 0;
        for (i = 0; i < 64; i++) {
            EgWorldChannelSlot *slot = &g_egworld_channel_slots[i];

            if (slot->handle == 0U) {
                continue;
            }
            if ((slot->flags & 0x4U) != 0U) {
                continue;
            }

            if ((slot->flags & 0x2U) != 0U) {
                s8 next_vol = (s8)(slot->reserved_28[6] - 2);

                busy |= 1;
                slot->reserved_28[6] = (u8)next_vol;
                if (next_vol < 0) {
                    slot->reserved_28[6] = 0;
                    slot->handle = 0U;
                    slot->flags = 0U;
                    slot->reserved_28[7] = 0;
                }
                EgUtil_SendVoiceCmd(0, i, (s8)slot->reserved_28[6]);
            } else {
                s16 timer = (s16)((u16)slot->reserved_28[2] | ((u16)slot->reserved_28[3] << 8));

                if (timer > 0) {
                    u16 next_timer = (u16)timer - 1U;

                    busy |= 1;
                    slot->reserved_28[2] = (u8)(next_timer & 0xFFU);
                    slot->reserved_28[3] = (u8)((next_timer >> 8) & 0xFFU);
                }
            }
        }
        EgUtil_FlushSoundCmdBuffer();
        SCE__VSync();
    } while (busy != 0);
}

s32 EgWorld_ReleaseSoundBank(s32 slot_index) {
    s32 i;
    s32 j;
    s32 k;

    if (slot_index == -1) {
        for (i = 0; i < 16; i++) {
            EgWorldSoundBank *bank = &g_egworld_sound_banks[i];

            if (bank->bank_id_b >= 0) {
                EgUtil_FreeAuxSoundSlot(bank->bank_id_b);
                for (j = i + 1; j < 16; j++) {
                    if (g_egworld_sound_banks[j].bank_id_b == bank->bank_id_b) {
                        g_egworld_sound_banks[j].bank_id_b = -1;
                    }
                }
            }

            if (bank->bank_id_a >= 0) {
                EgUtil_SendSoundRpcCmd(1, 0x1030, i);
                EgUtil_FreeSoundSlot(bank->bank_id_a);
                for (j = i + 1; j < 16; j++) {
                    EgWorldSoundBank *other = &g_egworld_sound_banks[j];

                    if (other->bank_id_a == bank->bank_id_a) {
                        EgUtil_SendSoundRpcCmd(1, 0x1030, j);
                        other->bank_id_a = -1;
                        other->entry_count = -1;
                        other->sub_entries = NULL;
                        other->fade_state_0c = -1;
                        other->slot_occupied_0f = 0;
                        other->bank_volume_0e = 0x7F;
                    }
                }

                for (k = 0; k < bank->entry_count; k++) {
                    SCE__internal_sub_001D9C50(bank->sub_entries[k].handle);
                }
                SCE__internal_sub_001D9C50(bank->sub_entries);
            }

            bank->bank_id_a = -1;
            bank->bank_volume_0e = 0x7F;
            bank->entry_count = -1;
            bank->sub_entries = NULL;
            bank->slot_occupied_0f = 0;
            bank->fade_state_0c = -1;
            bank->bank_id_b = -1;
        }
        return 0;
    }

    if ((u32)slot_index >= 16U) {
        return -1;
    }

    {
        EgWorldSoundBank *bank = &g_egworld_sound_banks[slot_index];
        s32 found_shared = 0;

        if (bank->bank_id_b >= 0) {
            EgUtil_FreeAuxSoundSlot(bank->bank_id_b);
        }

        for (i = 0; i < 16; i++) {
            if ((i != slot_index) && (g_egworld_sound_banks[i].bank_id_a == bank->bank_id_a)) {
                found_shared = 1;
                break;
            }
        }

        if (found_shared == 0) {
            EgUtil_SendSoundRpcCmd(1, 0x1030, 16);
            EgUtil_FreeSoundSlot(bank->bank_id_a);
            for (k = 0; k < bank->entry_count; k++) {
                SCE__internal_sub_001D9C50(bank->sub_entries[k].handle);
            }
            SCE__internal_sub_001D9C50(bank->sub_entries);
        }

        bank->bank_volume_0e = 0x7F;
        bank->bank_id_a = -1;
        bank->sub_entries = NULL;
        bank->slot_occupied_0f = 0;
        bank->fade_state_0c = -1;
        bank->bank_id_b = -1;
    }

    return 0;
}
