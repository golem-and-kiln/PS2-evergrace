#ifndef EG_AI_STATE_ATTACK_MOVE_H
#define EG_AI_STATE_ATTACK_MOVE_H

#include "common.h"

typedef struct EgAiW7AnimState {
    u8 pad_00[0x04];
    u8 anim_id;
    u8 pad_05;
    u16 frame;
    u16 end_frame;
} EgAiW7AnimState;

typedef struct EgAiW7Config {
    u8 pad_00[0x78];
    f32 turn_rate;
} EgAiW7Config;

typedef struct EgAiW7Params {
    u8 pad_00[0x02];
    s16 item_id;
    u8 pad_04[0x20];
    EgAiW7Config *config;
} EgAiW7Params;

typedef union EgAiW7SlotOrGround {
    f32 ground_y;
    u8 flag_1a4;
} EgAiW7SlotOrGround;

typedef struct EgAiW7Actor {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x14];
    f32 equip_scale;
    f32 yaw;
    u8 pad_28[0xE8];
    EgAiW7Params *params;
    u8 pad_114[0x04];
    EgAiW7AnimState *anim;
    u8 pad_11c[0x84];
    u8 flag_1a0;
    u8 pad_1a1;
    u8 flag_1a2;
    u8 flag_1a3;
    EgAiW7SlotOrGround u_1a4;
    s32 val_1a8;
} EgAiW7Actor;

typedef struct EgAiW7State {
    u8 pad_00[0x09];
    u8 anim_id;
    u8 pad_0a[0x0A];
    f32 target_yaw;
    u8 pad_18[0x4E];
    u8 step_sub;
    u8 step;
    u8 pad_68[0x74];
    s32 action_timer;
    f32 move_angle;
    f32 step_height;
} EgAiW7State;

typedef struct EgAiW7ActorSlotEntry {
    u32 flags;
    u32 extra;
} EgAiW7ActorSlotEntry;

typedef struct EgAiW7SpawnPos {
    u8 pad_00[0x24];
    f32 yaw;
} EgAiW7SpawnPos;

typedef struct EgAiW7InvBlock {
    u8 cat_a;
    u8 cat_b;
    u8 slot_group;
    u8 variant_kind;
    u8 pad_04[0x21];
    u8 unlock_flag;
    u8 pad_26[0x2E];
    u16 offset_a;
    u16 offset_b;
    u32 ptr_a_addr;
    u32 ptr_b_addr;
} EgAiW7InvBlock;

typedef struct EgAiW7GsTexHeader {
    u32 pad_00;
} EgAiW7GsTexHeader;

/* External canonical globals (from symbol_addrs.txt) */
extern f32 g_egcore_hud_default_scale;
extern EgAiW7SpawnPos g_egfield_spawn_pos;
extern u8 *g_egactor_group_table;
extern EgAiW7ActorSlotEntry g_egactor_slot_entries[];
extern u8 *g_eganim_id_map_table;
extern u32 g_eganim_slot_list[];
extern EgAiW7InvBlock *g_egscript_inventory_blocks[];
extern u8 *g_eganim_w6_grid_sprite_bank;
extern u8 *g_egfield_w7_equip_mesh_table_ptr;

/* New Wave 7 globals */
extern f32 g_egai_w7_dash_turn_scale_a;       /* 0x0032AB00 */
extern f32 g_egai_w7_dash_turn_scale_b;       /* 0x0032AB04 */
extern f32 g_egai_w7_strafe_turn_scale;       /* 0x0032AD34 */
extern f32 g_egai_w7_strafe_turn_max;         /* 0x0032AD38 */
extern f32 g_egai_w7_strafe_turn_min;         /* 0x0032AD3C */
extern f32 g_egai_w7_strafe_angle_left;       /* 0x0032AD40 */
extern f32 g_egai_w7_strafe_angle_right;      /* 0x0032AD44 */
extern f32 g_egai_w7_jump_turn_scale_a;       /* 0x0032AD7C */
extern f32 g_egai_w7_jump_turn_min_a;         /* 0x0032AD80 */
extern f32 g_egai_w7_jump_turn_max_a;         /* 0x0032AD84 */
extern f32 g_egai_w7_jump_turn_scale_b;       /* 0x0032AD88 */
extern f32 g_egai_w7_jump_turn_min_b;         /* 0x0032AD8C */
extern f32 g_egai_w7_jump_turn_max_b;         /* 0x0032AD90 */
extern f32 g_egai_w7_lunge_turn_scale_a;      /* 0x0032AD94 */
extern f32 g_egai_w7_lunge_turn_min_a;        /* 0x0032AD98 */
extern f32 g_egai_w7_lunge_turn_max_a;        /* 0x0032AD9C */
extern f32 g_egai_w7_lunge_turn_scale_b;      /* 0x0032ADA0 */
extern f32 g_egai_w7_lunge_turn_min_b;        /* 0x0032ADA4 */
extern f32 g_egai_w7_lunge_turn_max_b;        /* 0x0032ADA8 */
extern f32 g_egai_w7_circle_angle_bias;       /* 0x0032AE30 */
extern f32 g_egai_w7_circle_pos_thresh;       /* 0x0032AE34 */
extern f32 g_egai_w7_circle_turn_scale_a;     /* 0x0032AE38 */
extern f32 g_egai_w7_circle_angle_off_a;      /* 0x0032AE3C */
extern f32 g_egai_w7_circle_neg_thresh;       /* 0x0032AE40 */
extern f32 g_egai_w7_circle_turn_scale_b;     /* 0x0032AE44 */
extern f32 g_egai_w7_circle_angle_off_b;      /* 0x0032AE48 */
extern f32 g_egai_w7_equip_default_scale;     /* 0x0032B018 */
extern u8 *g_egai_w7_stage_data_buf_ptr;      /* 0x0032B3A8 */
extern u8 *g_egai_w7_stage_table_a_ptr;       /* 0x0032B420 */
extern u8 *g_egai_w7_stage_table_b_ptr;       /* 0x0032B424 */
extern u8 *g_egai_w7_stage_item_blob_ptr;     /* 0x0032B45C */

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern s32 EgField_UpdateEntityAnim(EgAiW7Actor *actor, s32 anim_id, s32 step_param);
extern s32 EgField_UpdateEntityAnimAlt(EgAiW7Actor *actor, s32 anim_id, s32 step_param);
extern void *EgField_UploadTexClut(EgAiW7GsTexHeader *tex_header);
extern s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgWorld_LerpStepWrappedAngleClamped(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step, f32 max_step);
extern s32 EgUtil_PollCdStream(s32 wait_until_done);
extern f32 func_001B0380(f32 angle_a, f32 angle_b);
extern void func_001B06B8(s32 channel, u32 buffer_addr, s32 mode, s32 transfer_size);

/* Inline offset and cast helpers for Readability Gate */
static inline u32 egai_w7_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egai_w7_read_u32(const u8 *ptr) {
    return *(const u32 *)(const void *)ptr;
}

static inline s16 egai_w7_read_s16(const u8 *ptr) {
    return *(const s16 *)(const void *)ptr;
}

static inline EgAiW7InvBlock *egai_w7_to_inv_block(u8 *ptr) {
    return (EgAiW7InvBlock *)(void *)ptr;
}

static inline EgAiW7GsTexHeader *egai_w7_to_tex_header(u8 *ptr) {
    return (EgAiW7GsTexHeader *)(void *)ptr;
}

/* Lifted Wave 7 functions */
void EgAi_UpdateDashAttackState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_UpdateChargeAttackState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_UpdateStrafeMoveState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_UpdateJumpAttackState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_UpdateLungeAttackState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_UpdateCircleMoveState(EgAiW7Actor *actor, EgAiW7State *state);
void EgAi_InitEquipItemInstance(EgAiW7Actor *actor);
s32 EgAi_UpdateSlotEntryCount(s32 item_id, s32 value, s32 mode);
void EgAi_LoadAndInitStageTables(void);

#endif /* EG_AI_STATE_ATTACK_MOVE_H */
