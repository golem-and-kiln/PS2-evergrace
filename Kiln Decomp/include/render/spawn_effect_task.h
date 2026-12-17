#ifndef EG_RENDER_SPAWN_EFFECT_TASK_H
#define EG_RENDER_SPAWN_EFFECT_TASK_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EGRENDER_W7_ENTITY_COUNT 350
#define EGRENDER_W7_RENDER_SLOT_COUNT 80
#define EGRENDER_W7_WORK_BUFFER_COUNT 128
#define EGRENDER_W7_PARTICLE_COUNT 256

typedef void (*EgRenderW7TaskCallback)(void);

typedef struct EgRenderW7Vec3 {
    f32 x;
    f32 y;
    f32 z;
} EgRenderW7Vec3;

typedef struct EgRenderW7Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW7Vec4;

typedef struct EgRenderW7EntityData {
    u8 header_byte;
    u8 reserved_01;
    s16 id_02;
} EgRenderW7EntityData;

typedef struct EgRenderW7Entity {
    EgRenderW7Vec4 pos;
    u8 reserved_010[0x100];
    EgRenderW7EntityData *data_ptr;
    u8 reserved_114[0x28];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 kind_141;
    u8 reserved_142[0x04];
    u8 header_byte_146;
    u8 reserved_147[0x69];
} EgRenderW7Entity;

typedef struct EgRenderW7SpawnParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 reserved_03;
    u8 target_id;
    u8 reserved_05[0x07];
    s32 count_a_0c;
    u8 reserved_10[0x1C];
    s32 count_b_2c;
    u8 reserved_30[0x1C];
    s32 count_c_4c;
    u8 reserved_50[0x18];
    s32 record_flag_68;
} EgRenderW7SpawnParam;

typedef struct EgRenderW7TaskSub30 {
    u32 dur_a;
    u32 dur_b;
    u32 dur_c;
    u32 state_0c;
    EgRenderW7EntityData *data_ptr;
    u32 val_14;
    u8 reserved_18[0x08];
    u32 val_20;
    s32 val_24;
    u8 reserved_28[0x08];
    EgRenderW7Vec4 saved_pos;
} EgRenderW7TaskSub30;

typedef struct EgRenderW7Task {
    EgRenderW7TaskCallback callback;
    u8 reserved_04[0x04];
    s16 slot_index;
    u8 reserved_0a[0x02];
    s32 work_buf_index;
    const EgRenderW7SpawnParam *param_ptr;
    u32 state_14;
    EgRenderW7Entity *source_ptr;
    s32 active_id;
    s32 state_20;
    s8 phase_stopped_24;
    u8 trail_pending_25;
    u8 reserved_26;
    u8 reset_flag_27;
    u8 reserved_28[0x04];
    u32 kind_2c;
    EgRenderW7TaskSub30 sub30;
    u8 reserved_70[0x2D0];
    u8 chained_active_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
} EgRenderW7Task;

typedef struct EgRenderW7RenderSlot {
    u8 reserved_00;
    u8 flags_01;
    s16 slot_id;
    u8 reserved_04[0x3C];
} EgRenderW7RenderSlot;

typedef struct EgRenderW7WorkBuffer {
    u8 data[0x7FF];
    u8 in_use;
} EgRenderW7WorkBuffer;

typedef struct EgRenderW7ModelSpec {
    u8 reserved_00[0xB4];
    u8 pad_b4;
    u8 skip_record_flag_b5;
    u8 reserved_b6[0x3A];
} EgRenderW7ModelSpec;

typedef struct EgRenderW7EffectEntry {
    u8 data[0x40];
} EgRenderW7EffectEntry;

typedef struct EgRenderW7ParticleSlot {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved_0c[0x24];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 reserved_3c[0xD0];
    f32 alpha_10c;
    EgRenderW7EffectEntry *effect_ptr;
    u8 reserved_114[0x2B];
    u8 mode_param_13f;
    u8 reserved_140[0x10];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 reserved_15c[0x04];
    EgRenderW7EntityData *owner_data;
    s16 active_164;
    u8 reserved_166[0x0A];
} EgRenderW7ParticleSlot;

typedef struct EgRenderW7AmbientParticle {
    EgRenderW7Vec3 pos;
    u8 reserved_0c[0x08];
    f32 angle_14;
    u8 reserved_18[0x08];
    f32 speed_20;
    s32 timer_24;
} EgRenderW7AmbientParticle;

typedef struct EgRenderW7EnvMatrices {
    u8 reserved_00[0xC0];
    f32 pos_x_c0;
    f32 pos_y_c4;
    f32 pos_z_c8;
    u8 reserved_cc[0x08];
    f32 yaw_d4;
} EgRenderW7EnvMatrices;

static inline f32 eg_render_w7_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

extern EgRenderW7Entity g_egmenu_task_entities[EGRENDER_W7_ENTITY_COUNT];
extern EgRenderW7Task g_egmenu_tasks[EGRENDER_W7_ENTITY_COUNT];
extern s8 g_egactor_lookup_table_b[EGRENDER_W7_RENDER_SLOT_COUNT];
extern EgRenderW7RenderSlot *g_egscript_render_slot_pool;
extern EgRenderW7WorkBuffer g_egmenu_work_buffers[EGRENDER_W7_WORK_BUFFER_COUNT];
extern EgRenderW7ModelSpec g_egcore_model_specs[];
extern EgRenderW7ParticleSlot g_egrender_particles[EGRENDER_W7_PARTICLE_COUNT];
extern EgRenderW7EffectEntry g_egrender_w7_effect_table[];
extern EgRenderW7EnvMatrices g_egfield_env_matrices;
extern EgRenderW7Vec4 g_egmenu_fx_zero_vec;
extern EgRenderW7Vec4 g_egrender_w7_default_scale_vec;

extern void *g_egcore_draw_slice_cursor;
extern s32 g_egequip_default_state_id;
extern s32 g_egequip_reward_table;

extern f32 g_egrender_w7_angle_limit_a;
extern f32 g_egrender_w7_angle_wrap_a;
extern f32 g_egrender_w7_angle_limit_b;
extern f32 g_egrender_w7_angle_limit_c;
extern f32 g_egrender_w7_angle_wrap_b;
extern f32 g_egrender_w7_angle_wrap_c;
extern f32 g_egrender_w7_ambient_max_speed;
extern f32 g_egrender_w7_ambient_angle_bias;
extern f32 g_egrender_w7_particle_param_scale;
extern f32 g_egrender_w7_particle_vel_scale;
extern f32 g_egrender_w7_particle_size_jitter;

extern s32 rand(void);
extern f32 CRT__cosf(f32 angle);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgWorld_StepVec3Towards(const EgRenderW7Vec3 *target, EgRenderW7Vec3 *current, f32 step);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgEquip_SetEntityRecordFlags(EgRenderW7Entity *entity, u8 primary_flag, u8 secondary_flag);
extern void EgCore_UpdateModelMatrixAndQuad(EgRenderW7Entity *model_unit);
extern void EgCore_InitEntitySlot(EgRenderW7Entity *slot, EgRenderW7RenderSlot *entry, s32 mode, EgRenderW7Vec4 *pos, EgRenderW7Vec4 *rot, EgRenderW7Vec4 *scale);
extern void EgActor_UpdateAttachedBeamEffect(void);

s32 EgRender_SpawnEffectTask(void *unused0, void *unused1, const EgRenderW7SpawnParam *param, EgRenderW7Entity *source_entity);
void EgRender_UpdateAmbientParticle(EgRenderW7AmbientParticle *particle);
void EgRender_SpawnEffectParticles(EgRenderW7Entity *actor, const EgRenderW7Vec3 *pos, s32 count, s32 effect_idx, s32 mode_param, f32 scale, f32 param);

#endif /* EG_RENDER_SPAWN_EFFECT_TASK_H */
