#ifndef EG_SCRIPT_SLOT_STATE_TAG_H
#define EG_SCRIPT_SLOT_STATE_TAG_H

#include "common.h"

typedef struct EgScriptOverlayConfig {
    u8 reserved_header[0x10];
    u8 is_active;
    u8 reserved_pad[7];
    u64 frame_capacity;
    f32 primary_red;
    f32 primary_green;
    f32 primary_blue;
    f32 primary_alpha;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 scale_w;
    f32 secondary_red;
    f32 secondary_green;
    f32 secondary_blue;
    f32 secondary_alpha;
} EgScriptOverlayConfig;

typedef struct EgScriptCombatEffectSlot {
    u8 active;
    u8 payload[19];
} EgScriptCombatEffectSlot;

typedef struct EgScriptRenderBufferConfig {
    u32 mode_flags;
    s8 active_slot;
    u8 is_enabled;
    u16 reserved_flags;
    u32 primary_buffer_addr;
    u32 secondary_buffer_addr;
} EgScriptRenderBufferConfig;

typedef struct EgScriptRenderSlot {
    u32 words[16];
} EgScriptRenderSlot;

typedef struct EgScriptTargetCursor {
    u8 header_bytes[0x19];
    u8 current_index;
    u8 reserved_1a;
    u8 step_count;
    u8 reset_flag;
    u8 trailing_pad[3];
} EgScriptTargetCursor;

typedef struct EgScriptTargetEntity {
    u8 prefix_bytes[0x448];
    EgScriptTargetCursor target_cursor;
} EgScriptTargetEntity;

typedef struct EgScriptSideSlotData {
    u8 category_slots[5];
    u8 reserved_05[2];
    u8 equipped_item_id;
} EgScriptSideSlotData;

typedef struct EgScriptPartyState {
    u32 active_side;
    u8 reserved_04[0x78];
    EgScriptSideSlotData side_slots[2];
} EgScriptPartyState;

typedef struct EgScriptPartyStatus {
    u8 header_bytes[0x13];
    u8 side_lock[2];
} EgScriptPartyStatus;

extern EgScriptOverlayConfig g_egscript_overlay_config;
extern s8 g_egactor_lookup_table_b[80];
extern EgScriptCombatEffectSlot g_egscript_combat_effect_slots[4];
extern u8 g_egscript_gs_upload_state;
extern s32 g_egscript_gs_upload_pending;
extern EgScriptRenderBufferConfig g_egscript_render_buffer_config;
extern u32 g_egcore_draw_pool_cursor;
extern u32 g_egcore_draw_slice_cursor;
extern EgScriptRenderSlot *g_egscript_render_slot_pool;
extern EgScriptPartyState g_egcore_party_status;
extern EgScriptPartyStatus g_egcore_hud_overlay;

extern s32 EgActor_FindSlotResult(s32 side_flag, s32 limit);
extern s32 EgScript_StepActiveSlotItemId(s32 side_flag, s32 limit, s32 current_index, s32 direction);
extern void EgMenu_DrawTransitionScreen(s32 wait_mode);
extern void EgMenu_ResetPlayerRigEffects(void);
extern void FadeSlot_Allocate(s32 event_type, s32 status_code, s32 side_flag);
extern void EgCombat_UpdateAllRenderSlots(s32 trigger_flag);
extern void Memory_ZeroWords(void *slot_buffer, s32 word_count);
extern u32 Memory_AlignUp(u32 address, s32 alignment);
extern s32 EgUtil_PollCdStream(s32 channel);

void EgScript_InitOverlayState(s32 show_alpha);
s32 EgScript_AllocSlotTag(s32 tag);
void EgScript_ResetCombatEffectSlots(void);
void EgScript_ResetGsUploadState(void);
void EgScript_InitRenderBuffers(s32 is_enabled);
void EgScript_FreeSlotTag(s32 tag);
void EgScript_ScanMinimumSlot(EgScriptTargetEntity *entity);
void EgScript_TriggerSideCompletion(void);
void EgScript_WaitUntilReady(s32 wait_mode);

#endif /* EG_SCRIPT_SLOT_STATE_TAG_H */
