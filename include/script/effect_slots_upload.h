#ifndef EG_SCRIPT_EFFECT_SLOTS_UPLOAD_H
#define EG_SCRIPT_EFFECT_SLOTS_UPLOAD_H

#include "common.h"
#include "script/select_slot_upload.h"

typedef struct EgScriptWindGustSlot {
    u8 active;
    u8 reserved_pad[3];
    f32 intensity;
    f32 target_value;
    f32 velocity;
    f32 scaled_intensity;
} EgScriptWindGustSlot;

typedef struct EgScriptVramTexPacket {
    u32 data_size;
    u32 reserved_04;
    u32 reserved_08;
    u32 reserved_0c;
    u64 tex_descriptor;
} EgScriptVramTexPacket;

typedef struct EgScriptGsPacketTable {
    u64 primary_entry;
    u64 secondary_entry;
} EgScriptGsPacketTable;

typedef struct EgScriptRenderContext {
    u32 words[16];
} EgScriptRenderContext;

extern f32 g_egscript_wind_pos_scale;
extern f32 g_egscript_wind_pos_threshold;
extern f32 g_egscript_wind_neg_scale;
extern f32 g_egscript_wind_neg_threshold;
extern f32 g_egscript_wind_pos_accel;
extern f32 g_egscript_wind_neg_accel;
extern f32 g_egscript_wind_vel_min;
extern f32 g_egscript_wind_vel_max;
extern f32 g_egscript_wind_idle_target;
extern f32 g_egscript_wind_idle_min;
extern f32 g_egscript_wind_idle_max;
extern f32 g_egscript_wind_blend_min;
extern f32 g_egscript_wind_blend_max;
extern f32 g_egscript_wind_decay_step;
extern f32 g_egscript_wind_output_scale;

extern EgScriptGsPacketTable g_egscript_gs_packet_table;
extern u32 g_egscript_active_tex_packet;
extern EgScriptRenderContext g_egscript_render_ctx_a;
extern EgScriptRenderContext g_egscript_render_ctx_b;
extern EgScriptRenderContext g_egscript_render_ctx_c;
extern u32 g_egscript_vram_extra_texture_handle;

extern s32 rand(void);
extern void EgWorld_StepFloatTowards(f32 *current_value, f32 target_value, f32 step);
extern void EgWorld_LerpStepFloatTowards(f32 *velocity, f32 target_vel, f32 min_step, f32 max_step);
extern s32 EgWorld_LerpStepFloatClamped(
    f32 *current_value,
    f32 target_value,
    f32 min_delta,
    f32 max_delta,
    f32 velocity
);
extern void EgCore_InitDrawSlot(EgScriptRenderContext *ctx, s32 mode, s32 param_a, s32 param_b);
extern void EgWorld_ReloadSoundHandleBank(u64 *entry_ptr, u32 buffer_addr, u32 tag);
extern void EgWorld_PollAndReleaseActiveVoice(s32 channel);

void EgScript_UpdateCombatEffectSlots(void);
void EgScript_UploadSceneVramResources(void);

#endif /* EG_SCRIPT_EFFECT_SLOTS_UPLOAD_H */
