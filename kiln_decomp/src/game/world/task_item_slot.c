#include "common.h"
#include "world/task_item_slot.h"

void EgWorld_RunSelectMenuLoop(s32 mode) {
    s32 i;
    u32 saved_cursor;
    u32 aligned_cursor;
    EgWorldW7GridMenuWidget *widget;

    g_eganim_list_entry_count = 0U;
    saved_cursor = g_egcore_draw_pool_cursor;
    for (i = 0; i < g_eganim_texture_bank->entry_count; i++) {
        if (g_eganim_slot_list[i] != NULL) {
            if (EgWorld_GetSlotFlagBit(i) == 1) {
                u8 count = g_eganim_list_entry_count;
                g_eganim_list_entry_count = (u8)(count + 1U);
                g_eganim_icon_lookup[count] = (u8)i;
            }
        }
    }

    aligned_cursor = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
    g_egcore_draw_pool_cursor = aligned_cursor;
    g_egcore_draw_pool_cursor = (u32)EgWorld_InitRecordPool(eg_w7_record_pool_from_addr(aligned_cursor));
    widget = eg_w7_as_grid_menu_widget(EgAnim_CreateGridMenuWidget(mode));
    FlushCache(0);

    do {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgWorld_PollPadInputsAndSyncSlots();
        EgWorld_AdjustFadeBanks();
        EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
        EgBoot_SetGsClamp(8, 1, 1, 0, 0, 0, 0);
        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
        if (mode == 0) {
            EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
        }
        EgWorld_UpdateSoundChannels();
        EgWorld_ProcessRecordPoolTasks();
        g_egequip_default_state_id += 1U;
        sceGsSyncPath(0, 0);
        FlushCache(0);
    } while (widget->exit_flag != 1);

    if (widget != NULL) {
        widget->header.active_flag = 1;
    }
    g_egcore_draw_pool_cursor = saved_cursor;

    if (mode == 0) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[0], 0x2740, 0, 0, 0x400, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[1], 0x2940, 0, 0, 0x400, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[2], 0x2B40, 0, 0, 0x400, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x2D40, 0, 0, 0x100, 0x20, 0);
    }
}

void EgWorld_UpdateItemSlotGridTask(EgWorldW7ItemGridTask *task) {
    EgWorldW7ItemGridBody *body = &task->body;
    s8 state = body->state;
    s32 selected = body->selected_slot;
    s32 i;

    if (state == 3) {
        EgWorldW7DetailPanel *panel = body->detail_panel;
        if (panel != NULL) {
            if (panel->ready_flag == 0) {
                return;
            }
            if (body->slots[0]->icon_widget->anim_state == 3) {
                for (i = 0; i < 15; i++) {
                    EgWorldW7GridSlot *slot = body->slots[i];
                    if (slot != NULL) {
                        slot->icon_widget->header.visible_flag = 1;
                        TaskNode_ResetTransform(slot->icon_widget);
                    }
                }
                return;
            }
            if (body->slots[0]->icon_widget->anim_state == 1) {
                for (i = 0; i < 15; i++) {
                    EgWorldW7GridSlot *slot = body->slots[i];
                    if (slot != NULL && slot->sub_14 != NULL) {
                        slot->sub_14->visible_flag = 1;
                    }
                }
                body->bg_box->header.visible_flag = 1;
                if (body->detail_panel != NULL) {
                    body->detail_panel->header.active_flag = 1;
                }
                body->state = 0;
                body->detail_panel = NULL;
            }
            return;
        }

        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL && slot->icon_widget->anim_state == 2) {
                return;
            }
        }
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                slot->icon_widget->header.visible_flag = 0;
            }
        }
        body->bg_box->header.visible_flag = 0;
        body->up_arrow->header.visible_flag = 0;
        body->down_arrow->header.visible_flag = 0;
        body->detail_panel = eg_w7_as_detail_panel(
            EgAnim_CreateDetailPanel(0, g_eganim_icon_lookup[body->slots[body->selected_slot]->item_index]));
        return;
    }

    if (state == 1) {
        s32 slot_y = body->slots[1]->pos_y;
        s32 target_y = body->base_y + body->row_height;
        if (slot_y < target_y) {
            s32 delta = (target_y < slot_y + 0x14) ? (target_y - slot_y) : 0x14;
            for (i = 5; i < 15; i++) {
                body->slots[i]->pos_y += delta;
            }
            return;
        } else {
            s32 old_sel = selected + 5;
            s32 cur_x = body->base_x;
            for (i = 0; i < 5; i++) {
                body->slots[i] = eg_w7_as_grid_slot(
                    EgAnim_CreateDetailSpriteWidget(body->scroll_offset + i, cur_x, body->base_y, 0, 0, body->param_68));
                cur_x += body->step_x;
            }
            GifDma_SendDefaultChain();
            body->slots[old_sel]->selected_flag = 0;
            body->slots[body->selected_slot]->selected_flag = 1;
            body->state = 0;
            return;
        }
    }

    if (state == 2) {
        s32 slot_y = body->slots[0]->pos_y;
        s32 target_y = body->base_y;
        if (target_y < slot_y) {
            s32 delta = (slot_y - 0x14 < target_y) ? (target_y - slot_y) : -0x14;
            for (i = 0; i < 10; i++) {
                body->slots[i]->pos_y += delta;
            }
            return;
        } else {
            s32 old_sel = selected - 5;
            s32 row_y = body->base_y + (body->row_height << 1);
            s32 cur_x = body->base_x;
            s32 entry_idx = body->scroll_offset + 10;
            s32 rem;
            for (i = 0; i < 5; i++) {
                if (entry_idx < (s32)g_eganim_list_entry_count) {
                    body->slots[10 + i] = eg_w7_as_grid_slot(
                        EgAnim_CreateDetailSpriteWidget(entry_idx, cur_x, row_y, 0, 0, body->param_68));
                } else {
                    body->slots[10 + i] = NULL;
                }
                cur_x += body->step_x;
                entry_idx++;
            }
            GifDma_SendDefaultChain();
            rem = (s32)g_eganim_list_entry_count - (body->scroll_offset + old_sel + 1);
            if (rem < 5) {
                body->selected_slot += rem;
            }
            body->slots[old_sel]->selected_flag = 0;
            body->slots[body->selected_slot]->selected_flag = 1;
            body->state = 0;
            return;
        }
    }

    body->up_arrow->header.visible_flag = (body->scroll_offset > 0) ? 1 : 0;
    body->down_arrow->header.visible_flag = (body->scroll_offset + 15 < (s32)g_eganim_list_entry_count) ? 1 : 0;

    if (g_egcombat_color_slots[7] == 1U) {
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                if (slot->sub_14 != NULL) {
                    slot->sub_14->visible_flag = 0;
                }
                slot->sub_18->visible_flag = 0;
                slot->sub_1c->visible_flag = 0;
                EgWorld_StartFadeOut(slot->icon_widget);
            }
        }
        body->bg_box->header.visible_flag = 1;
        body->bg_box = NULL;
        body->up_arrow->active_sub_flag = 1;
        body->down_arrow->active_sub_flag = 1;
        eg_w7_set_task_callback(&task->header, EgWorld_FinishGroupWait6D);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        return;
    }

    if (g_egcombat_color_slots[5] == 1U) {
        u8 icon_id = g_eganim_icon_lookup[body->slots[body->selected_slot]->item_index];
        if (GlobalFlag_TestBitMask(icon_id) == 0U) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                if (slot->sub_14 != NULL) {
                    slot->sub_14->visible_flag = 0;
                }
                slot->selected_flag = 0;
                EgWorld_StartFadeOut(slot->icon_widget);
            }
        }
        body->state = 3;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, -1);
        return;
    }

    if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[3])) {
        s32 next_col = (selected + 1) % 5;
        if (next_col == 0 || body->scroll_offset + selected + 1 >= (s32)g_eganim_list_entry_count) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        body->selected_slot += 1;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[2])) {
        if ((selected % 5) == 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        body->selected_slot -= 1;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[1])) {
        s32 count = (s32)g_eganim_list_entry_count;
        s32 rem = count - (body->scroll_offset + selected + 1);
        s32 step;
        if (rem <= 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        step = (rem < 6) ? rem : 5;
        if (selected >= 10) {
            if (body->scroll_offset + selected + rem > count - 1) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
                return;
            }
            if (selected + step >= 15) {
                for (i = 0; i < 5; i++) {
                    body->slots[i]->fade_dir = 1;
                }
                for (i = 0; i < 10; i++) {
                    body->slots[i] = body->slots[i + 5];
                }
                body->scroll_offset += 5;
                body->state = 2;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
                return;
            }
            body->selected_slot += step;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            if (selected + step < 15) {
                body->selected_slot += step;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
            } else {
                for (i = 0; i < 5; i++) {
                    body->slots[i]->fade_dir = 1;
                }
                for (i = 0; i < 10; i++) {
                    body->slots[i] = body->slots[i + 5];
                }
                body->scroll_offset += 5;
                body->state = 2;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
                return;
            }
        }
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[0])) {
        if (body->scroll_offset + selected - 5 < 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
        } else if (selected - 5 >= 0) {
            body->selected_slot -= 5;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            for (i = 10; i < 15; i++) {
                if (body->slots[i] != NULL) {
                    body->slots[i]->fade_dir = 1;
                }
            }
            for (i = 9; i >= 0; i--) {
                body->slots[i + 5] = body->slots[i];
            }
            body->scroll_offset -= 5;
            body->state = 1;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
            return;
        }
    }

    body->slots[selected]->selected_flag = 0;
    body->slots[body->selected_slot]->selected_flag = 1;
}

void EgWorld_UpdateEquipSlotGridTask(EgWorldW7EquipGridTask *task) {
    EgWorldW7EquipGridBody *body = &task->body;
    s32 selected = body->selected_slot;
    s8 state = body->state;
    EgWorldW7EquipCatEntry *cat_entry = &g_egworld_w7_equip_cat_table[body->category_a][body->category_b];
    s32 i;

    if (state == 4) {
        EgWorldW7DetailPanel *panel = body->detail_panel;
        if (panel != NULL) {
            if (panel->equip_ready_flag == 0) {
                return;
            }
            if (body->slots[0]->icon_widget->anim_state == 3) {
                for (i = 0; i < 15; i++) {
                    EgWorldW7GridSlot *slot = body->slots[i];
                    if (slot != NULL) {
                        slot->icon_widget->header.visible_flag = 1;
                        TaskNode_ResetTransform(slot->icon_widget);
                    }
                }
                return;
            }
            if (body->slots[0]->icon_widget->anim_state == 1) {
                for (i = 0; i < 15; i++) {
                    EgWorldW7GridSlot *slot = body->slots[i];
                    if (slot != NULL && slot->sub_14 != NULL) {
                        slot->sub_14->visible_flag = 1;
                    }
                }
                body->bg_box->header.visible_flag = 1;
                if (body->detail_panel != NULL) {
                    body->detail_panel->header.active_flag = 1;
                }
                body->state = 1;
                body->detail_panel = NULL;
            }
            return;
        }

        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL && slot->icon_widget->anim_state == 2) {
                return;
            }
        }
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                slot->icon_widget->header.visible_flag = 0;
            }
        }
        body->bg_box->header.visible_flag = 0;
        body->up_arrow->header.visible_flag = 0;
        body->down_arrow->header.visible_flag = 0;
        body->detail_panel = eg_w7_as_detail_panel(EgWorld_CreateItemPreviewTask(
            body->category_a, body->category_b, body->slots[body->selected_slot]->item_index));
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, -1);
        return;
    }

    if (state == 2) {
        s32 slot_y = body->slots[1]->pos_y;
        s32 target_y = body->base_y + body->row_height;
        if (slot_y < target_y) {
            s32 delta = (target_y < slot_y + 0x14) ? (target_y - slot_y) : 0x14;
            for (i = 5; i < 15; i++) {
                body->slots[i]->pos_y += delta;
            }
            return;
        } else {
            s32 old_sel = selected + 5;
            s32 cur_x = body->base_x;
            for (i = 0; i < 5; i++) {
                body->slots[i] = eg_w7_as_grid_slot(EgWorld_CreateGridSlotTask(
                    body->category_a, body->category_b, body->scroll_offset + i, cur_x, body->base_y, 0, 0, body->param_70));
                cur_x += body->step_x;
            }
            GifDma_SendDefaultChain();
            body->slots[old_sel]->selected_flag = 0;
            body->slots[body->selected_slot]->selected_flag = 1;
            body->state = 1;
            return;
        }
    }

    if (state == 3) {
        s32 slot_y = body->slots[0]->pos_y;
        s32 target_y = body->base_y;
        if (target_y < slot_y) {
            s32 delta = (slot_y - 0x14 < target_y) ? (target_y - slot_y) : -0x14;
            for (i = 0; i < 10; i++) {
                body->slots[i]->pos_y += delta;
            }
            return;
        } else {
            s32 old_sel = selected - 5;
            s32 row_y = body->base_y + (body->row_height << 1);
            s32 cur_x = body->base_x;
            s32 entry_idx = body->scroll_offset + 10;
            s32 rem;
            for (i = 0; i < 5; i++) {
                if (entry_idx < cat_entry->item_count) {
                    body->slots[10 + i] = eg_w7_as_grid_slot(EgWorld_CreateGridSlotTask(
                        body->category_a, body->category_b, entry_idx, cur_x, row_y, 0, 0, body->param_70));
                } else {
                    body->slots[10 + i] = NULL;
                }
                cur_x += body->step_x;
                entry_idx++;
            }
            GifDma_SendDefaultChain();
            rem = cat_entry->item_count - (body->scroll_offset + old_sel + 1);
            if (rem < 5) {
                body->selected_slot += rem;
            }
            body->slots[old_sel]->selected_flag = 0;
            body->slots[body->selected_slot]->selected_flag = 1;
            body->state = 1;
            return;
        }
    }

    body->up_arrow->header.visible_flag = (body->scroll_offset > 0) ? 1 : 0;
    body->down_arrow->header.visible_flag = (body->scroll_offset + 15 < cat_entry->item_count) ? 1 : 0;

    if (g_egcombat_color_slots[7] == 1U) {
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                if (slot->sub_14 != NULL) {
                    slot->sub_14->visible_flag = 0;
                }
                slot->sub_18->visible_flag = 0;
                slot->sub_1c->visible_flag = 0;
                EgWorld_StartFadeOut(slot->icon_widget);
            }
        }
        body->bg_box->active_sub_flag = 1;
        body->up_arrow->active_sub_flag = 1;
        body->down_arrow->active_sub_flag = 1;
        body->state = 5;
        eg_w7_set_task_callback(&task->header, EgWorld_FinishGroupWait75);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        return;
    }

    if (g_egcombat_color_slots[5] == 1U) {
        if (body->slots[selected]->item_index < 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        for (i = 0; i < 15; i++) {
            EgWorldW7GridSlot *slot = body->slots[i];
            if (slot != NULL) {
                if (slot->sub_14 != NULL) {
                    slot->sub_14->visible_flag = 0;
                }
                slot->selected_flag = 0;
                EgWorld_StartFadeOut(slot->icon_widget);
            }
        }
        body->bg_box->header.visible_flag = 0;
        body->state = 4;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, -1);
        return;
    }

    if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[3])) {
        if (((selected + 1) % 5) == 0 || body->scroll_offset + selected + 1 >= cat_entry->item_count) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
        } else {
            body->selected_slot += 1;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        }
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[2])) {
        if ((selected % 5) == 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
        } else {
            body->selected_slot -= 1;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        }
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[1])) {
        s32 count = cat_entry->item_count;
        s32 rem = count - (body->scroll_offset + selected + 1);
        s32 step;
        if (rem <= 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }
        step = (rem < 6) ? rem : 5;
        if (selected >= 10) {
            if (body->scroll_offset + selected + rem > count - 1) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
                return;
            }
            if (selected + step >= 15) {
                for (i = 0; i < 5; i++) {
                    body->slots[i]->fade_dir = 1;
                }
                for (i = 0; i < 10; i++) {
                    body->slots[i] = body->slots[i + 5];
                }
                body->scroll_offset += 5;
                body->state = 3;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
                return;
            }
            body->selected_slot += step;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            if (selected + step < 15) {
                body->selected_slot += step;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
            } else {
                for (i = 0; i < 5; i++) {
                    body->slots[i]->fade_dir = 1;
                }
                for (i = 0; i < 10; i++) {
                    body->slots[i] = body->slots[i + 5];
                }
                body->scroll_offset += 5;
                body->state = 3;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
                return;
            }
        }
    } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[0])) {
        if (body->scroll_offset + selected - 5 < 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
        } else if (selected - 5 >= 0) {
            body->selected_slot -= 5;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            for (i = 10; i < 15; i++) {
                if (body->slots[i] != NULL) {
                    body->slots[i]->fade_dir = 1;
                }
            }
            for (i = 9; i >= 0; i--) {
                body->slots[i + 5] = body->slots[i];
            }
            body->scroll_offset -= 5;
            body->state = 2;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
            return;
        }
    }

    if (cat_entry->item_count > 0) {
        body->slots[selected]->selected_flag = 0;
        body->slots[body->selected_slot]->selected_flag = 1;
    }
}

void EgWorld_InitItemDetailPreview(EgWorldW7DetailPreviewTask *task) {
    EgWorldW7DetailPreviewBody *body = &task->body;
    EgWorldW7DetailParentTask *parent = body->parent_task;
    EgWorldW7DetailParentBox *parent_box = parent->box;
    EgWorldW7DetailUvTable local_uv;
    u16 stat_base[5];
    u16 attr_a[7];
    u16 attr_b[7];
    EgWorldW7Quad16 quad_rect;
    EgWorldW7Vec3 pos_a;
    EgWorldW7Vec3 pos_b;
    u64 header_desc_a = 0x8007FCA5DD40BB00ULL;
    u64 header_desc_b = 0x8007F086213120C0ULL;
    EgWorldW7Mesh32 mesh_desc;
    EgWorldW7InventoryBlock *inv;
    EgWorldW7MeshNode *mesh_node;
    s32 skill_count = 0;
    s32 i;
    s32 y_offset;

    memcpy(&local_uv, g_egworld_w7_detail_uv_table, sizeof(local_uv));
    memset(&pos_a, 0, sizeof(pos_a));
    pos_b = g_egworld_w7_detail_rot_vec;
    pos_a.w = 1.0f;

    if (parent_box->ready_flag == 0) {
        return;
    }
    if (body->parent_task->box->ready_flag == 0) {
        return;
    }

    inv = eg_w7_get_inventory_block(body->category_a, body->category_b, body->item_index);
    if (EgStage_StepEquipPreviewLoad(0) != 1) {
        return;
    }

    if ((u32)(body->category_b - 1) < 3U) {
        s32 render_slot = EgScript_GetGroupSlotByte04(body->category_a, body->category_b, body->item_index);
        EgScript_SelectRenderSlot((render_slot > -1) ? render_slot : 0);
    }

    memcpy(g_egworld_w7_mesh_ctx.vif_dst, g_egboot_vif_init_block_a, 0x40U);
    memcpy(g_egworld_w7_mesh_ctx.vif_dst + 0x40, g_egboot_vif_init_block_b, 0x40U);

    mesh_node = g_egworld_w7_mesh_ctx.mesh_holder->node;
    mesh_desc.values[0] = mesh_node->params[0];
    mesh_desc.values[4] = mesh_node->params[1];
    mesh_desc.values[1] = mesh_node->params[2];
    mesh_desc.values[5] = mesh_node->params[3];
    mesh_desc.values[2] = mesh_node->params[4];
    mesh_desc.values[6] = mesh_node->params[5];

    quad_rect.words[0] = parent_box->pos_x + (parent_box->width >> 1) - 0x50;
    quad_rect.words[1] = parent_box->pos_y + 8;
    quad_rect.words[2] = 0xA0;
    quad_rect.words[3] = 0xA0;

    parent->quad_task = EgWorld_CreateParticleQuadTask(4, &quad_rect, &mesh_desc, &pos_a, &pos_b, 0.0f);
    body->desc_box = EgWorld_CreateMenuBoxTask(
        parent_box->pos_x + 5,
        parent_box->pos_y + 4,
        inv->desc_text_id,
        0x7F,
        parent_box->ready_flag + 1,
        0x40,
        0);

    body->name_box = EgWorld_CreateMenuBoxTask(
        parent_box->pos_x,
        parent_box->pos_y + 0xA0,
        eg_w7_get_equip_text_id(g_egworld_w7_equip_text_bank, body->category_a, body->category_b, body->item_index),
        0x7F,
        parent_box->ready_flag + 1,
        0x40,
        0);

    for (i = 0; i < 3; i++) {
        u8 skill_id = inv->skill_ids[i];
        if (skill_id != 0xFFU) {
            if (body->skill_header_box == NULL) {
                body->skill_header_box = EgWorld_CreateMenuBoxTask(
                    parent_box->pos_x,
                    parent_box->pos_y + 0xA0 + 0x36,
                    eg_w7_ptr_as_s32(g_egworld_w7_detail_box_presets),
                    0x7F,
                    parent_box->ready_flag + 1,
                    0x40,
                    0);
            }
            body->skill_boxes[skill_count] = EgWorld_CreateMenuBoxTask(
                parent_box->pos_x,
                parent_box->pos_y + 0xA0 + (skill_count * 0x14) + 0x48,
                eg_w7_get_skill_desc_id(body->category_a, (s32)skill_id),
                0x7F,
                parent_box->ready_flag + 1,
                0x40,
                0);
            skill_count++;
        }
    }

    if (body->category_b != 4) {
        body->cat_box = EgWorld_CreateMenuBoxTask(
            parent_box->pos_x + 0xC,
            parent_box->pos_y + 4,
            eg_w7_ptr_as_s32(&g_egworld_w7_detail_box_presets[inv->item_category_byte]),
            0x7F,
            parent_box->ready_flag + 1,
            0x40,
            0);
    }

    for (i = 0; i < 5; i++) {
        stat_base[i] = inv->stat_base[i];
    }
    for (i = 0; i < 7; i++) {
        attr_a[i] = 0U;
        attr_b[i] = 0U;
    }

    if (body->category_b == 0) {
        u16 flags = inv->attr_flags_and_b[0];
        if ((flags & 0x4000U) != 0U) { attr_a[0] = inv->attr_a; }
        if ((flags & 0x2000U) != 0U) { attr_a[1] = inv->attr_a; }
        if ((flags & 0x1000U) != 0U) { attr_a[2] = inv->attr_a; }
        if ((flags & 0x0800U) != 0U) { attr_a[3] = inv->attr_b; }
        if ((flags & 0x0400U) != 0U) { attr_a[4] = inv->attr_b; }
        if ((flags & 0x0200U) != 0U) { attr_a[5] = inv->attr_b; }
        if ((flags & 0x0100U) != 0U) { attr_a[6] = inv->attr_b; }
    } else if ((u32)(body->category_b - 1) < 3U) {
        for (i = 0; i < 7; i++) {
            attr_b[i] = inv->attr_flags_and_b[i];
        }
    } else if (body->category_b == 4) {
        attr_a[0] = inv->attr_a;
        attr_a[1] = inv->attr_a;
        attr_a[2] = inv->attr_a;
        attr_a[3] = inv->attr_b;
        attr_a[4] = inv->attr_b;
        attr_a[5] = inv->attr_b;
        attr_a[6] = inv->attr_b;
        for (i = 0; i < 7; i++) {
            attr_b[i] = inv->attr_flags_and_b[i];
        }
    }

    for (i = 0; i < 3; i++) {
        if (attr_a[i] != 0U) {
            attr_a[i] = (u16)(attr_a[i] + ((u32)stat_base[0] / 5U) + ((u32)stat_base[1] >> 3));
        }
        attr_b[i] = (u16)(attr_b[i] + ((u32)stat_base[0] >> 2) + ((u32)stat_base[1] >> 3));
    }
    for (i = 0; i < 4; i++) {
        if (attr_a[3 + i] != 0U) {
            attr_a[3 + i] = (u16)(attr_a[3 + i] + ((u32)stat_base[2] >> 1));
        }
        attr_b[3 + i] = (u16)(attr_b[3 + i] + ((u32)stat_base[3] >> 2) + ((u32)stat_base[2] >> 3));
    }

    y_offset = 0x20;
    for (i = 0; i < 5; i++) {
        body->stat_icons[i] = EgWorld_CreateMenuSpriteTask(
            &header_desc_a,
            local_uv.rows[i].values,
            (parent_box->pos_x + 0x10) << 4,
            (parent_box->pos_y + y_offset) << 4,
            0x7F,
            0x00808080U,
            (u32)(parent_box->ready_flag + 1));
        body->stat_values[i] = EgWorld_CreateStatBarTask(
            0,
            parent_box->pos_x + 0x3C,
            parent_box->pos_y + y_offset + 6,
            0xB4,
            (s32)stat_base[i],
            0x96,
            0,
            1,
            1,
            parent_box->ready_flag + 1);
        y_offset += 0x13;
    }

    body->header_icon_a = EgWorld_CreateMenuSpriteTask(
        &header_desc_a,
        local_uv.rows[5].values,
        (parent_box->pos_x + 0x0C) << 4,
        (parent_box->pos_y + 0x88) << 4,
        0x7F,
        0x00808080U,
        (u32)(parent_box->ready_flag + 1));

    body->header_icon_b = EgWorld_CreateMenuSpriteTask(
        &header_desc_a,
        local_uv.rows[6].values,
        (parent_box->pos_x + 0xD0) << 4,
        (parent_box->pos_y + 0x88) << 4,
        0x7F,
        0x00808080U,
        (u32)(parent_box->ready_flag + 1));

    for (i = 0; i < 7; i++) {
        s32 row_y_a = (i * 0x13) + 0x9C;
        s32 row_y_b = (i * 0x13) + 0xA2;
        body->attr_icons[i] = EgWorld_CreateMenuSpriteTask(
            &header_desc_b,
            local_uv.rows[7 + i].values,
            (parent_box->pos_x + 0x76) << 4,
            (parent_box->pos_y + row_y_a) << 4,
            0x7F,
            0x00808080U,
            (u32)(parent_box->ready_flag + 1));
        body->attr_values_a[i] = EgWorld_CreateStatBarTask(
            0,
            parent_box->pos_x + 0x0A,
            parent_box->pos_y + row_y_b,
            0x64,
            (s32)attr_a[i],
            0x96,
            0,
            0,
            2,
            parent_box->ready_flag + 1);
        body->attr_values_b[i] = EgWorld_CreateStatBarTask(
            0,
            parent_box->pos_x + 0x90,
            parent_box->pos_y + row_y_b,
            0x64,
            (s32)attr_b[i],
            0x96,
            0,
            1,
            2,
            parent_box->ready_flag + 1);
    }

    body->arrow_pair = EgWorld_CreateMenuArrowPairTask(1, 1);
    eg_w7_set_task_callback(&task->header, EgWorld_UpdatePanelPairCleanup);
}

void EgWorld_UpdateConfirmDialogTask(EgWorldW7ConfirmTask *task) {
    EgWorldW7ConfirmBody *body = &task->body;
    s8 state;

    if (body->init_flag != 0) {
        if (body->parent_task != NULL) {
            body->parent_task->header.active_flag = 1;
        }
        if (body->yes_box != NULL) {
            body->yes_box->header.active_flag = 1;
        }
        if (body->no_box != NULL) {
            body->no_box->header.active_flag = 1;
        }
        body->yes_text->active_sub_flag = 1;
        body->no_text->active_sub_flag = 1;
        body->prompt_box->active_sub_flag = 1;
        body->arrow_pair->active_sub_flag = 1;
        if (task != NULL) {
            task->header.active_flag = 1;
        }
    }

    state = body->state;
    if (state == 0) {
        EgWorldW7ConfirmParentTask *parent = body->parent_task;
        EgWorldW7ConfirmTextTask *selected_text;
        if (parent->anim_state == 0) {
            return;
        }
        if (body->yes_box == NULL) {
            s32 base_x = parent->pos_x;
            s32 base_y = parent->pos_y;
            body->yes_box = eg_w7_as_confirm_box(EgWorld_CreateMenuBoxTask(
                base_x + 0x2D,
                base_y + 0x14,
                eg_w7_ptr_as_s32(&g_egworld_w7_confirm_label_presets[0]),
                0x7F,
                0x00F43400,
                0x40,
                1));
            body->no_box = eg_w7_as_confirm_box(EgWorld_CreateMenuBoxTask(
                base_x + 0x2D,
                base_y + 0x3C,
                eg_w7_ptr_as_s32(&g_egworld_w7_confirm_label_presets[1]),
                0x7F,
                0x00F43400,
                0x40,
                0));
            body->prompt_box = eg_w7_as_confirm_box(EgWorld_CreateBobbingArrowTask(
                eg_w7_preset_u64_ptr(g_egworld_shop_tab_presets, 0),
                eg_w7_preset_s32_ptr(g_egworld_shop_tab_presets, 8),
                base_x + 0x17,
                base_y + 0x18,
                0x28,
                &body->cursor_choice,
                2,
                0x7F,
                0x00808080U,
                0x00F43400U));
            body->yes_text = eg_w7_as_confirm_text(EgWorld_CreateSliderBarTask(
                eg_w7_preset_u64_ptr(g_egworld_shop_tab_presets, 0x160),
                eg_w7_preset_s32_ptr(g_egworld_shop_tab_presets, 0x168),
                0x800,
                0x500,
                0x7F,
                0x3C,
                0x7F,
                0x00F433A0U,
                1));
            body->no_text = eg_w7_as_confirm_text(EgWorld_CreateSliderBarTask(
                eg_w7_preset_u64_ptr(g_egworld_shop_tab_presets, 0x180),
                eg_w7_preset_s32_ptr(g_egworld_shop_tab_presets, 0x188),
                0,
                0x500,
                0x7F,
                0x3C,
                0x7F,
                0x00F433A0U,
                0));
            body->arrow_pair = eg_w7_as_confirm_arrow(EgWorld_CreateMenuArrowPairTask(1, 1));
        }
        selected_text = (body->cursor_choice == 0) ? body->no_text : body->yes_text;
        selected_text->step_delay = 0x3C;
        body->arrow_pair->header.visible_flag = 1;
        body->state = 1;
    } else if (state == 1) {
        body->parent_task->header.visible_flag = 1;
        body->yes_box->header.visible_flag = 1;
        body->no_box->header.visible_flag = 1;
        body->yes_text->header.visible_flag = 1;
        body->no_text->header.visible_flag = 1;
        body->prompt_box->header.visible_flag = 1;
        body->arrow_pair->header.visible_flag = 1;

        if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[0]) || eg_w7_is_dir_repeat_7(g_egcombat_color_slots[1])) {
            s32 next_choice = 1 - body->cursor_choice;
            body->cursor_choice = next_choice;
            if (next_choice == 0) {
                body->yes_box->highlight_flag = 1;
                body->yes_text->highlight_flag = 1;
                body->no_box->highlight_flag = 0;
                body->no_text->highlight_flag = 0;
            } else {
                body->yes_box->highlight_flag = 0;
                body->yes_text->highlight_flag = 0;
                body->no_box->highlight_flag = 1;
                body->no_text->highlight_flag = 1;
            }
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[5])) {
            EgWorldW7ConfirmTextTask *selected_text;
            body->state = 2;
            body->yes_box->header.visible_flag = 0;
            body->no_box->header.visible_flag = 0;
            body->prompt_box->header.visible_flag = 0;
            body->arrow_pair->header.visible_flag = 1;
            EgWorld_StartFadeOut(body->parent_task);
            selected_text = (body->cursor_choice == 0) ? body->no_text : body->yes_text;
            selected_text->step_delay = 1;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, -1);
        } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[7])) {
            body->state = 3;
            body->yes_box->header.visible_flag = 0;
            body->no_box->header.visible_flag = 0;
            body->prompt_box->header.visible_flag = 0;
            EgWorld_StartFadeOut(body->parent_task);
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        }
    } else if (state == 2) {
        EgWorldW7ConfirmTextTask *selected_text;
        if (body->parent_task->anim_state == 3) {
            body->parent_task->header.visible_flag = 0;
        }
        selected_text = (body->cursor_choice == 0) ? body->no_text : body->yes_text;
        if (selected_text->anim_state == 1) {
            selected_text->header.visible_flag = 0;
        }
    } else if (state == 3) {
        if (body->parent_task->anim_state == 3) {
            body->state = 4;
        }
    }
}

void EgWorld_UpdateSortDialogTask(EgWorldW7SortTask *task) {
    EgWorldW7SortBody *body = &task->body;
    EgWorldW7SortParentTask *parent = body->parent_task;
    s8 sub_state = parent->body.sub_state;
    s32 i;

    if (sub_state == 2) {
        parent->body.init_flag = 1;
        body->bg_widget->highlight_flag = 1;
        body->done_flag = 1;
        return;
    }

    if (sub_state != 4) {
        return;
    }

    body->sort_category = (s8)parent->body.sort_category;
    if (body->sub_grid != NULL) {
        if (body->sub_grid->ready_count == 0) {
            for (i = 0; i < 5; i++) {
                body->items[i]->header.visible_flag = 0;
            }
            body->bg_widget->header.visible_flag = 0;
        }
        if (body->sub_grid->finish_flag != 0) {
            if (body->sub_grid != NULL) {
                body->sub_grid->header.active_flag = 1;
            }
            body->sub_grid = NULL;
        }
        return;
    }

    body->label_a->visible_flag = 1;
    body->label_b->visible_flag = 1;
    for (i = 0; i < 5; i++) {
        body->items[i]->header.visible_flag = 1;
    }
    parent->body.arrow_widget->visible_flag = 1;

    if (g_egcombat_color_slots[5] == 1U) {
        body->sub_grid = eg_w7_as_detail_panel(EgWorld_CreateEquipDetailPanel(body->sort_category, body->cursor_index));
        body->label_a->visible_flag = 0;
        body->label_b->visible_flag = 0;
        parent->body.arrow_widget->visible_flag = 0;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, -1);
        return;
    }

    if (g_egcombat_color_slots[7] == 1U) {
        body->label_a->visible_flag = 0;
        body->label_b->visible_flag = 0;
        body->bg_widget->header.visible_flag = 0;
        parent->body.arrow_widget->visible_flag = 0;
        body->items[body->cursor_index]->highlight_flag = 0;
        TaskNode_ResetTransform(parent->body.reset_arg);
        parent->body.sub_state = 0;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        return;
    }

    {
        s32 prev_idx = body->cursor_index;
        if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[3])) {
            body->cursor_index = (prev_idx + 1) % 5;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else if (eg_w7_is_dir_repeat_7(g_egcombat_color_slots[2])) {
            s32 next_idx = prev_idx - 1;
            if (next_idx < 0) {
                next_idx = 4;
            }
            body->cursor_index = next_idx;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        }
        body->items[prev_idx]->highlight_flag = 0;
        body->items[body->cursor_index]->highlight_flag = 1;
    }
}

void EgWorld_UpdateShopMenuState(EgWorldW7ShopMenu *menu) {
    u8 state = menu->state;

    if (state != 6U && state != 0xBU && state != 0xCU && state != 0xDU &&
        state != 0x10U && state != 0x11U && state != 0x12U &&
        state != 0x16U && state != 0x17U && state != 0x18U) {
        return;
    }

    if (g_egcombat_color_slots[5] == 1U) {
        menu->sub_state = 2U;
    }
    if (g_egcombat_color_slots[5] != 0U) {
        return;
    }

    if (menu->sub_state == 2U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        menu->sub_state = 0U;
        if (menu->state == 6U) {
            if (menu->mode != 0U) {
                menu->state = 7U;
            }
        } else if (menu->state == 0xDU) {
            menu->state = (menu->confirm_choice == 0U) ? 0xEU : 1U;
            menu->clear_flag = 0U;
        } else if (menu->state == 0x11U) {
            if ((s32)menu->item_count + (s32)menu->extra_count > 0) {
                u32 port_flags = g_egworld_mc_port_info[menu->cursor].flags;
                if (((port_flags >> 2U) & 1U) == 0U && ((port_flags >> 3U) & 1U) == 0U) {
                    menu->state = 0x12U;
                    menu->confirm_choice = menu->prev_choice;
                    menu->validate_flag = (u8)((u32)EgUtil_ValidateCardIndex(menu->card_flag, 0, 100U) >> 31U);
                }
            }
        } else if (menu->state == 0x12U) {
            menu->state = (menu->confirm_choice == 0U) ? 0x13U : 0x11U;
        } else if (menu->state == 0x16U) {
            menu->state = 0x19U;
        }
    }

    if (menu->state == 6U && menu->mode == 3U) {
        if (eg_w7_is_dir_repeat_3(g_egcombat_color_slots[0]) || eg_w7_is_dir_repeat_3(g_egcombat_color_slots[1])) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            menu->card_flag = (menu->card_flag < 1U) ? 1U : 0U;
        }
    }

    if (menu->state == 0xDU || menu->state == 0x12U) {
        if (eg_w7_is_dir_repeat_3(g_egcombat_color_slots[0]) || eg_w7_is_dir_repeat_3(g_egcombat_color_slots[1])) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            menu->confirm_choice = (menu->confirm_choice < 1U) ? 1U : 0U;
        }
    }

    if (menu->state == 0x11U && menu->item_count != 0U) {
        if (eg_w7_is_dir_repeat_3(g_egcombat_color_slots[0])) {
            if (menu->cursor != 0U) {
                u8 next_cursor;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
                next_cursor = (u8)(menu->cursor - 1U);
                menu->cursor = next_cursor;
                if (next_cursor < menu->scroll_top) {
                    menu->scroll_top = next_cursor;
                }
            }
        }
        if (eg_w7_is_dir_repeat_3(g_egcombat_color_slots[1])) {
            if ((s32)menu->cursor < (s32)menu->item_count + (s32)menu->extra_count - 1) {
                u8 next_cursor;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
                next_cursor = (u8)(menu->cursor + 1U);
                menu->cursor = next_cursor;
                if ((s32)menu->scroll_top + 7 < (s32)next_cursor) {
                    menu->scroll_top = (u8)(next_cursor - 7U);
                }
            }
        }
    }

    if (g_egcombat_color_slots[7] == 1U) {
        menu->sub_state = 3U;
    }

    if (menu->sub_state == 3U && g_egcombat_color_slots[7] == 0U) {
        u8 cur;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
        menu->sub_state = 0U;
        cur = menu->state;
        if (cur == 6U || cur == 0x18U) {
            menu->state = 0x19U;
        } else if ((u32)(cur - 0xBU) < 3U) {
            menu->state = 1U;
        } else if (cur == 0x10U || cur == 0x11U) {
            menu->state = 1U;
        } else if (cur == 0x12U) {
            menu->state = 0x11U;
        } else if (cur == 0x17U) {
            menu->state = 1U;
        }
    }
}

void EgWorld_UpdateSoundChannels(void) {
    EgWorldW7Vec3 listener_pos;
    f32 phase_step;
    s32 ch;

    listener_pos.x = -g_egfield_spawn_pos.x;
    listener_pos.z = -g_egfield_spawn_pos.y;
    listener_pos.y = -g_egfield_spawn_pos.z;
    listener_pos.w = 1.0f;

    sceVu0TransMatrix(&g_egworld_w7_sound_matrix, &g_egfield_identity_matrix, &listener_pos);
    phase_step = g_egworld_w7_sound_phase_step;
    sceVu0RotMatrixZ(&g_egworld_w7_sound_matrix, &g_egworld_w7_sound_matrix, -g_egfield_env_matrices.rot_z);
    sceVu0RotMatrixX(&g_egworld_w7_sound_matrix, &g_egworld_w7_sound_matrix, -g_egfield_env_matrices.rot_x);
    sceVu0RotMatrixY(&g_egworld_w7_sound_matrix, &g_egworld_w7_sound_matrix, -g_egfield_env_matrices.rot_y);

    for (ch = 0; ch < 64; ch++) {
        EgWorldW7ChannelSlot *chan = &g_egworld_channel_slots[ch];
        if (chan->bank_ptr != NULL) {
            s32 vol = chan->volume;
            s32 pan = 0x3F;
            s16 pitch = 0;
            s32 force_min_vol = 0;
            const void *pos_src = NULL;
            u32 flags = chan->flags;

            if ((flags & 2U) == 0U && chan->timer <= 0) {
                /* timer expired on one-shot channel: skip to decrement/cleanup */
            } else {
                if ((flags & 0x10U) != 0U) {
                    chan->flags = flags & 0xE7U;
                } else if ((flags & 8U) != 0U && vol < 2) {
                    force_min_vol = 1;
                    vol = 1;
                }

                if (chan->mode == 2) {
                    pos_src = chan->pos_ptr;
                } else if (chan->mode == 3) {
                    pos_src = chan;
                }

                if ((chan->timer & 1) == 0) {
                    if (pos_src != NULL) {
                        EgWorldW7Vec3 rel_pos;
                        f32 dist_f;
                        s32 dist_i;

                        sceVu0ApplyMatrix(&rel_pos, &g_egworld_w7_sound_matrix, pos_src);
                        dist_f = sqrtf((rel_pos.x * rel_pos.x) + (rel_pos.y * rel_pos.y) + (rel_pos.z * rel_pos.z));
                        dist_i = (s32)dist_f;

                        if (chan->max_dist > 0 && (chan->flags & 2U) != 0U) {
                            if (chan->max_dist < dist_i) {
                                chan->flags = (chan->flags | 4U) & 0x7FU;
                                EgUtil_ReleaseSoundVoice(ch);
                            } else if ((chan->flags & 4U) != 0U) {
                                chan->flags = (chan->flags & 0xFFFFFFFBU) | 0x80U;
                                if ((chan->flags & 0x20U) != 0U) {
                                    chan->phase = 0.0f;
                                    chan->timer = 0x168;
                                }
                            }
                        }

                        if ((chan->flags & 4U) == 0U) {
                            if (2000.0f < dist_f) {
                                f32 angle = atan2f(rel_pos.z, rel_pos.x);
                                s32 raw_steps = (s32)(angle * g_egworld_w7_rad_to_steps);
                                s32 delta_steps = ((u32)(raw_steps + 0xA0) < 0x8DU) ? (raw_steps - 0x14) : 0;

                                if (dist_f < 4000.0f) {
                                    f32 falloff = (dist_f - 2000.0f) / 2000.0f;
                                    f32 c = CRT__cosf(angle);
                                    pan = (s32)(c * 32.0f * falloff) + 0x3F;
                                    pitch = (s16)(-(s32)((f32)ABS(delta_steps) * (falloff * 4.0f)));
                                } else {
                                    f32 c = CRT__cosf(angle);
                                    pan = (s32)(c * 32.0f) + 0x3F;
                                    if (chan->prev_dist != dist_i && chan->prev_dist != 0) {
                                        pitch = (s16)(-((dist_i - chan->prev_dist) / 3));
                                    }
                                    pitch = (s16)(pitch - (ABS(delta_steps) << 2));
                                }

                                if (pan >= 0x65) {
                                    pan = 0x64;
                                } else if (pan <= 0x1A) {
                                    pan = 0x1B;
                                }
                            }
                        }

                        if (force_min_vol == 0 && chan->max_dist > 0) {
                            s32 atten = (s32)__divdi3((s64)(chan->max_dist - dist_i) * 127, (s64)chan->max_dist);
                            if (atten <= 0) {
                                vol = ((chan->flags & 0x82U) == 0x82U) ? 1 : 0;
                            } else if (atten >= 0x80) {
                                vol = 0x7F;
                            } else {
                                vol = atten;
                            }
                            chan->volume = (s8)vol;
                        }
                        chan->prev_dist = dist_i;
                    } else {
                        if (force_min_vol == 0 && vol <= 0 && (chan->flags & 0x82U) == 0x82U) {
                            vol = 1;
                        }
                    }

                    if ((chan->flags & 0x24U) == 0x20U) {
                        f32 next_phase = chan->phase + ((chan->timer < 0x79) ? (phase_step + phase_step) : phase_step);
                        if (g_egworld_w7_phase_wrap_limit < next_phase) {
                            next_phase -= g_egworld_w7_phase_wrap_sub;
                        }
                        chan->phase = next_phase;
                        pitch = (s16)(pitch + (s32)(sinf(next_phase) * 1024.0f) + chan->base_pitch);
                    }

                    if ((chan->flags & 0x80U) != 0U) {
                        EgUtil_InitSoundVoice(
                            ch,
                            eg_w7_get_bank_note_base(chan->bank_ptr),
                            ch & 0xF,
                            chan->note,
                            chan->program,
                            (s8)vol,
                            pitch,
                            (s8)pan);
                        chan->flags &= 0x7FU;
                    } else {
                        EgUtil_SendVoiceCmd(1, ch, (s8)pan);
                        EgUtil_SendVoiceCmd(2, ch, pitch);
                        EgUtil_SendVoiceCmd(0, ch, vol);
                    }
                }
            }

            if (chan->timer > 0) {
                s16 next_timer = (s16)(chan->timer - 1);
                chan->timer = next_timer;
                if (next_timer <= 0) {
                    if ((chan->flags & 2U) == 0U) {
                        chan->bank_ptr = NULL;
                        chan->timer = 0;
                        chan->flags = 0U;
                        chan->prev_dist = 0;
                        chan->mode = 0;
                    } else {
                        chan->timer = ((chan->flags & 0x20U) != 0U) ? 0x168 : 0xB4;
                    }
                }
            }
        }
    }

    EgUtil_FlushSoundCmdBuffer();

    {
        s32 rpc_state = g_egworld_w7_rpc_state;
        if (rpc_state == 0) {
            s32 res = EgUtil_SendSoundRpcCmd(1, 0x30B0);
            if (res == 1) {
                EgUtil_SendSoundRpcCmd(1, 0x3020, 1, 0);
                g_egworld_w7_rpc_state = res;
            }
        } else if (rpc_state == 1) {
            if (EgUtil_SendSoundRpcCmd(1, 0x3090, 1) == 0) {
                EgUtil_SendSoundRpcCmd(1, 0x3050, 1);
                g_egworld_w7_rpc_state = 3;
            }
        } else if (rpc_state == 2) {
            if (EgUtil_SendSoundRpcCmd(1, 0x3090, 1) == 0) {
                g_egworld_w7_rpc_state = 3;
                EgUtil_SendSoundRpcCmd(1, 0x3030, 1);
                g_egworld_w7_rpc_state = -1;
            }
        } else if (rpc_state == 3) {
            EgUtil_SendSoundRpcCmd(1, 0x3030, 1);
            g_egworld_w7_rpc_state = -1;
        }
    }
}
