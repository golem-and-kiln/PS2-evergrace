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

typedef struct EgScriptSideSlot {
    u8 status;
    u8 detail[7];
} EgScriptSideSlot;

typedef struct EgScriptSystemControl {
    u32 active_side_flags;
    u8 body_bytes[0x7F];
    EgScriptSideSlot side_slots[2];
} EgScriptSystemControl;

typedef struct EgScriptPartyStatus {
    u8 header_bytes[0x13];
    u8 side_lock[2];
} EgScriptPartyStatus;

extern EgScriptOverlayConfig g_egscript_overlay_config;
extern s8 g_egscript_slot_tags[80];
extern EgScriptCombatEffectSlot g_egscript_combat_effect_slots[4];
extern u8 g_egscript_gs_upload_state;
extern s32 g_egscript_gs_upload_pending;
extern EgScriptRenderBufferConfig g_egscript_render_buffer_config;
extern u32 g_egscript_primary_heap_cursor;
extern u32 g_egscript_secondary_heap_cursor;
extern EgScriptRenderSlot *g_egscript_render_slot_pool;
extern EgScriptSystemControl g_egscript_system_control;
extern EgScriptPartyStatus g_egscript_party_status;

extern s32 func_0014DD00(s32 side_flag, s32 limit);
extern s32 func_0014DDA8(s32 side_flag, s32 limit, s32 current_index, s32 direction);
extern void func_001524A0(s32 wait_mode);
extern void func_00163620(void);
extern void func_0016D210(s32 event_type, s32 status_code, s32 side_flag);
extern void func_0016D528(s32 trigger_flag);
extern void func_001B0418(void *slot_buffer, s32 word_count);
extern u32 func_001B05D8(u32 address, s32 alignment);
extern s32 func_001B0790(s32 channel);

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
