#include "common.h"
#include "world/task_state_create.h"

void EgWorld_InitSlotFocusTask(EgWorldSlotFocusTask *task) {
    EgWorldMenuUvRect local_uv = g_egworld_slot_focus_uv;
    EgWorldMenuSpriteTask *sprite;

    if (task->sub_panel->active_flag == 0) {
        return;
    }

    task->sprite_a = EgWorld_CreateMenuSpriteTask(
        &task->header_desc,
        local_uv.uv_values,
        task->base_x << 4,
        task->base_y << 4,
        0x7F,
        0x808080U,
        (u32)(task->base_layer + 1));

    sprite = EgWorld_CreateMenuSpriteTask(
        &g_egworld_slot_cursor_presets[0].header_desc,
        g_egworld_slot_cursor_presets[0].uv_params,
        (task->base_x - 2) << 4,
        (task->base_y - 2) << 4,
        0x7F,
        0x808080U,
        (u32)(task->base_layer + 2));
    task->sprite_b = sprite;
    sprite->sprite_layer_flag_07 = task->cursor_flag;

    sprite = EgWorld_CreateMenuSpriteTask(
        &g_egworld_slot_cursor_presets[1].header_desc,
        g_egworld_slot_cursor_presets[1].uv_params,
        (task->base_x + 0x34) << 4,
        (task->base_y + 0x34) << 4,
        0x7F,
        0x808080U,
        (u32)(task->base_layer + 2));
    task->sprite_c = sprite;
    sprite->sprite_layer_flag_07 = task->cursor_flag;

    task->callback = EgWorld_UpdateHeaderLayoutTask;
}

void EgWorld_StepMcPollState(EgWorldMcPollTask *task) {
    s32 mc_result;

    switch (task->state) {
        case 7:
            if (EgUtil_StepMemoryCard() <= 0) {
                task->state = 8;
                task->retry_count = 0;
                g_egworld_mc_wait_counter = 0;
            }
            break;

        case 8:
            if (AsyncRequest_Submit(task->slot_index, 0) != 0) {
                task->retry_count += 1;
                if (task->retry_count == 5) {
                    task->state = 0x18;
                }
            } else {
                task->state = 9;
            }
            break;

        case 9:
            if (EgUtil_StepMemoryCard() > 0) {
                break;
            }
            mc_result = EgUtil_GetCardErrorCode();
            task->mc_result = (u8)mc_result;
            switch (mc_result & 0xFF) {
                case 0:
                    task->state = 0x0A;
                    task->saved_sub_mode = task->sub_mode;
                    task->mc_poll_done_0f = 0;
                    task->mc_result = 0;
                    task->mc_poll_mode_09 = 0;
                    break;

                case 3:
                    g_egworld_mc_wait_counter += 1;
                    if (g_egworld_mc_wait_counter == 5) {
                        if (task->sub_mode != 0) {
                            task->mc_poll_ready_07 = 1;
                            task->state = 0x0D;
                            task->mc_poll_flag_05 = 0;
                        } else {
                            task->state = 0x0C;
                        }
                    } else {
                        task->state = 8;
                        task->retry_count = 0;
                    }
                    break;

                default:
                    task->state = 0x0B;
                    break;
            }
            break;

        default:
            break;
    }
}

EgWorldItemPreviewTask *EgWorld_CreateItemPreviewTask(s32 item_sub_id, s32 item_category, s32 item_index) {
    EgWorldItemPreviewTask *task = (EgWorldItemPreviewTask *)PoolAlpha_AllocSlot();
    void *box_a;
    void *box_b;
    s32 i;

    if (task == NULL) {
        return NULL;
    }
    if (g_egscript_inventory_blocks[item_category][item_index][item_sub_id] == 0) {
        return NULL;
    }

    task->state = 0;
    EgStage_ConfigureRenderBuffer(4, item_category * 1000 + item_index * 10 + item_sub_id, 0x1F);
    task->icon_panel = EgWorld_CreateListWindowTask();

    task->item_sub_id = item_sub_id;
    task->item_category = item_category;
    task->item_index = item_index;

    box_a = EgWorld_CreateWindowRectTask(
        &g_egworld_item_preview_box_presets[0],
        g_egworld_item_preview_box_presets[0].rect_x,
        g_egworld_item_preview_box_presets[0].rect_y,
        g_egworld_item_preview_box_presets[0].rect_w,
        g_egworld_item_preview_box_presets[0].rect_h);
    task->box_a = box_a;
    TaskNode_ResetTransform(box_a);

    box_b = EgWorld_CreateWindowRectTask(
        &g_egworld_item_preview_box_presets[1],
        g_egworld_item_preview_box_presets[1].rect_x,
        g_egworld_item_preview_box_presets[1].rect_y,
        g_egworld_item_preview_box_presets[1].rect_w,
        g_egworld_item_preview_box_presets[1].rect_h);
    task->box_b = box_b;
    TaskNode_ResetTransform(box_b);

    task->preview_panel_a_18 = NULL;
    task->preview_panel_c_20 = NULL;
    task->preview_panel_b_1c = NULL;
    task->preview_state_34 = 0;
    task->preview_val_a_60 = 0;
    task->preview_val_b_64 = 0;
    task->preview_val_c_bc = 0;

    for (i = 0; i < 7; i++) {
        task->stats_a[i] = 0;
        task->stats_b[i] = 0;
        task->stats_c[i] = 0;
        if (i < 5) {
            task->slot_values_b[i] = 0;
            task->slot_values_c[i] = 0;
        }
        if (i < 3) {
            task->slot_values_a[i] = 0;
        }
    }

    task->ready_flag = 0;
    task->callback = EgWorld_InitItemDetailPreview;
    return task;
}

EgWorldShopMenuTask *EgWorld_CreateShopMenuTask(void) {
    EgWorldShopMenuTask *task = (EgWorldShopMenuTask *)PoolAlpha_AllocSlot();
    s32 pos_y;
    s32 i;
    EgWorldMenuSpriteTask *row_sprite;
    EgWorldMenuSpriteTask *tab_a;
    EgWorldMenuSpriteTask *tab_b;

    if (task == NULL) {
        return NULL;
    }

    task->state = 0;
    task->shop_substate_40 = 0;

    task->bg_sprite_a = EgWorld_CreateMenuSpriteTask(
        &g_egworld_shop_menu_presets[0].header_desc,
        g_egworld_shop_menu_presets[0].uv_params,
        0,
        0,
        0x80,
        0x80,
        0xF42800U);
    task->bg_sprite_b = EgWorld_CreateMenuSpriteTask(
        &g_egworld_shop_menu_presets[1].header_desc,
        g_egworld_shop_menu_presets[1].uv_params,
        0x2000,
        0,
        0x80,
        0x80,
        0xF42800U);
    task->bg_sprite_c = EgWorld_CreateMenuSpriteTask(
        &g_egworld_shop_menu_presets[2].header_desc,
        g_egworld_shop_menu_presets[2].uv_params,
        0x2000,
        0x1000,
        0x80,
        0x80,
        0xF42800U);

    task->header_task = EgWorld_CreateWindowMoveTask(1, 4, 0, 0x1F, -0xB4, 0x1F, 0x2D, 9, 0xF44400U);

    pos_y = 0x14A;
    for (i = 0; i < 5; i++) {
        row_sprite = EgWorld_CreateSliderBarTask(
            &g_egworld_shop_menu_presets[9 + i].header_desc,
            g_egworld_shop_menu_presets[9 + i].uv_params,
            pos_y << 4,
            0x1E0,
            0x7F,
            0x3C,
            0x7F,
            0xF43401U,
            0);
        task->slot_buttons[i] = row_sprite;
        row_sprite->sprite_layer_flag_07 = 0;
        pos_y += 0x32;
    }

    tab_a = EgWorld_CreateBobbingArrowTask(
        &g_egworld_shop_tab_presets[0].header_desc,
        g_egworld_shop_tab_presets[0].uv_params,
        0x244,
        0x3C,
        0,
        0,
        2,
        0x7F,
        0x808080U,
        0xF43400U);
    task->tab_a = tab_a;
    tab_a->sprite_layer_flag_07 = 0;

    tab_b = EgWorld_CreateBobbingArrowTask(
        &g_egworld_shop_tab_presets[1].header_desc,
        g_egworld_shop_tab_presets[1].uv_params,
        0x136,
        0x3C,
        0,
        0,
        1,
        0x7F,
        0x808080U,
        0xF43400U);
    task->tab_b = tab_b;
    tab_b->sprite_layer_flag_07 = 0;

    task->shop_ready_4d = 0;
    task->shop_lock_4c = 0;
    task->callback = EgWorld_StartSortConfirmDialog;
    task->shop_state_34 = 0;
    task->shop_confirm_mode_48 = 0;
    return task;
}

void EgWorld_ApplyLoadedSaveState(void *save_buffer_raw) {
    TaskStateCreateEgWorldSaveBuffer *save_buffer = save_buffer_raw;
    u32 active_char;
    s32 has_item_10;
    s32 has_item_1d;
    s32 active_equip_a;

    Memory_CopyWords(g_egworld_save_chunk_a_target, save_buffer->chunk_a, 0x400);
    Memory_CopyWords(g_egworld_save_chunk_b, save_buffer->chunk_b, 0x140);
    Memory_CopyWords(&g_egcore_hud_overlay, save_buffer->party_state_raw, 0x1C);
    Memory_CopyWords(&g_egcore_party_status, save_buffer->player_status_raw, 0x24);

    active_char = g_egcore_party_status.flags & 1U;
    g_egutil_counter = g_egcore_hud_overlay.saved_counter_30;
    g_egcore_overlay_timer = g_egcore_hud_overlay.equip_d[active_char];
    g_egequip_reward_table = g_egcore_hud_overlay.equip_a[active_char];
    g_eganim_default_area = g_egcore_hud_overlay.equip_b[active_char];
    g_egequip_locked_target_id = g_egcore_hud_overlay.equip_c[active_char];
    EgWorld_ApplyRemappedTables(1);

    if (g_egcore_hud_overlay.equip_a[0] == 0x24 || g_egcore_hud_overlay.equip_a[1] == 0x24) {
        g_egcore_hud_overlay.equip_a[0] = 1;
        g_egcore_hud_overlay.equip_a[1] = 0x26;
        g_egcore_hud_overlay.equip_b[0] = 0;
        g_egcore_hud_overlay.equip_b[1] = 0;

        active_char = g_egcore_party_status.flags & 1U;
        g_egequip_reward_table = g_egcore_hud_overlay.equip_a[active_char];
        g_egequip_locked_target_id = -1;
        g_eganim_default_area = 0;
        g_egcore_party_status.party_slot_8b = 0x63;
        g_egcore_party_status.party_slot_89 = 0xFF;
        g_egcore_hud_overlay.hud_alert_flag_14 = 0;
        g_egcore_party_status.party_slot_7c = 0;
        g_egcore_party_status.party_slot_7d = 0;
        g_egcore_party_status.party_slot_7e = 0;
        g_egcore_party_status.party_slot_7f = 0;
        g_egcore_party_status.party_slot_80 = 0;
        g_egcore_party_status.party_slot_81 = 0xFF;
        g_egcore_party_status.party_slot_83 = 0x63;
        g_egcore_party_status.party_slot_84 = 0;
        g_egcore_party_status.party_slot_85 = 0;
        g_egcore_party_status.party_slot_86 = 0;
        g_egcore_party_status.party_slot_87 = 0;
        g_egcore_party_status.party_slot_88 = 0;
        g_egcore_hud_overlay.hud_flag_13 = 0;
        return;
    }

    has_item_10 = FlagTable_GetBit(0x10, 1);
    has_item_1d = FlagTable_GetBit(0x1D, 0);
    active_equip_a = g_egequip_reward_table;

    if (g_egcore_hud_overlay.equip_a[0] == 0x10 &&
        g_egcore_hud_overlay.equip_a[1] == 0x1D &&
        has_item_10 != 0 &&
        has_item_1d != 0) {
        g_egcore_party_status.flags &= ~1U;
        g_egcore_party_status.party_slot_8b = 0x63;
        g_egcore_hud_overlay.equip_c[0] = -1;
        g_egcore_hud_overlay.equip_a[0] = 0x0F;
        g_egcore_party_status.party_slot_89 = 0xFF;
        g_egcore_hud_overlay.hud_alert_flag_14 = 0;
        g_egequip_reward_table = 0x0F;
        g_eganim_default_area = 0;
        g_egequip_locked_target_id = -1;
        g_egcore_party_status.party_slot_84 = 0;
        g_egcore_party_status.party_slot_85 = 0;
        g_egcore_party_status.party_slot_86 = 0;
        g_egcore_party_status.party_slot_87 = 0;
        g_egcore_party_status.party_slot_88 = 0;
    } else if (active_equip_a == 0x10 && has_item_10 != 0) {
        g_egcore_party_status.flags |= 1U;
        g_egequip_reward_table = g_egcore_hud_overlay.equip_a[1];
        g_eganim_default_area = g_egcore_hud_overlay.equip_b[1];
        g_egequip_locked_target_id = -1;
    } else if (active_equip_a == 0x1D && has_item_1d != 0) {
        g_egcore_party_status.flags &= ~1U;
        g_egequip_reward_table = g_egcore_hud_overlay.equip_a[0];
        g_eganim_default_area = g_egcore_hud_overlay.equip_b[0];
        g_egequip_locked_target_id = -1;
    }
}
