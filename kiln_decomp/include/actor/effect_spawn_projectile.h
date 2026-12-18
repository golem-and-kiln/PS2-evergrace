#ifndef EG_ACTOR_EFFECT_SPAWN_PROJECTILE_H
#define EG_ACTOR_EFFECT_SPAWN_PROJECTILE_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EG_ACTOR_W9_TASK_COUNT 350
#define EG_ACTOR_W9_LOOKUP_COUNT 80
#define EG_ACTOR_W9_EQUIP_SLOT_COUNT 10
#define EG_ACTOR_W9_WORK_BUFFER_COUNT 128
#define EG_ACTOR_W9_WORK_BUFFER_SIZE 0x800U
#define EG_ACTOR_W9_TRAIL_COLOR_COUNT 120
#define EG_ACTOR_W9_TRAIL_POINT_COUNT 121
#define EG_ACTOR_W9_RAND_INV_SCALE 0x1.0p-30f

#define EG_ACTOR_W9_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)
#define EG_ACTOR_W9_DMAC_D2_QWC  (*(volatile u32 *)0x1000A020)
#define EG_ACTOR_W9_DMAC_D2_TADR (*(volatile u32 *)0x1000A030)

typedef struct EgActorW9Entity EgActorW9Entity;
typedef struct EgActorW9Task EgActorW9Task;

typedef void (*EgActorW9TaskCallback)(EgActorW9Entity *entity, EgActorW9Task *task);

typedef struct EgActorW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorW9Vec4;

typedef struct EgActorW9Vec4i {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgActorW9Vec4i;

typedef struct EgActorW9ColorI4 {
    s32 r;
    s32 g;
    s32 b;
    s32 a;
} EgActorW9ColorI4;

typedef struct EgActorW9Mat44 {
    EgActorW9Vec4 cols[4];
} EgActorW9Mat44;

typedef struct EgActorW9ModelInfo {
    u8 *bone_data;
    u8 kind_byte;
    u8 reserved_05[3];
} EgActorW9ModelInfo;

typedef struct EgActorW9EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id;
    u8 reserved_04[0x20];
    u8 *bone_table;
} EgActorW9EntityData;

struct EgActorW9Entity {
    EgActorW9Vec4 pos;
    u8 reserved_010[0x10];
    EgActorW9Vec4 rot;
    EgActorW9Vec4 scale;
    u8 reserved_040[0xC0];
    EgActorW9Vec4 color;
    EgActorW9EntityData *data_ptr;
    u32 reserved_114;
    EgActorW9ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x19];
    EgActorW9Vec4 push_work;
    u8 reserved_170[0x40];
};

typedef struct EgActorW9SubSlot {
    u8 reserved_000[0x110];
    EgActorW9EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgActorW9SubSlot;

typedef struct EgActorW9TargetNode {
    EgActorW9Vec4 pos;
    u8 reserved_010[0x1FC];
    f32 height_offset;
    u8 reserved_210[0x10];
} EgActorW9TargetNode;

typedef struct EgActorW9PlayerStatus {
    u8 reserved_00[0xE0];
    u8 lock_flag_e0;
    u8 reserved_e1[0x17];
    EgActorW9TargetNode *target_f8;
} EgActorW9PlayerStatus;

typedef struct EgActorW9MenuPlayerState {
    u8 reserved_00[0x04];
    u8 action_state;
} EgActorW9MenuPlayerState;

typedef struct EgActorW9EffectEntry {
    u8 reserved_00;
    u8 flags_01;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgActorW9EffectEntry;

typedef struct EgActorW9WorkBuffer {
    u8 data[0x7FF];
    u8 terminator;
} EgActorW9WorkBuffer;

typedef struct EgActorW9CameraView {
    EgActorW9Mat44 view_matrix;
    u32 reserved_40[16];
    EgActorW9Vec4 camera_pos;
} EgActorW9CameraView;

typedef struct EgActorW9TrailState {
    u8 reserved_0000[0x40];
    EgActorW9ColorI4 colors[EG_ACTOR_W9_TRAIL_COLOR_COUNT];
    u8 reserved_07c0[0x10];
    EgActorW9Vec4 base_rot;
    EgActorW9Vec4 ctrl_pts_a[EG_ACTOR_W9_TRAIL_POINT_COUNT];
    EgActorW9Vec4 ctrl_pts_b[EG_ACTOR_W9_TRAIL_POINT_COUNT];
    u8 reserved_1700[0x2E8];
    s32 point_count;
    s32 step_counter;
    s32 active_slot_id;
} EgActorW9TrailState;

typedef struct EgActorW9DmaTag {
    u32 tag_word;
    u32 addr;
    u32 pad_08;
    u32 pad_0c;
} EgActorW9DmaTag;

typedef struct EgActorW9GifTag {
    u64 lo;
    u64 hi;
} EgActorW9GifTag;

typedef struct EgActorW9GifAd {
    u64 data;
    u64 reg;
} EgActorW9GifAd;

typedef struct EgActorW9TrailStripVert {
    EgActorW9ColorI4 color;
    EgActorW9Vec4i xyz_a;
    EgActorW9Vec4i xyz_b;
} EgActorW9TrailStripVert;

typedef struct EgActorW9TrailPacket {
    EgActorW9DmaTag dma;
    EgActorW9GifTag ad_tag;
    EgActorW9GifAd test_1;
    EgActorW9GifAd alpha_1;
    EgActorW9GifTag strip_tag;
    EgActorW9TrailStripVert verts[EG_ACTOR_W9_TRAIL_POINT_COUNT];
} EgActorW9TrailPacket;

typedef struct EgActorW9ProjectileParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 tag_03;
    u8 effect_id_04;
    u8 flags_05;
    u8 reserved_06[0x06];
    u32 phase1_dur;
    u8 reserved_10[0x1C];
    u32 phase2_dur;
    u8 reserved_30[0x1C];
    u32 phase3_dur;
    u8 reserved_50[0x18];
    f32 speed_68;
    u8 reserved_6c[0x5C];
    u8 hit_flag_c8;
    u8 reserved_c9[0x03];
    u16 hit_radius_cc;
    u8 param_ce;
} EgActorW9ProjectileParam;

typedef struct EgActorW9ProjectilePayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u32 reserved_0c;
    EgActorW9Vec4 rot;
    u32 frame_counter;
    u32 reserved_24;
    u32 hit_radius_raw;
    u32 reserved_2c;
    f32 speed;
    u32 zero_34;
    s32 part_id;
    EgActorW9EntityData *data_ptr;
    EgActorW9Vec4 hit_pos;
    u8 reserved_50[0x03];
    u8 non_projectile_kind_53;
    s16 data_id;
    u16 reserved_56;
    u32 param_58;
    u32 mask_5c;
    u8 reserved_60[0x2B0];
} EgActorW9ProjectilePayload;

struct EgActorW9Task {
    EgActorW9TaskCallback callback;
    u32 reserved_04;
    s16 slot_id;
    s16 target_id;
    s32 work_buf_id;
    void *param;
    s32 state_id;
    EgActorW9Entity *owner;
    s32 active_id;
    s32 alloc_tag;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 locked;
    u8 *sub_param;
    s32 host_mode;
    EgActorW9ProjectilePayload payload;
    u8 chained_active_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
};

extern s32 g_egequip_default_state_id;
extern EgActorW9Vec4 g_egrender_w7_default_scale_vec;
extern EgActorW9Vec4 g_egmenu_fx_zero_vec;
extern EgActorW9Entity g_egmenu_task_entities[EG_ACTOR_W9_TASK_COUNT];
extern EgActorW9Task g_egmenu_tasks[EG_ACTOR_W9_TASK_COUNT];
extern EgActorW9Entity g_egfield_spawn_pos;
extern EgActorW9SubSlot g_egfield_equip_slots[EG_ACTOR_W9_EQUIP_SLOT_COUNT];
extern s8 g_egactor_lookup_table_b[EG_ACTOR_W9_LOOKUP_COUNT];
extern EgActorW9EffectEntry *g_egscript_render_slot_pool;
extern EgActorW9WorkBuffer g_egmenu_work_buffers[EG_ACTOR_W9_WORK_BUFFER_COUNT];
extern u8 *g_egcore_draw_slice_cursor;
extern EgActorW9MenuPlayerState *g_egmenu_fx_player_state;
extern EgActorW9PlayerStatus g_egfield_player_status;
extern EgActorW9TrailState g_egmenu_fx_trail_state;
extern EgActorW9Mat44 g_egfield_identity_matrix;
extern EgActorW9Vec4 g_egfield_w8_cam_pos;
extern EgActorW9CameraView g_egboot_camera_view;

extern s32 rand(void);
extern f32 sqrtf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern void FlushCache(s32 mode);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void sceVu0RotMatrixZ(EgActorW9Mat44 *dst, const EgActorW9Mat44 *src, f32 angle);
extern void sceVu0RotMatrixX(EgActorW9Mat44 *dst, const EgActorW9Mat44 *src, f32 angle);
extern void sceVu0RotMatrixY(EgActorW9Mat44 *dst, const EgActorW9Mat44 *src, f32 angle);
extern void Entity_ResetSlot(u32 slot_index);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgField_ComputeBoneWorldTransform(EgActorW9Entity *entity, u8 *bone_ptr, EgActorW9Vec4 *out_pos, EgActorW9Vec4 *out_rot);
extern void EgCore_EvalEntityPartTransformA(EgActorW9Entity *entity, EgActorW9EntityData *data_ptr, s32 part_id, EgActorW9Vec4 *out_pos, EgActorW9Vec4 *out_rot);
extern void EgCore_UpdateModelMatrixAndQuad(EgActorW9Entity *entity, s32 mode);
extern void EgCore_InitEntitySlot(EgActorW9Entity *entity, EgActorW9EffectEntry *entry, s32 mode, EgActorW9Vec4 *pos, EgActorW9Vec4 *rot, EgActorW9Vec4 *scale);
extern void EgRender_UpdateLinearProjectileEffect(EgActorW9Entity *entity, EgActorW9Task *task);
extern void EgRender_UpdateDirectionalTrailEffect(EgActorW9Entity *entity, EgActorW9Task *task);

static inline s32 eg_actor_w9_cursor_within_work_buf(const u8 *cursor, s32 work_idx) {
    uintptr_t diff = (uintptr_t)cursor - (uintptr_t)&g_egmenu_work_buffers[work_idx];
    return diff < (uintptr_t)EG_ACTOR_W9_WORK_BUFFER_SIZE;
}

static inline u8 *eg_actor_w9_work_buf_ptr(s32 work_idx) {
    return g_egmenu_work_buffers[work_idx].data;
}

static inline u32 eg_actor_w9_dma_phys_addr(const void *ptr) {
    return (u32)((uintptr_t)ptr & 0x0FFFFFFFU);
}

static inline EgActorW9Vec4 eg_actor_w9_vu0_mul_mat_vec(const EgActorW9Mat44 *mat, EgActorW9Vec4 v) {
    EgActorW9Vec4 out;
    out.x = mat->cols[0].x * v.x + mat->cols[1].x * v.y + mat->cols[2].x * v.z + mat->cols[3].x * v.w;
    out.y = mat->cols[0].y * v.x + mat->cols[1].y * v.y + mat->cols[2].y * v.z + mat->cols[3].y * v.w;
    out.z = mat->cols[0].z * v.x + mat->cols[1].z * v.y + mat->cols[2].z * v.z + mat->cols[3].z * v.w;
    out.w = mat->cols[0].w * v.x + mat->cols[1].w * v.y + mat->cols[2].w * v.z + mat->cols[3].w * v.w;
    return out;
}

static inline EgActorW9Mat44 eg_actor_w9_vu0_mul_mat44(const EgActorW9Mat44 *a, const EgActorW9Mat44 *b) {
    EgActorW9Mat44 out;
    out.cols[0] = eg_actor_w9_vu0_mul_mat_vec(a, b->cols[0]);
    out.cols[1] = eg_actor_w9_vu0_mul_mat_vec(a, b->cols[1]);
    out.cols[2] = eg_actor_w9_vu0_mul_mat_vec(a, b->cols[2]);
    out.cols[3] = eg_actor_w9_vu0_mul_mat_vec(a, b->cols[3]);
    return out;
}

static inline EgActorW9Vec4i eg_actor_w9_vu0_project_ftoi4(const EgActorW9Mat44 *mat, EgActorW9Vec4 v) {
    EgActorW9Vec4 projected = eg_actor_w9_vu0_mul_mat_vec(mat, v);
    f32 inv_w = 1.0f / projected.w;
    EgActorW9Vec4i out;
    out.x = (s32)((projected.x * inv_w) * 16.0f);
    out.y = (s32)((projected.y * inv_w) * 16.0f);
    out.z = (s32)((projected.z * inv_w) * 16.0f);
    out.w = (s32)((projected.w * inv_w) * 16.0f);
    return out;
}

s32 EgActor_SpawnProjectileEffectTask(s32 unused_id, s32 part_id, EgActorW9ProjectileParam *param, EgActorW9Entity *parent_entity);
void EgActor_RenderTrailEffect(void);

#endif /* EG_ACTOR_EFFECT_SPAWN_PROJECTILE_H */
