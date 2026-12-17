#ifndef EG_SCRIPT_REBUILD_SLOT_LIST_H
#define EG_SCRIPT_REBUILD_SLOT_LIST_H

#include "common.h"
#include "script/effect_slots_upload.h"

typedef struct EgScriptEquipMenuList {
    u8 count;
    u8 category_ids[15];
    u8 slot_indices[15];
    u8 item_ids[15];
    u8 selected_index;
    u8 clamped_index;
} EgScriptEquipMenuList;

typedef struct EgScriptInventoryBlock {
    u8 header_bytes[3];
    u8 item_count;
    u8 reserved_04[7];
    u8 item_ids[256];
} EgScriptInventoryBlock;

extern u8 g_egscript_selected_categories[2];
extern EgScriptInventoryBlock *g_egscript_inventory_blocks[5][100][2];

extern void EgMenu_ResetPlayerRigEffects(void);
extern void FadeSlot_Allocate(s32 mode, s32 item_id, s32 side);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgAnim_RecalcPartyEquipStats(void);

s32 EgScript_RebuildEquipSlotList(EgScriptEquipMenuList *selection);

#endif /* EG_SCRIPT_REBUILD_SLOT_LIST_H */
