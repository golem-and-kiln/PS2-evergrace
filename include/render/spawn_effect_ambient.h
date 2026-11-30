#ifndef EG_RENDER_SPAWN_EFFECT_AMBIENT_H
#define EG_RENDER_SPAWN_EFFECT_AMBIENT_H

#include "common.h"
#include <stdint.h>
#include <string.h>

#define EGRENDER_W11_ENTITY_COUNT 350
#define EGRENDER_W11_EQUIP_SLOT_COUNT 10
#define EGRENDER_W11_AMBIENT_SLOT_COUNT 10
#define EGRENDER_W11_AMBIENT_PASS_COUNT 5

struct EgRenderW11Entity;
struct EgRenderW11Task;

typedef void (*EgRenderW11TaskCallback)(struct EgRenderW11Entity *entity, struct EgRenderW11Task *task);

typedef struct EgRenderW11Vec3 {
    f32 x;
    f32 y;
    f32 z;
} EgRenderW11Vec3;

typedef struct EgRenderW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW11Vec4;

typedef struct EgRenderW11Vec4i {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgRenderW11Vec4i;

typedef struct EgRenderW11ColorI4 {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
} EgRenderW11ColorI4;

typedef struct EgRenderW11Mat44 {
    EgRenderW11Vec4 cols[4];
} EgRenderW11Mat44;

typedef struct EgRenderW11GifQword {
    u64 lo;
    u64 hi;
} EgRenderW11GifQword;

typedef struct EgRenderW11ModelInfo {
    u8 *bone_table;
    u8 kind_byte;
    u8 reserved_05[0x03];
} EgRenderW11ModelInfo;

typedef struct EgRenderW11EntitySub24 {
    u8 reserved_00[0x12];
    u8 emit_mode_12;
    u8 emit_mode_13;
} EgRenderW11EntitySub24;

typedef struct EgRenderW11EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id_02;
    u8 reserved_04[0x20];
    EgRenderW11EntitySub24 *sub_24;
} EgRenderW11EntityData;

typedef struct EgRenderW11Entity {
    EgRenderW11Vec4 pos;
    EgRenderW11Vec4 prev_pos;
    EgRenderW11Vec4 rot;
    EgRenderW11Vec4 scale;
    u8 reserved_040[0xC0];
    EgRenderW11Vec4 color;
    EgRenderW11EntityData *data_ptr;
    u32 reserved_114;
    EgRenderW11ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142;
    u8 flag_143;
    u8 reserved_144[0x02];
    u8 anim_frame;
    u8 reserved_147[0x09];
    u16 flag_150;
    u8 reserved_152[0x0E];
    EgRenderW11Vec4 pos_160;
    u8 reserved_170[0x40];
} EgRenderW11Entity;

typedef struct EgRenderW11LinkNode {
    u8 reserved_000[0x1F0];
    s16 flag_1f0;
    u8 reserved_1f2[0x02];
} EgRenderW11LinkNode;

typedef struct EgRenderW11SpecialEntity {
    EgRenderW11Entity base;
    u8 reserved_1b0[0x40];
    u8 state_1f0;
    u8 bone_idx_1f1;
    u8 reserved_1f2[0x02];
    EgRenderW11LinkNode *link_1f4;
    f32 fall_vel_1f8;
    f32 angle_diff_1fc;
    u8 entry_count_200;
    u8 reserved_201[0x03];
    f32 turn_thresh_204;
    f32 timer_208;
    u32 reserved_20c;
    f32 heading_history[16];
} EgRenderW11SpecialEntity;

typedef struct EgRenderW11EquipSlot {
    u8 reserved_000[0x110];
    EgRenderW11EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgRenderW11EquipSlot;

typedef struct EgRenderW11HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x3C];
} EgRenderW11HitEntry;

typedef struct EgRenderW11PhaseParam {
    u8 trigger_flag;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    s32 dur;
    f32 scale_start;
    f32 scale_end;
    f32 alpha_start;
    f32 alpha_step;
    u8 reserved_18[0x08];
} EgRenderW11PhaseParam;

typedef struct EgRenderW11EffectParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 target_id_03;
    u8 render_slot_id;
    u8 rot_mode_byte;
    u8 follow_flag_06;
    u8 anim_step_byte;
    EgRenderW11PhaseParam phases[3];
    f32 param_68;
    f32 param_6c;
    f32 param_70;
    f32 param_74;
    f32 param_78;
    u8 reserved_7c[0x4C];
    u8 hit_trigger_mask;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
    u8 hit_param_ce;
    u8 reserved_cf[0x21];
} EgRenderW11EffectParam;

typedef struct EgRenderW11EmitterPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW11Vec4 owner_pos;
    EgRenderW11Vec4 hit_pos;
    EgRenderW11EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    s16 owner_id_3c;
    u16 reserved_3e;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW11HitEntry *hit_handle;
} EgRenderW11EmitterPayload;

typedef struct EgRenderW11AttachedHitPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW11Vec4 owner_pos;
    EgRenderW11Vec4 hit_pos;
    EgRenderW11EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    u32 hit_param_a;
    u32 hit_param_b;
    u32 reserved_44;
    s16 owner_id_48;
    u16 reserved_4a;
    EgRenderW11HitEntry *hit_handle;
} EgRenderW11AttachedHitPayload;

typedef union EgRenderW11TaskPayload {
    EgRenderW11EmitterPayload emitter;
    EgRenderW11AttachedHitPayload attached_hit;
    u8 raw[0x310];
} EgRenderW11TaskPayload;

typedef struct EgRenderW11Task {
    EgRenderW11TaskCallback callback;
    u8 reserved_04[0x04];
    s16 slot_id;
    s16 sub_slot_0a;
    s32 work_buf_index;
    EgRenderW11EffectParam *param;
    s32 mode;
    EgRenderW11Entity *owner;
    s32 active_id;
    s32 state_20;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 flag_27;
    u8 reserved_28[0x04];
    s32 host_mode;
    EgRenderW11TaskPayload payload;
    u8 flag_340;
    u8 flag_341;
    u8 reserved_342[0x0E];
} EgRenderW11Task;

typedef struct EgRenderW11SlotEntry {
    u8 active;
    u8 kind;
    u8 sub_mode;
    s8 dir_sign;
    u16 reserved_04;
    u16 timer_06;
    f32 rot_speed;
    u32 alpha_0c;
    EgRenderW11Vec4 pos;
    EgRenderW11Vec4 rot;
} EgRenderW11SlotEntry;

typedef struct EgRenderW11SlotPool {
    EgRenderW11Vec4 target_pos;
    EgRenderW11Vec4 dir_angles;
    f32 weight;
    s32 count;
    u8 reserved_28[0x08];
    EgRenderW11SlotEntry entries[EGRENDER_W11_AMBIENT_SLOT_COUNT];
} EgRenderW11SlotPool;

typedef struct EgRenderW11EnvMatrices {
    u8 reserved_00[0xC0];
    f32 pos_x_c0;
    f32 pos_y_c4;
    f32 pos_z_c8;
    u8 reserved_cc[0x04];
    f32 pitch_d0;
    f32 yaw_d4;
} EgRenderW11EnvMatrices;

typedef struct EgRenderW11CameraView {
    EgRenderW11Mat44 view_matrix;
    u8 reserved_40[0x40];
    EgRenderW11Vec4 camera_pos;
} EgRenderW11CameraView;

typedef struct EgRenderW11EffectSlotCfg {
    s32 slot_id;
    s32 param_a;
} EgRenderW11EffectSlotCfg;

typedef struct EgRenderW11GaugeConfig {
    u8 reserved_00[0x60];
    s32 special_effect_id_60;
    EgRenderW11EffectSlotCfg special_effect_slot_64;
} EgRenderW11GaugeConfig;

STATIC_ASSERT(sizeof(EgRenderW11Vec3) == 0x0C, "EgRenderW11Vec3 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11Vec4) == 0x10, "EgRenderW11Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11Vec4i) == 0x10, "EgRenderW11Vec4i size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11ColorI4) == 0x10, "EgRenderW11ColorI4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11Mat44) == 0x40, "EgRenderW11Mat44 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11GifQword) == 0x10, "EgRenderW11GifQword size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11EffectParam) == 0xF0, "EgRenderW11EffectParam size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11SlotEntry) == 0x30, "EgRenderW11SlotEntry size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11SlotPool) == 0x210, "EgRenderW11SlotPool size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11CameraView) == 0x90, "EgRenderW11CameraView size mismatch");
STATIC_ASSERT(sizeof(EgRenderW11GaugeConfig) == 0x6C, "EgRenderW11GaugeConfig size mismatch");

extern u32 *g_egcore_gif_buffers[2];

static inline f32 eg_render_w11_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline u32 eg_render_w11_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline EgRenderW11GifQword *eg_render_w11_gif_qword_buf(u32 idx) {
    return (EgRenderW11GifQword *)(void *)g_egcore_gif_buffers[idx];
}

static inline const EgRenderW11Entity *eg_render_w11_entity_b_at(const u8 *base, s32 index) {
    return (const EgRenderW11Entity *)(const void *)(base + ((u32)index << 9));
}

static inline u8 *eg_render_w11_bone_ptr(const EgRenderW11Entity *entity, u32 part_id) {
    return entity->model_info->bone_table + (part_id * 0xC0u);
}

static inline EgRenderW11Vec3 *eg_render_w11_vec4_as_vec3(EgRenderW11Vec4 *v) {
    return (EgRenderW11Vec3 *)(void *)v;
}

static inline EgRenderW11Vec4 eg_render_w11_vec4_sub_xyz_zero_w(
    EgRenderW11Vec4 a,
    EgRenderW11Vec4 b
) {
    EgRenderW11Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = 0.0f;
    return out;
}

static inline EgRenderW11Vec4 eg_render_w11_vec4_add_xyz(
    EgRenderW11Vec4 a,
    EgRenderW11Vec4 b
) {
    EgRenderW11Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgRenderW11Vec4 eg_render_w11_vec4_abs_xyz(EgRenderW11Vec4 v) {
    EgRenderW11Vec4 out;
    out.x = (v.x < 0.0f) ? -v.x : v.x;
    out.y = (v.y < 0.0f) ? -v.y : v.y;
    out.z = (v.z < 0.0f) ? -v.z : v.z;
    out.w = v.w;
    return out;
}

static inline EgRenderW11Vec4 eg_render_w11_vec4_sq_xyz(EgRenderW11Vec4 v) {
    EgRenderW11Vec4 out;
    out.x = v.x * v.x;
    out.y = v.y * v.y;
    out.z = v.z * v.z;
    out.w = v.w;
    return out;
}

static inline EgRenderW11Vec4 eg_render_w11_mat44_mul_vec4(
    const EgRenderW11Mat44 *m,
    EgRenderW11Vec4 v
) {
    EgRenderW11Vec4 out;
    out.x = (m->cols[0].x * v.x) + (m->cols[1].x * v.y) + (m->cols[2].x * v.z) + (m->cols[3].x * v.w);
    out.y = (m->cols[0].y * v.x) + (m->cols[1].y * v.y) + (m->cols[2].y * v.z) + (m->cols[3].y * v.w);
    out.z = (m->cols[0].z * v.x) + (m->cols[1].z * v.y) + (m->cols[2].z * v.z) + (m->cols[3].z * v.w);
    out.w = (m->cols[0].w * v.x) + (m->cols[1].w * v.y) + (m->cols[2].w * v.z) + (m->cols[3].w * v.w);
    return out;
}

static inline void eg_render_w11_mat44_mul(
    EgRenderW11Mat44 *dst,
    const EgRenderW11Mat44 *a,
    const EgRenderW11Mat44 *b
) {
    s32 col;
    for (col = 0; col < 4; col++) {
        dst->cols[col] = eg_render_w11_mat44_mul_vec4(a, b->cols[col]);
    }
}

static inline EgRenderW11Vec4i eg_render_w11_vec4_project_ftoi4(EgRenderW11Vec4 v) {
    EgRenderW11Vec4i out;
    f32 q = 1.0f / v.w;
    out.x = (s32)((v.x * q) * 16.0f);
    out.y = (s32)((v.y * q) * 16.0f);
    out.z = (s32)((v.z * q) * 16.0f);
    out.w = (s32)((v.w * q) * 16.0f);
    return out;
}

static inline void eg_render_w11_write_gif_qword_u32(
    EgRenderW11GifQword *qword,
    u32 w0,
    u32 w1,
    u32 w2,
    u32 w3
) {
    qword->lo = (u64)w0 | ((u64)w1 << 32);
    qword->hi = (u64)w2 | ((u64)w3 << 32);
}

static inline void eg_render_w11_write_tri_vertex(
    EgRenderW11GifQword *dst,
    const EgRenderW11Vec4 *stq,
    const EgRenderW11ColorI4 *rgbaq,
    const EgRenderW11Vec4i *xyz2
) {
    u32 s_bits;
    u32 t_bits;
    u32 q_bits;
    u32 w_bits;

    memcpy(&s_bits, &stq->x, sizeof(s_bits));
    memcpy(&t_bits, &stq->y, sizeof(t_bits));
    memcpy(&q_bits, &stq->z, sizeof(q_bits));
    memcpy(&w_bits, &stq->w, sizeof(w_bits));

    dst[0].lo = (u64)s_bits | ((u64)t_bits << 32);
    dst[0].hi = (u64)q_bits | ((u64)w_bits << 32);
    dst[1].lo = (u64)rgbaq->r | ((u64)rgbaq->g << 32);
    dst[1].hi = (u64)rgbaq->b | ((u64)rgbaq->a << 32);
    dst[2].lo = (u64)(u32)xyz2->x | ((u64)(u32)xyz2->y << 32);
    dst[2].hi = (u64)(u32)xyz2->z | ((u64)(u32)xyz2->w << 32);
}

extern EgRenderW11Entity g_egmenu_task_entities[EGRENDER_W11_ENTITY_COUNT];
extern EgRenderW11Task g_egmenu_tasks[EGRENDER_W11_ENTITY_COUNT];
extern EgRenderW11Entity g_egfield_spawn_pos;
extern EgRenderW11EquipSlot g_egfield_equip_slots[EGRENDER_W11_EQUIP_SLOT_COUNT];
extern s32 g_egequip_default_state_id;
extern EgRenderW11Vec4 g_egrender_w7_default_scale_vec;

extern u8 *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern s32 g_egequip_reward_table;
extern EgRenderW11EnvMatrices g_egfield_env_matrices;
extern EgRenderW11CameraView g_egboot_camera_view;
extern EgRenderW11Vec4 g_egfield_w8_cam_pos;
extern EgRenderW11Mat44 g_egfield_identity_matrix;
extern EgRenderW11SlotPool g_egrender_slot_pool;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u8 g_egequip_global_action_mode;
extern u8 g_egequip_crest_spawn_flag;
extern s32 g_egfield_upper_bone_indices[2];
extern EgRenderW11GaugeConfig g_egfield_gauge_cfg;

extern f32 g_egrender_w11_emit_max_height_type1;
extern f32 g_egrender_w11_emit_min_height_type1;
extern f32 g_egrender_w11_emit_fov_half_angle;
extern f32 g_egrender_w11_emit_angle_scale_a;
extern f32 g_egrender_w11_emit_pi_a;
extern f32 g_egrender_w11_emit_speed_scale;
extern f32 g_egrender_w11_emit_angle_scale_b;
extern f32 g_egrender_w11_emit_pi_b;
extern f32 g_egrender_w11_cull_fov_bias;
extern f32 g_egrender_w11_cull_max_dist;
extern f32 g_egrender_w11_entity_turn_step;
extern f32 g_egrender_w11_entity_bone_angle_step;
extern f32 g_egrender_w11_rad_to_deg;

extern EgRenderW11Vec4 g_egrender_w11_tri_verts[3];
extern EgRenderW11Vec4 g_egrender_w11_tri_stqs[3];
extern EgRenderW11ColorI4 g_egrender_w11_tri_rgbaq;
extern u64 g_egrender_w11_slot_tex0_table[EGRENDER_W11_AMBIENT_PASS_COUNT];

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 atan2f(f32 y, f32 x);
extern f32 sqrtf(f32 x);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgField_ComputeBoneWorldTransform(
    EgRenderW11Entity *entity,
    u8 *bone_ptr,
    EgRenderW11Vec4 *out_pos,
    EgRenderW11Vec4 *out_rot
);
extern void EgCore_EvalEntityPartTransformA(
    const EgRenderW11Entity *entity,
    const EgRenderW11EntityData *data_ptr,
    s32 part_id,
    EgRenderW11Vec4 *out_pos,
    EgRenderW11Vec4 *out_rot
);
extern void EgRender_UpdateEmitterEffect(EgRenderW11Entity *entity, EgRenderW11Task *task);
extern void EgRender_UpdateAttachedHitEffect(EgRenderW11Entity *entity, EgRenderW11Task *task);
extern f32 func_001B0380(f32 angle_a, f32 angle_b);
extern f32 func_001B03C0(f32 angle_a, f32 angle_b);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void sceVu0RotMatrixZ(EgRenderW11Mat44 *dst, const EgRenderW11Mat44 *src, f32 angle);
extern void sceVu0RotMatrixX(EgRenderW11Mat44 *dst, const EgRenderW11Mat44 *src, f32 angle);
extern void sceVu0RotMatrixY(EgRenderW11Mat44 *dst, const EgRenderW11Mat44 *src, f32 angle);
extern s32 EgField_UpdateEntityAnimAlt(EgRenderW11Entity *entity, s32 anim_id, s32 step_param);
extern s32 EgWorld_LerpStepWrappedAngle(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step);
extern s32 EgUtil_StepAngleVec3Linear(EgRenderW11Vec3 *target, EgRenderW11Vec3 *current, f32 ratio, f32 min_step);
extern void EgWorld_EnqueuePendingEntry(u8 kind, s16 param);
extern void func_00195820(u32 flags);
extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);

s32 EgRender_SpawnEmitterEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW11EffectParam *param,
    EgRenderW11Entity *source_entity
);
s32 EgRender_SpawnAttachedHitEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW11EffectParam *param,
    EgRenderW11Entity *source_entity
);
void EgRender_EmitAmbientSlotPool(EgRenderW11SlotPool *pool);
void EgRender_RenderAmbientSlotPool(void);
void EgRender_UpdateSpecialBossEntity(EgRenderW11SpecialEntity *entity);

#endif /* EG_RENDER_SPAWN_EFFECT_AMBIENT_H */
