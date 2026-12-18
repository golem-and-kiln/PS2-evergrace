#include "common.h"
#include "script/rebuild_slot_list.h"

s32 EgScript_RebuildEquipSlotList(EgScriptEquipMenuList *selection) {
    u32 side;
    u8 prev_equipped_item;
    u8 resolved_item_id;
    s32 category;

    side = g_egcore_party_status.active_side & 1;
    prev_equipped_item = g_egcore_party_status.side_slots[side].equipped_item_id;
    resolved_item_id = 0x63;

    selection->selected_index = 0;
    selection->clamped_index = 0;
    selection->count = 0;

    for (category = 0; category < 5; category++) {
        u8 slot_idx;
        EgScriptInventoryBlock *block;
        u8 item_count;
        s32 item_idx;

        side = g_egcore_party_status.active_side & 1;
        slot_idx = g_egcore_party_status.side_slots[side].category_slots[category];
        if (slot_idx == 0xFF) {
            continue;
        }

        block = g_egscript_inventory_blocks[category][slot_idx][side];
        item_count = block->item_count;
        if (item_count == 0) {
            continue;
        }

        for (item_idx = 0; item_idx < item_count; item_idx++) {
            u8 item_id;
            u8 entry_index;
            u8 equipped_id;
            u8 current_count;

            side = g_egcore_party_status.active_side & 1;
            slot_idx = g_egcore_party_status.side_slots[side].category_slots[category];
            block = g_egscript_inventory_blocks[category][slot_idx][side];
            item_id = block->item_ids[item_idx];

            if (item_id == 0xFF || item_id == 0x63) {
                continue;
            }

            selection->category_ids[selection->count] = (u8)category;
            selection->slot_indices[selection->count] = (u8)item_idx;
            entry_index = selection->count;
            selection->count += 1;

            side = g_egcore_party_status.active_side & 1;
            slot_idx = g_egcore_party_status.side_slots[side].category_slots[category];
            block = g_egscript_inventory_blocks[category][slot_idx][side];
            selection->item_ids[entry_index] = block->item_ids[item_idx];

            side = g_egcore_party_status.active_side & 1;
            equipped_id = g_egcore_party_status.side_slots[side].equipped_item_id;
            if (equipped_id == 0x63) {
                continue;
            }
            if (category != g_egscript_selected_categories[side]) {
                continue;
            }

            item_id = block->item_ids[item_idx];
            if (item_id != equipped_id) {
                continue;
            }

            resolved_item_id = equipped_id;
            current_count = selection->count;
            selection->selected_index = current_count;
            if (current_count < 10) {
                selection->clamped_index = current_count;
            } else {
                selection->clamped_index = 9;
            }
        }
    }

    selection->count += 1;
    side = g_egcore_party_status.active_side & 1;
    g_egcore_party_status.side_slots[side].equipped_item_id = resolved_item_id;

    if (g_egcore_party_status.side_slots[side].equipped_item_id == prev_equipped_item) {
        return 0;
    }

    EgMenu_ResetPlayerRigEffects();
    side = g_egcore_party_status.active_side & 1;
    FadeSlot_Allocate(7, g_egcore_party_status.side_slots[side].equipped_item_id, (s32)side);
    EgCombat_UpdateAllRenderSlots(1);
    EgMenu_RebuildPlayer0FullEquipSlots();
    EgAnim_RecalcPartyEquipStats();

    side = g_egcore_party_status.active_side & 1;
    if (g_egcore_party_status.side_slots[side].equipped_item_id == 0x63) {
        return 1;
    }
    return 0;
}
