#include "common.h"
#include "subsystems.h"

s32 Equip_GetSlotAttribute(const EgEquipOwner *owner, const u32 *flag_bits, s32 slot_kind) {
    u32 masked_flags = *flag_bits & 0xFCU;

    switch (masked_flags) {
        case 0x04U:
            return 2;
        case 0x08U:
            return 3;
        case 0x10U:
            return 4;
        case 0x20U:
            return 5;
        case 0x40U:
            return 6;
        case 0x80U:
            return 7;
        default:
            break;
    }

    s32 side = 0;
    switch (slot_kind) {
        case 0:
            return 2;
        case 1:
            side = ((g_egequip_default_state_id & 0xF) != 0) ? 1 : 2;
            break;
        case 2:
            side = ((g_egequip_default_state_id & 0xF) != 0) ? 2 : 1;
            break;
        case 3:
            side = 2;
            break;
        default:
            break;
    }

    const EgEquipStats *stats = owner->equip_data->stats;
    return (side == 1) ? (s32)stats->left_value : (s32)stats->right_value;
}

u32 GlobalFlag_TestBitMask(s32 bit_index) {
    s32 word_index = bit_index / 32;
    u32 bit_mask = 1U << ((u32)bit_index & 31U);
    return g_egcore_hud_overlay.bit_words[word_index] & bit_mask;
}

s32 MemCard_MapSyncStatus(s32 status_code) {
    u32 mode = g_egutil_card_state.mode;
    u32 sub_mode = g_egutil_card_state.sub_mode;
    s32 slot_state = g_egutil_card_state.slot_state[mode][sub_mode];

    if (status_code >= 0) {
        if (g_egutil_card_state.slot_flags[mode][sub_mode] == 0) {
            return (slot_state != 3) ? 3 : 1;
        }
        return (slot_state == 3) ? 1 : 0;
    }

    if (status_code == -1) {
        return (slot_state == 3) ? 1 : 2;
    }
    if (status_code == -2) {
        return (slot_state == 3) ? 1 : 4;
    }

    return (status_code > -11) ? 100 : 1;
}

s32 FadeSlot_Allocate(u32 channel_id, u32 fade_mode, u32 duration) {
    u32 slot_index = 0U;
    while (slot_index < EG_FADE_SLOT_COUNT && g_egcombat_render_slots[slot_index].is_free != 1) {
        slot_index++;
    }

    EgFadeSlot *slot = &g_egcombat_render_slots[slot_index];
    slot->channel_id = (u8)channel_id;
    slot->fade_mode = (u8)fade_mode;
    slot->duration = (u8)duration;
    slot->fade_active_06 = 1U;
    slot->is_free = 0;
    slot->fade_step_05 = 0U;
    slot->state = 0U;

    u32 start_alpha = g_egcombat_queue_x_offsets[channel_id];
    u32 start_scale = g_egcombat_queue_offsets[channel_id];
    slot->start_alpha = start_alpha;
    slot->current_alpha = start_alpha;
    slot->target_alpha = g_egcombat_queue_x_offsets[channel_id + 1U];
    slot->start_scale = start_scale;
    slot->current_scale = start_scale;
    slot->target_scale = g_egcombat_queue_offsets[channel_id + 1U];

    return (s32)slot->state;
}

void MemCard_SetErrorState(s32 status_code) {
    if (status_code >= 0) {
        g_egutil_mc_error_code = 0;
        return;
    }

    if (status_code == -2) {
        g_egutil_mc_error_code = 3;
        return;
    }

    if (status_code == -3) {
        g_egutil_mc_error_code = 30;
        return;
    }

    if (status_code == -4 || status_code == -5 || status_code == -7 || status_code >= -10) {
        g_egutil_mc_error_code = 100;
        return;
    }

    g_egutil_mc_error_code = 1;
}

s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number) {
    u32 packed_entry = g_egactor_group_table->groups[slot_group].entries[slot_number];
    if (packed_entry == 0U) {
        return -1;
    }

    u32 data_offset = packed_entry & 0xFFFFU;
    s32 base_value = (s16)(packed_entry >> 16);
    const u8 *entries_cursor = &g_egactor_group_table->bytes[data_offset];

    for (u32 i = 0; entries_cursor[i] != 0xFFU; i++) {
        s32 item_index = (s32)i + base_value;
        if ((g_egactor_slot_entries[item_index].flags & 3U) != 0U) {
            return (s32)entries_cursor[i];
        }
    }

    return -1;
}

s32 RangeRule_CheckValue(u32 category_id, s32 group_id, s32 test_value) {
    if (category_id >= EG_RANGE_CATEGORY_COUNT) {
        return -1;
    }

    const EgRangeCategory *category = &g_egworld_sound_banks[category_id];
    if (group_id > category->max_group) {
        return -1;
    }

    const EgRangeRuleGroup *group = &category->groups[group_id];
    for (s32 i = 0; i < group->entry_count; i++) {
        if (test_value >= group->entries[i].min_value && test_value <= group->entries[i].max_value) {
            return (group->entries[i].flags & 2U) != 0U;
        }
    }

    return -1;
}

const u8 *Font_DecodeNextGlyph(const u8 *text, u16 *out_glyph_id) {
    u32 char_len = 2U;
    u16 target_code = 0U;
    s32 matched_override = 0;

    if (g_eganim_ascii_map[0].prefix_ptr != NULL) {
        u8 first_byte = text[0];
        for (u32 i = 0; g_eganim_ascii_map[i].prefix_ptr != NULL; i++) {
            if (*g_eganim_ascii_map[i].prefix_ptr == first_byte) {
                char_len = 1U;
                target_code = *g_eganim_ascii_map[i].code_ptr;
                matched_override = 1;
                break;
            }
        }
    }

    if (matched_override == 0) {
        target_code = (u16)((u32)text[0] | ((u32)text[1] << 8));
    }

    const EgGlyphMapEntry *entries = g_eganim_id_map_table;
    for (u32 i = 0; i < EG_GLYPH_TABLE_COUNT; i++) {
        if (entries[i].char_code == target_code) {
            *out_glyph_id = entries[i].glyph_id;
            return text + char_len;
        }
    }

    return NULL;
}
