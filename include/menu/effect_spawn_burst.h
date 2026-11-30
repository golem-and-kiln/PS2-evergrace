#ifndef EG_MENU_EFFECT_SPAWN_BURST_H
#define EG_MENU_EFFECT_SPAWN_BURST_H

#define EG_MENU_FX_ENTITY_COUNT 350
#define EG_MENU_FX_ALT_ENTITY_COUNT 200
#define EG_MENU_FX_TABLE_COUNT 80
#define EG_MENU_FX_SUB_COUNT 10
#define EG_MENU_FX_TRAIL_CTRL_COUNT 31
#define EG_MENU_FX_TRAIL_POINT_COUNT 121
#define EG_MENU_FX_RAND_INV_SCALE 0x1.0p-30f

typedef struct EgMenuFxEntity EgMenuFxEntity;
typedef struct EgMenuFxTask EgMenuFxTask;

typedef void (*EgMenuFxTaskCallback)(EgMenuFxEntity *entity, EgMenuFxTask *task);

typedef struct EgMenuFxVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgMenuFxVec4;

typedef struct EgMenuFxEntityData {
    u8 header_byte;
    u8 reserved_01[0x23];
    s32 base_offset;
} EgMenuFxEntityData;

struct EgMenuFxEntity {
    EgMenuFxVec4 pos;
    u8 reserved_010[0x10];
    EgMenuFxVec4 rot;
    EgMenuFxVec4 scale;
    u8 reserved_040[0xCC];
    f32 alpha;
    EgMenuFxEntityData *data_ptr;
    u32 reserved_114;
    u8 *subtype_ptr;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 first_data_byte;
    u8 reserved_147[0x69];
};

typedef struct EgMenuFxSubSlot {
    u8 reserved_000[0x110];
    EgMenuFxEntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgMenuFxSubSlot;

typedef struct EgMenuFxActorSlot {
    u8 reserved_00[0x6C];
    s32 active_id;
    u8 reserved_70[0x80];
} EgMenuFxActorSlot;

typedef struct EgMenuFxPlayerState {
    u8 reserved_00[0x04];
    u8 action_state;
} EgMenuFxPlayerState;

typedef struct EgMenuFxCameraState {
    u8 reserved_00[0x10];
    EgMenuFxVec4 offset;
} EgMenuFxCameraState;

typedef struct EgMenuFxEffectEntry {
    s16 reserved_00;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgMenuFxEffectEntry;

typedef struct EgMenuFxBurstParam {
    u32 reserved_00;
    f32 range_x_max;
    f32 range_x_min;
    f32 range_y_max;
    f32 range_y_min;
    u8 reserved_14[0x48];
    s32 lock_mode;
} EgMenuFxBurstParam;

typedef struct EgMenuFxScaleParam {
    s32 fade_in_frames;
    f32 peak_scale;
    s32 hold_frames;
    f32 end_scale;
    s32 fade_out_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    s32 follow_mode;
    s32 finish_mode;
    s32 rot_mode;
} EgMenuFxScaleParam;

typedef struct EgMenuFxOffsetParam {
    u8 reserved_00[0x34];
    s32 rot_mode;
    s32 reserved_38;
    s32 lock_mode;
} EgMenuFxOffsetParam;

typedef struct EgMenuFxAnchoredParam {
    u8 reserved_00[0x28];
    s32 rot_mode;
} EgMenuFxAnchoredParam;

typedef struct EgMenuFxSubtypeParam {
    u8 reserved_00[0x28];
    f32 scale_a;
    u32 reserved_2c;
    f32 scale_b;
    u8 reserved_34[0x08];
    f32 scale_c;
    s32 lock_mode;
    s32 rot_mode;
} EgMenuFxSubtypeParam;

typedef struct EgMenuFxBurstPayload {
    s32 reserved_00;
    EgMenuFxEntityData *parent_data_ptr;
    s32 attach_node;
    u8 reserved_0c[0x14];
    s32 counter;
    u32 reserved_24;
    f32 rand_x;
    f32 rand_y;
    f32 init_x;
    u8 reserved_34[0x0C];
    EgMenuFxVec4 base_pos;
    f32 rand_angle;
    u8 reserved_54[0x08];
    s32 state;
    EgMenuFxVec4 saved_pos;
} EgMenuFxBurstPayload;

typedef struct EgMenuFxTrailPayload {
    s32 step;
    s32 max_step;
} EgMenuFxTrailPayload;

typedef struct EgMenuFxScalePayload {
    s32 reserved_00;
    s32 attach_mode;
    u8 reserved_08[0x18];
    s32 timer;
    EgMenuFxEntityData *parent_data_ptr;
    u8 reserved_28[0x08];
    EgMenuFxVec4 saved_pos;
} EgMenuFxScalePayload;

typedef struct EgMenuFxOffsetPayload {
    u8 reserved_00[0x10];
    s32 state_zero;
    u8 reserved_14[0x44];
    f32 rot_y;
    s32 counter;
    s32 state;
} EgMenuFxOffsetPayload;

typedef struct EgMenuFxAnchoredPayload {
    u8 reserved_00[0x04];
    s32 attach_node;
    u8 reserved_08[0x18];
    s32 timer;
    EgMenuFxEntityData *parent_data_ptr;
    u8 reserved_28[0x08];
    EgMenuFxVec4 saved_pos;
    EgMenuFxVec4 target_pos;
} EgMenuFxAnchoredPayload;

typedef struct EgMenuFxSubtypePayload {
    u8 reserved_00[0x10];
    EgMenuFxVec4 saved_rot;
    u8 reserved_20[0x10];
    s32 state_a;
    f32 scale_c;
    f32 scale_a;
    f32 scale_b;
    s32 state_b;
    s32 reserved_44;
    s32 attach_node;
    s32 reserved_4c;
    EgMenuFxEntityData *parent_data_ptr;
} EgMenuFxSubtypePayload;

typedef union EgMenuFxTaskPayload {
    EgMenuFxBurstPayload burst;
    EgMenuFxTrailPayload trail;
    EgMenuFxScalePayload scale;
    EgMenuFxOffsetPayload offset;
    EgMenuFxAnchoredPayload anchored;
    EgMenuFxSubtypePayload subtype;
    u8 raw_bytes[0x310];
} EgMenuFxTaskPayload;

struct EgMenuFxTask {
    EgMenuFxTaskCallback callback;
    s32 reserved_04;
    s16 slot_id;
    s16 sub_index;
    s32 state_flag;
    void *param;
    s32 aux_state;
    EgMenuFxEntity *parent_entity;
    s32 alloc_tag;
    s32 last_active_id;
    s8 active;
    u8 dirty;
    u8 reserved_26;
    u8 locked;
    s32 subtype_offset;
    s32 reserved_2c;
    EgMenuFxTaskPayload payload;
    u8 flag_cleared;
    u8 flag_active_ext;
    u8 reserved_342[0x0E];
};

typedef struct EgMenuFxTrailState {
    u8 reserved_0000[0x7E0];
    EgMenuFxVec4 points_a[EG_MENU_FX_TRAIL_POINT_COUNT];
    EgMenuFxVec4 points_b[EG_MENU_FX_TRAIL_POINT_COUNT];
    f32 ctrl_x_a[EG_MENU_FX_TRAIL_CTRL_COUNT];
    f32 ctrl_x_b[EG_MENU_FX_TRAIL_CTRL_COUNT];
    f32 ctrl_y_a[EG_MENU_FX_TRAIL_CTRL_COUNT];
    f32 ctrl_y_b[EG_MENU_FX_TRAIL_CTRL_COUNT];
    f32 ctrl_z_a[EG_MENU_FX_TRAIL_CTRL_COUNT];
    f32 ctrl_z_b[EG_MENU_FX_TRAIL_CTRL_COUNT];
    s32 point_count;
    s32 reserved_19ec;
    s32 active_slot_id;
} EgMenuFxTrailState;

typedef struct EgMenuFxSplineCtx {
    u8 reserved_00[0x80];
} EgMenuFxSplineCtx;

extern EgMenuFxVec4 g_egmenu_fx_default_scale;
extern EgMenuFxEntity g_egmenu_fx_entities[EG_MENU_FX_ENTITY_COUNT];
extern EgMenuFxEntity g_egmenu_fx_alt_entities[EG_MENU_FX_ALT_ENTITY_COUNT];
extern EgMenuFxTask g_egmenu_fx_tasks[EG_MENU_FX_ENTITY_COUNT];
extern s32 g_egmenu_fx_active_id;
extern EgMenuFxVec4 g_egmenu_fx_zero_vec;
extern s8 g_egmenu_fx_slot_flags[EG_MENU_FX_TABLE_COUNT];
extern EgMenuFxEffectEntry *g_egmenu_fx_effect_table;
extern EgMenuFxTaskCallback g_egmenu_fx_burst_callback;
extern EgMenuFxEntity g_egmenu_fx_fallback_entity;
extern EgMenuFxSubSlot g_egmenu_fx_sub_entities[EG_MENU_FX_SUB_COUNT];
extern EgMenuFxSubSlot g_egmenu_fx_aux_sub_entities[EG_MENU_FX_SUB_COUNT];
extern EgMenuFxTrailState g_egmenu_fx_trail_state;
extern EgMenuFxSplineCtx g_egmenu_fx_spline_ctx;
extern EgMenuFxPlayerState *g_egmenu_fx_player_state;
extern EgMenuFxActorSlot g_egmenu_fx_actor_slots[];
extern EgMenuFxTaskCallback g_egmenu_fx_offset_callback;
extern EgMenuFxVec4 g_egmenu_fx_target_pos;
extern EgMenuFxCameraState *g_egmenu_fx_camera_state;
extern EgMenuFxTaskCallback g_egmenu_fx_anchored_callback;
extern EgMenuFxTaskCallback g_egmenu_fx_subtype_callback;

extern s32 rand(void);
extern void EgMenu_GetAttachTransform(EgMenuFxEntity *entity, EgMenuFxEntityData *data_ptr, s32 node_id, EgMenuFxVec4 *out_pos, EgMenuFxVec4 *out_rot);
extern void EgMenu_InitEntityEffect(EgMenuFxEntity *entity, EgMenuFxEffectEntry *entry, s32 mode, EgMenuFxVec4 *pos, EgMenuFxVec4 *rot, EgMenuFxVec4 *scale);
extern void EgMenu_ReleaseEffectSlot(s32 slot_id);
extern void EgMenu_SampleSubSlotPos(EgMenuFxSubSlot *sub_slot, EgMenuFxEntityData *data_ptr, s32 node_id, EgMenuFxVec4 *out_pos, EgMenuFxVec4 *out_rot);
extern f32 EgMenu_EvalTrailSpline(EgMenuFxSplineCtx *ctx, f32 *ctrl_points, s32 point_count, f32 sample_pos);
extern s32 EgMenu_UpdateEntityEffect(EgMenuFxEntity *entity, s32 flag);
extern void EgMenu_ReleaseAltSlot(s32 slot_id);

s32 EgMenu_SpawnBurstEffect(s32 effect_id, s32 attach_node, EgMenuFxBurstParam *burst_param, EgMenuFxEntity *parent_entity);
void EgMenu_UpdateTrailEffect(EgMenuFxEntity *entity, EgMenuFxTask *task);
void EgMenu_UpdateScaleEffect(EgMenuFxEntity *entity, EgMenuFxTask *task);
s32 EgMenu_SpawnOffsetEffect(s32 effect_id, s32 attach_node, EgMenuFxOffsetParam *effect_param, EgMenuFxEntity *parent_entity);
s32 EgMenu_SpawnAnchoredEffect(s32 effect_id, s32 attach_node, EgMenuFxAnchoredParam *effect_param, EgMenuFxEntity *parent_entity);
void EgMenu_ClearOwnerEffects(EgMenuFxEntity *query_entity, EgMenuFxEntityData *target_data);
s32 EgMenu_SpawnSubtypeEffect(s32 effect_id, s32 attach_node, EgMenuFxSubtypeParam *effect_param, EgMenuFxEntity *parent_entity);

#endif /* EG_MENU_EFFECT_SPAWN_BURST_H */
