#ifndef ENGINE_HELPERS_H
#define ENGINE_HELPERS_H

#include "common.h"

#define EG_EE_D2_CHCR (*(volatile u32 *)(u64)0x1000A000U)
#define EG_EE_D2_MADR (*(volatile u32 *)(u64)0x1000A010U)
#define EG_EE_D2_QWC (*(volatile u32 *)(u64)0x1000A020U)
#define EG_EE_D2_TADR (*(volatile u32 *)(u64)0x1000A030U)
#define EG_EE_DMAC_STR_BIT 0x00000100U
#define EG_EE_GIF_CHCR_CHAIN_START 0x00000105U
#define EG_EE_SPR_ADDR_MASK 0x7FFFFFFFU
#define EG_EE_SPR_ADDR_BIT 0x80000000U

#define EG_ENTITY_SLOT_COUNT 0x15EU
#define EG_INVALID_SUB_SLOT 0xFFU
#define EG_POOL_SLOT_COUNT 0x400U
#define EG_ACTIVE_VOICE_COUNT 32U
#define EG_STRING_TABLE_COUNT 45U
#define EG_ASYNC_MAX_MODE 3U
#define EG_ASYNC_MAX_SUB_MODE 5U

typedef void (*EgTaskCallback)(void);

typedef struct EgEntitySlot {
    u8 reserved_000[0x110];
    u32 active_flag;
    u8 reserved_114[0x32];
    u8 status_flag;
    u8 reserved_147[0x69];
} EgEntitySlot;

_Static_assert(sizeof(EgEntitySlot) == 0x1B0, "EgEntitySlot must be 432 bytes");

typedef struct EgEntityControl {
    u32 control_state_00;
    u32 reserved_04[2];
    u32 sub_slot_index;
    u32 reserved_10[2];
    u32 control_flags_18;
    s32 timer_current;
    s32 timer_previous;
    u8 phase_flag_24;
    u8 action_done_25;
    u8 reset_pending;
    u8 reset_flag_27;
    u8 reserved_28[0x318];
    u8 chained_active_340;
    u8 reserved_341[0x0F];
} EgEntityControl;

_Static_assert(sizeof(EgEntityControl) == 0x350, "EgEntityControl must be 848 bytes");

typedef struct EgEntitySubBuffer {
    u8 reserved_000[0x7FF];
    u8 active_byte;
} EgEntitySubBuffer;

_Static_assert(sizeof(EgEntitySubBuffer) == 0x800, "EgEntitySubBuffer must be 2048 bytes");

typedef struct EgPoolSlotAlpha {
    u32 slot_header_00;
    u8 reserved_04;
    s8 in_use;
    u8 slot_mode_06;
    u8 slot_active_07;
    u8 reserved_08[0xF8];
} EgPoolSlotAlpha;

_Static_assert(sizeof(EgPoolSlotAlpha) == 0x100, "EgPoolSlotAlpha must be 256 bytes");

typedef struct EgPoolSlotBeta {
    u32 slot_header_00;
    u32 slot_param_04;
    u8 reserved_08;
    s8 in_use;
    u8 slot_mode_0a;
    u8 slot_active_0b;
    u8 reserved_0c[0xF4];
} EgPoolSlotBeta;

_Static_assert(sizeof(EgPoolSlotBeta) == 0x100, "EgPoolSlotBeta must be 256 bytes");

typedef struct EgActiveVoiceEntry {
    u8 is_active;
    u8 reserved_01;
    u16 entry_id;
    u8 reserved_04[0x4DC];
} EgActiveVoiceEntry;

_Static_assert(sizeof(EgActiveVoiceEntry) == 0x4E0, "EgActiveVoiceEntry must be 1248 bytes");

typedef struct EgPackedLookupGroup {
    u32 entries[10];
} EgPackedLookupGroup;

_Static_assert(sizeof(EgPackedLookupGroup) == 0x28, "EgPackedLookupGroup must be 40 bytes");

typedef union EgPackedLookupBlob {
    EgPackedLookupGroup groups[256];
    u8 bytes[0x10000];
} EgPackedLookupBlob;

typedef struct EgTaskNode {
    EgTaskCallback update_fn;
    u32 reserved_04[3];
    u32 current_x;
    u32 current_y;
    u32 current_z;
    u32 reserved_1c;
    u32 initial_x;
    u32 initial_y;
    u32 initial_z;
    u32 reserved_2c[5];
    u32 state_flag;
} EgTaskNode;

typedef struct EgAsyncRequestState {
    u8 reserved_00[0x80];
    u32 mode;
    u32 sub_mode;
    u32 is_busy;
    s32 result_code;
} EgAsyncRequestState;

_Static_assert(sizeof(EgAsyncRequestState) == 0x90, "EgAsyncRequestState must be 144 bytes");

extern EgEntitySlot g_egmenu_task_entities[];
extern EgEntityControl g_egmenu_tasks[];
extern EgEntitySubBuffer g_egmenu_work_buffers[];
extern s32 g_egequip_default_state_id;
extern u32 g_egboot_gif_default_tag[];
extern u32 g_egboot_gif_default_chain[];
extern EgPoolSlotAlpha *g_egworld_record_pool;
extern EgPoolSlotBeta *g_egcombat_slot_pool;
extern u32 g_egworld_save_chunk_b[][8];
extern EgActiveVoiceEntry g_egrender_command_slots[];
extern const EgPackedLookupBlob *g_egactor_group_table;
extern const char g_egutil_empty_string[];
extern const char g_egutil_string_table[];
extern EgAsyncRequestState g_egutil_card_state;

extern void EgWorld_StepFadeIn(void);

void Entity_ResetSlot(u32 slot_index);
void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
EgPoolSlotAlpha *PoolAlpha_AllocSlot(void);
s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
s32 ActiveVoice_IsPresent(s32 target_id);
EgPoolSlotBeta *PoolBeta_AllocSlot(void);
void GifDma_SendDefaultChain(void);
s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
void TaskNode_ResetTransform(EgTaskNode *task);
const char *StringTable_GetEntry(s32 category, s32 string_index);
void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
s32 AsyncRequest_Submit(u32 mode, u32 sub_mode);

#endif /* ENGINE_HELPERS_H */
