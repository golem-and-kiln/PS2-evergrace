#include "common.h"
#include "world/task_finish_group.h"

s32 EgWorld_AllocChannelSlot(void) {
    s32 index = g_egworld_channel_next;
    s32 remaining;

    if (g_egworld_channel_slots[index].handle == 0U) {
        g_egworld_channel_next = (index + 1 < 64) ? (index + 1) : 0;
        return index;
    }

    index = g_egworld_channel_cursor;
    for (remaining = 64; remaining > 0; remaining--) {
        EgWorldChannelSlot *slot = &g_egworld_channel_slots[index];
        s16 timer = (s16)((u16)slot->reserved_28[2] | ((u16)slot->reserved_28[3] << 8));

        if (((slot->flags & 0x2U) == 0U) && (timer == 0)) {
            g_egworld_channel_next = index;
            if (index == g_egworld_channel_cursor) {
                g_egworld_channel_cursor = (index + 1 < 64) ? (index + 1) : 0;
            }
            return index;
        }

        index++;
        if (index >= 64) {
            index = 0;
        }
    }

    return -1;
}

void EgWorld_AdjustFadeBanks(void) {
    s32 bank_index;
    s32 i;

    for (bank_index = 0; bank_index < 2; bank_index++) {
        for (i = 0; i < 16; i++) {
            if (g_egcombat_color_slots[bank_index].levels[i] == 0xFFU) {
                g_egcombat_color_slots[bank_index].levels[i] -= 8U;
            }
        }
    }
}

void EgWorld_FinishWindowTaskA(EgWorldWindowTask *task) {
    if (task->body.close_flag_a == 0) {
        return;
    }

    if (task->body.widget_primary != NULL) {
        task->body.widget_primary->done_flag = 1;
    }
    if (task->body.widget_secondary != NULL) {
        task->body.widget_secondary->done_flag = 1;
    }
    if (task->body.widget_tertiary != NULL) {
        task->body.widget_tertiary->done_flag = 1;
    }
    if (task != NULL) {
        task->done_flag = 1;
    }
}

void EgWorld_FinishWindowTaskB(EgWorldWindowTask *task) {
    if (task->body.close_flag_b == 0) {
        return;
    }

    if (task->body.widget_primary != NULL) {
        task->body.widget_primary->done_flag = 1;
    }
    if (task->body.widget_secondary != NULL) {
        task->body.widget_secondary->done_flag = 1;
    }
    if (task->body.widget_tertiary != NULL) {
        task->body.widget_tertiary->done_flag = 1;
    }
    if (task != NULL) {
        task->done_flag = 1;
    }
}

void EgWorld_FinishDualFadeTask(EgWorldDualFadeTask *task) {
    EgWorldFadeTask *fade_a = task->body.fade_a;
    EgWorldFadeTask *fade_b;

    if (fade_a->state != 3) {
        return;
    }

    fade_b = task->body.fade_b;
    if (fade_b->state != 3) {
        return;
    }

    if (fade_a != NULL) {
        fade_a->done_flag = 1;
        fade_b = task->body.fade_b;
    }
    if (fade_b != NULL) {
        fade_b->done_flag = 1;
    }
    task->body.completed_flag = 1;
    task->callback = NULL;
}

void EgWorld_FinishPanelPairTask(EgWorldPanelPairTask *task) {
    EgWorldFadeTask *fade_a = task->body.fade_a;
    EgWorldFadeTask *fade_b;

    if (fade_a->state != 3) {
        return;
    }

    fade_b = task->body.fade_b;
    if (fade_b->state != 3) {
        return;
    }

    if (fade_a != NULL) {
        fade_a->done_flag = 1;
        fade_b = task->body.fade_b;
    }
    if (fade_b != NULL) {
        fade_b->done_flag = 1;
    }
    task->callback = NULL;
    task->body.completed_flag = 1;
}

void EgWorld_CheckMenuGroupDone(EgWorldMenuGroupTask *task) {
    EgWorldWidgetNode *target_node;
    s8 flag_value;

    if (task->body.mode == 1) {
        target_node = task->body.node_0;
        flag_value = target_node->group_done_a_6c;
    } else {
        target_node = task->body.node_1;
        flag_value = target_node->group_done_b_7d;
    }

    if (flag_value == 0) {
        return;
    }

    if (target_node != NULL) {
        target_node->done_flag = 1;
    }
    task->body.sub_group->callback = EgAnim_DismissHudWidget;
    task->callback = EgWorld_CloseMenuGroupChildren;
}

void EgWorld_FinishGroupWait6D(EgWorldGroupWaitTask *task) {
    s32 i;

    for (i = 0; i < 15; i++) {
        EgWorldGroupEntry *entry = task->body.entries[i];

        if ((entry != NULL) && (entry->fade_child->state != 3)) {
            return;
        }
    }

    for (i = 0; i < 15; i++) {
        EgWorldGroupEntry *entry = task->body.entries[i];

        if (entry != NULL) {
            entry->finished_flag = 1;
        }
    }

    task->callback = NULL;
    task->body.completed_flag_6d = 1;
}

void EgWorld_FinishGroupWait75(EgWorldGroupWaitTask *task) {
    s32 i;

    for (i = 0; i < 15; i++) {
        EgWorldGroupEntry *entry = task->body.entries[i];

        if ((entry != NULL) && (entry->fade_child->state != 3)) {
            return;
        }
    }

    for (i = 0; i < 15; i++) {
        EgWorldGroupEntry *entry = task->body.entries[i];

        if (entry != NULL) {
            entry->finished_flag = 1;
        }
    }

    task->callback = NULL;
    task->body.completed_flag_75 = 1;
}

void EgWorld_CloseMenuGroupChildren(EgWorldMenuGroupTask *task) {
    EgWorldSubGroupTask *sub_group = task->body.sub_group;

    if (sub_group->ready_flag != 1) {
        return;
    }

    if (task->body.mode == 1) {
        if (task->body.node_2 != NULL) {
            task->body.node_2->done_flag = 1;
        }
        if (task->body.node_3 != NULL) {
            task->body.node_3->done_flag = 1;
        }
        if (task->body.node_4 != NULL) {
            task->body.node_4->done_flag = 1;
        }
        if (task->body.node_5 != NULL) {
            task->body.node_5->done_flag = 1;
        }
        if (task->body.sub_group != NULL) {
            task->body.sub_group->done_flag = 1;
        }
        task->callback = NULL;
        task->body.result_flag = 1;
    } else {
        if (sub_group != NULL) {
            sub_group->done_flag = 1;
        }
        if (task->body.node_2 != NULL) {
            task->body.node_2->done_flag = 1;
        }
        if (task->body.node_3 != NULL) {
            task->body.node_3->done_flag = 1;
        }
        if (task->body.node_4 != NULL) {
            task->body.node_4->done_flag = 1;
        }
        if (task->body.node_5 != NULL) {
            task->body.node_5->done_flag = 1;
        }
        task->callback = NULL;
        task->body.result_flag = 1;
    }
}

void EgWorld_UpdateSliderBarTask(EgWorldSliderTask *task) {
    EgWorldWidgetNode *widget;
    s32 target_val;
    s32 min_val;
    s32 current_val;

    if (task->body.stop_requested != 0) {
        if (task->body.widget != NULL) {
            task->body.widget->done_flag = 1;
        }
        if (task != NULL) {
            task->done_flag = 1;
        }
        return;
    }

    widget = task->body.widget;
    widget->visible_flag = task->sub_flag;

    target_val = task->body.target_val;
    min_val = task->body.min_val;
    current_val = task->body.current_val;

    if (current_val < target_val) {
        current_val += 5;
        if (target_val < current_val) {
            current_val = target_val;
        }
        if ((current_val < min_val) && (task->body.direction != 0)) {
            current_val += 5;
            if (min_val < current_val) {
                current_val = min_val;
            }
        }
    } else if ((target_val < current_val) && (task->body.direction == 0)) {
        current_val -= 5;
        if (current_val < target_val) {
            current_val = target_val;
        }
    } else if ((current_val < min_val) && (task->body.direction != 0)) {
        current_val += 5;
        if (min_val < current_val) {
            current_val = min_val;
        }
    }

    task->body.widget->value_34 = current_val;
    task->body.current_val = current_val;
}

void EgWorld_UpdateHeaderLayoutTask(EgWorldLayoutTask *task) {
    s32 base_y;
    s32 shifted_y;

    if (task->body.stop_flag != 0) {
        task->callback = NULL;
        if (task->body.widget_0 != NULL) {
            task->body.widget_0->done_flag = 1;
        }
        if (task->body.widget_1 != NULL) {
            task->body.widget_1->done_flag = 1;
        }
        if (task->body.widget_2 != NULL) {
            task->body.widget_2->done_flag = 1;
        }
        if (task->body.widget_3 != NULL) {
            task->body.widget_3->done_flag = 1;
        }
        task->done_flag = 1;
        return;
    }

    base_y = task->body.base_y;
    shifted_y = base_y - 2;
    task->body.widget_0->value_14 = shifted_y;
    task->body.widget_0->value_24 = shifted_y;

    if (task->body.widget_1 != NULL) {
        task->body.widget_1->pos_y = base_y << 4;
    }

    task->body.widget_2->pos_y = shifted_y << 4;
    task->body.widget_3->pos_y = (base_y + 0x34) << 4;

    if (task->body.visible_flag != 0) {
        task->body.widget_2->visible_flag = 1;
        task->body.widget_3->visible_flag = 1;
    } else {
        task->body.widget_2->visible_flag = 0;
        task->body.widget_3->visible_flag = 0;
    }
}

void EgWorld_StepWindowMoveTask(EgWorldWindowTask *task) {
    EgWorldWidgetNode *primary = task->body.widget_primary;
    EgWorldWidgetNode *secondary = task->body.widget_secondary;
    EgWorldWidgetNode *tertiary = task->body.widget_tertiary;
    s32 current_x = task->body.current_x;
    s32 current_y = task->body.current_y;
    s32 target_x = task->body.target_x;
    s32 target_y = task->body.target_y;

    tertiary->pos_x = current_x << 4;
    tertiary->pos_y = current_y << 4;
    primary->pos_x = (task->body.offset_x + (current_x - 2)) << 4;
    primary->pos_y = (task->body.offset_y + (current_y + 2)) << 4;
    secondary->pos_x = (task->body.offset_x + current_x) << 4;
    secondary->pos_y = (task->body.offset_y + current_y) << 4;

    if ((current_x == target_x) && (current_y == target_y)) {
        task->callback = EgWorld_FinishWindowTaskB;
        return;
    }

    if (current_x < target_x) {
        s32 next_x = current_x + 8;
        task->body.current_x = (target_x < next_x) ? target_x : next_x;
    } else {
        s32 next_x = current_x - 8;
        task->body.current_x = (next_x < target_x) ? target_x : next_x;
    }

    if (current_y < target_y) {
        s32 next_y = current_y + 8;
        task->body.current_y = (target_y < next_y) ? target_y : next_y;
    } else {
        s32 next_y = current_y - 8;
        task->body.current_y = (next_y < target_y) ? target_y : next_y;
    }
}

void EgWorld_LoadCdArchive(s32 entry_index, void *buffer, s32 buffer_size) {
    char path_buffer[0x80];
    EgWorldCdArchiveEntry *entry;

    if (buffer_size <= 0x9FFFFF) {
        return;
    }

    entry = &g_egworld_cd_archives[entry_index];
    sprintf(path_buffer, g_egworld_cdrom_format, entry->path);
    EgUtil_StartMovieSession(path_buffer, buffer, buffer_size, entry->mode, EgUtil_PollPadSlots);
    EgBoot_FlushRenderPasses(0, 0, 0);
    EgWorld_InitSpuEffects();
    EgWorld_PlayUiSfxId(0x3FFF);
}
