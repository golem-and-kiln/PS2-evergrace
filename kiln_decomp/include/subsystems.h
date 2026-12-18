#ifndef SUBSYSTEMS_H
#define SUBSYSTEMS_H

#include "common.h"

#define EG_FADE_SLOT_COUNT 16U
#define EG_RANGE_CATEGORY_COUNT 17U
#define EG_GLYPH_TABLE_COUNT 0xC40U

typedef struct EgEquipStats {
    u8 reserved_00[0x65];
    u8 left_value;
    u8 right_value;
    u8 reserved_67;
} EgEquipStats;

_Static_assert(sizeof(EgEquipStats) == 0x68, "EgEquipStats must be 104 bytes");

typedef struct EgEquipData {
    u8 reserved_00[0x24];
    const EgEquipStats *stats;
} EgEquipData;

typedef struct EgEquipOwner {
    u8 reserved_000[0x110];
    const EgEquipData *equip_data;
} EgEquipOwner;

typedef struct EgGlobalFlagBlock {
    u8 reserved_00[0x60];
    u32 bit_words[16];
} EgGlobalFlagBlock;

_Static_assert(sizeof(EgGlobalFlagBlock) == 0xA0, "EgGlobalFlagBlock must be 160 bytes");

typedef struct EgMemCardContext {
    s32 slot_state[4][4];
    s32 slot_flags[4][4];
    u32 mode;
    u32 sub_mode;
    u32 is_busy;
    s32 result_code;
} EgMemCardContext;

_Static_assert(sizeof(EgMemCardContext) == 0x90, "EgMemCardContext must be 144 bytes");

typedef struct EgFadeSlot {
    u8 channel_id;
    u8 fade_mode;
    u8 duration;
    s8 is_free;
    u8 state;
    u8 fade_step_05;
    u8 fade_active_06;
    u8 reserved_07;
    u32 start_alpha;
    u32 start_scale;
    u32 current_alpha;
    u32 current_scale;
    u32 target_alpha;
    u32 target_scale;
} EgFadeSlot;

_Static_assert(sizeof(EgFadeSlot) == 0x20, "EgFadeSlot must be 32 bytes");

typedef struct EgSubsystemLookupGroup {
    u32 entries[10];
} EgSubsystemLookupGroup;

_Static_assert(sizeof(EgSubsystemLookupGroup) == 0x28, "EgSubsystemLookupGroup must be 40 bytes");

typedef union EgSubsystemLookupBlob {
    EgSubsystemLookupGroup groups[256];
    u8 bytes[0x10000];
} EgSubsystemLookupBlob;

typedef struct EgLookupItemState {
    u32 flags;
    u32 reserved_04;
} EgLookupItemState;

_Static_assert(sizeof(EgLookupItemState) == 8, "EgLookupItemState must be 8 bytes");

typedef struct EgRangeRuleEntry {
    s8 min_value;
    s8 max_value;
    u16 flags;
} EgRangeRuleEntry;

_Static_assert(sizeof(EgRangeRuleEntry) == 4, "EgRangeRuleEntry must be 4 bytes");

typedef struct EgRangeRuleGroup {
    s32 entry_count;
    const EgRangeRuleEntry *entries;
} EgRangeRuleGroup;

typedef struct EgRangeCategory {
    s32 max_group;
    const EgRangeRuleGroup *groups;
    u32 reserved_08[2];
} EgRangeCategory;

typedef struct EgGlyphOverrideEntry {
    const u8 *prefix_ptr;
    const u16 *code_ptr;
} EgGlyphOverrideEntry;

typedef struct EgGlyphMapEntry {
    u16 glyph_id;
    u16 reserved_02;
    u16 char_code;
} EgGlyphMapEntry;

_Static_assert(sizeof(EgGlyphMapEntry) == 6, "EgGlyphMapEntry must be 6 bytes");

extern s32 g_egequip_default_state_id;
extern EgGlobalFlagBlock g_egcore_hud_overlay;
extern EgMemCardContext g_egutil_card_state;
extern s32 g_egutil_mc_error_code;
extern EgFadeSlot g_egcombat_render_slots[];
extern u32 g_egcombat_queue_x_offsets[];
extern u32 g_egcombat_queue_offsets[];
extern const EgSubsystemLookupBlob *g_egactor_group_table;
extern const EgLookupItemState g_egactor_slot_entries[];
extern const EgRangeCategory g_egworld_sound_banks[];
extern const EgGlyphOverrideEntry g_eganim_ascii_map[];
extern const EgGlyphMapEntry *g_eganim_id_map_table;

s32 Equip_GetSlotAttribute(const EgEquipOwner *owner, const u32 *flag_bits, s32 slot_kind);
u32 GlobalFlag_TestBitMask(s32 bit_index);
s32 MemCard_MapSyncStatus(s32 status_code);
s32 FadeSlot_Allocate(u32 channel_id, u32 fade_mode, u32 duration);
void MemCard_SetErrorState(s32 status_code);
s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number);
s32 RangeRule_CheckValue(u32 category_id, s32 group_id, s32 test_value);
const u8 *Font_DecodeNextGlyph(const u8 *text, u16 *out_glyph_id);

#endif /* SUBSYSTEMS_H */
