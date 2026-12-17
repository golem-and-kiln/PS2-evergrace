#ifndef EG_FIELD_PLAYER_DISPATCH_STATE_H
#define EG_FIELD_PLAYER_DISPATCH_STATE_H

#include "common.h"

#define EGFIELD_W11_STATE_HANDLER_COUNT 16

typedef s32 (*EgFieldW11StateHandlerFn)(s32 state_id);

typedef struct EgFieldW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW11Vec4;

typedef struct EgFieldW11Actor {
    EgFieldW11Vec4 pos;
    u8 reserved_10[0x14];
    f32 rot_y;
    u8 reserved_28[0x17C];
    f32 probe_y_1a4;
} EgFieldW11Actor;

typedef struct EgFieldW11PlayerStatus {
    u8 reserved_00[3];
    u8 slope_reset_flag_03;
    u8 reserved_04[0x0D];
    u8 hit_mode_11;
    u8 reserved_12[0x2E];
    u8 action_mode_40;
    u8 reserved_41[3];
    f32 scatter_angle_44;
    f32 facing_yaw_48;
    u32 reserved_4c;
    f32 step_speed_50;
    u8 reserved_54[0x1C];
    s8 queue_idx_70;
    u8 reserved_71[2];
    s8 queue_state_73;
    u8 reserved_74;
    u8 skill_cancel_flag_75;
} EgFieldW11PlayerStatus;

/* Canonical globals */
extern s32 g_egcore_overlay_locked;
extern EgFieldW11PlayerStatus g_egfield_player_status;
extern EgFieldW11Actor g_egfield_spawn_pos;

/* New Wave 11 globals */
extern EgFieldW11StateHandlerFn g_egfield_w11_state_handler_table[EGFIELD_W11_STATE_HANDLER_COUNT];
extern f32 g_egfield_w11_turn_lerp_ratio;
extern f32 g_egfield_w11_turn_min_step;

/* Canonical callees */
extern void EgField_ApplyRootMotion(EgFieldW11Actor *actor);
extern s32 EgWorld_LerpStepWrappedAngle(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step);
extern f32 EgUtil_WrapAngle(f32 angle);

/* Lifted functions */
void EgField_DispatchPlayerStateAndRootMotion(s32 state_id);
void EgField_UpdatePausedPlayerIdle(void);

#endif /* EG_FIELD_PLAYER_DISPATCH_STATE_H */
