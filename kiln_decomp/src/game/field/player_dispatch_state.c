#include "field/player_dispatch_state.h"

void EgField_DispatchPlayerStateAndRootMotion(s32 state_id) {
    f32 wrapped_yaw;
    EgFieldW11StateHandlerFn handler;
    s32 next_state;

    if (g_egcore_overlay_locked != 0) {
        EgField_ApplyRootMotion(&g_egfield_spawn_pos);
        return;
    }

    EgWorld_LerpStepWrappedAngle(
        &g_egfield_player_status.facing_yaw_48,
        g_egfield_player_status.scatter_angle_44,
        g_egfield_w11_turn_lerp_ratio,
        g_egfield_w11_turn_min_step);
    wrapped_yaw = EgUtil_WrapAngle(g_egfield_player_status.facing_yaw_48);

    handler = g_egfield_w11_state_handler_table[state_id];
    g_egfield_player_status.slope_reset_flag_03 = 0U;
    g_egfield_player_status.hit_mode_11 = 0U;
    g_egfield_spawn_pos.rot_y = wrapped_yaw;
    next_state = handler(state_id);

    g_egfield_player_status.action_mode_40 = (u8)next_state;
    EgField_ApplyRootMotion(&g_egfield_spawn_pos);
}

void EgField_UpdatePausedPlayerIdle(void) {
    EgFieldW11StateHandlerFn idle_handler = g_egfield_w11_state_handler_table[0];

    g_egfield_spawn_pos.pos.y = g_egfield_spawn_pos.probe_y_1a4;
    g_egfield_player_status.queue_state_73 = -1;
    g_egfield_player_status.skill_cancel_flag_75 = 0U;
    g_egfield_player_status.action_mode_40 = 0U;
    g_egfield_player_status.step_speed_50 = 0.0f;
    g_egfield_player_status.queue_idx_70 = -1;
    idle_handler(0);
}
