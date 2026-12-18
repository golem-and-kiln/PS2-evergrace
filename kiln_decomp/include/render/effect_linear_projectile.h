#ifndef EG_RENDER_EFFECT_LINEAR_PROJECTILE_H
#define EG_RENDER_EFFECT_LINEAR_PROJECTILE_H

#include "common.h"

#define EGRENDER_W8_ENTITY_COUNT 350
#define EGRENDER_W8_ASSET_TABLE_COUNT 256

typedef void (*EgRenderW8HitCallback)(void);

typedef struct EgRenderW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW8Vec4;

typedef struct EgRenderW8ModelInfo {
    u8 reserved_00[0x04];
    u8 kind_byte;
} EgRenderW8ModelInfo;

typedef struct EgRenderW8EntityData {
    u8 header_byte;
    u8 flags_01;
} EgRenderW8EntityData;

typedef struct EgRenderW8Entity {
    EgRenderW8Vec4 pos;
    u8 reserved_010[0x10];
    EgRenderW8Vec4 rot;
    EgRenderW8Vec4 scale;
    u8 reserved_040[0xC0];
    EgRenderW8Vec4 color;
    EgRenderW8EntityData *data_ptr;
    u32 reserved_114;
    EgRenderW8ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x69];
} EgRenderW8Entity;

typedef struct EgRenderW8ModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgRenderW8ModelSpec;

typedef struct EgRenderW8MenuTask {
    u8 reserved_00[0x1C];
    s32 active_id;
    u8 reserved_20[0x330];
} EgRenderW8MenuTask;

typedef struct EgRenderW8PartyMemberSlot {
    u8 equip_id_00;
    u8 reserved_01[0x06];
    u8 equip_id_07;
} EgRenderW8PartyMemberSlot;

typedef struct EgRenderW8PartyStatus {
    u32 flags;
    u8 reserved_04[0x30];
    s16 owner_slot_id;
    u8 reserved_36[0x46];
    EgRenderW8PartyMemberSlot slots[2];
} EgRenderW8PartyStatus;

typedef struct EgRenderW8InvItem {
    u8 reserved_00[0x41];
    u8 param_41;
    u16 reserved_42;
    u16 param_44;
    u8 reserved_46[0x02];
} EgRenderW8InvItem;

typedef struct EgRenderW8HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x31];
    u8 sub_flag_35;
    u8 reserved_36[0x0A];
} EgRenderW8HitEntry;

typedef struct EgRenderW8SubParam {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x0A];
    u16 hit_param_0e;
    u8 reserved_10[0x05];
    u8 hit_param_15;
    u16 hit_param_16;
} EgRenderW8SubParam;

typedef struct EgRenderW8PhaseParam {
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
} EgRenderW8PhaseParam;

typedef struct EgRenderW8EffectParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 reserved_03[0x02];
    u8 rot_mode_byte;
    u8 reserved_06;
    u8 anim_step_byte;
    EgRenderW8PhaseParam phases[3];
    f32 speed_68;
    f32 step_6c;
    f32 param_70;
    s32 bounce_frame_74;
    s32 loop_mode_78;
    s32 trail_effect_7c;
    u32 asset_id_80;
    u8 reserved_84[0x44];
    u8 hit_trigger_mask;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
    u8 reserved_ce[0x12];
    u32 post_trail_frames;
    u8 reserved_e4[0x0C];
} EgRenderW8EffectParam;

typedef struct EgRenderW8LinearPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 reserved_0c;
    EgRenderW8Vec4 angles;
    u32 frame_counter;
    u8 reserved_24[0x0C];
    f32 y_offset;
    EgRenderW8HitEntry *hit_handle;
    u8 reserved_38[0x20];
    u32 hit_param_a;
    u32 hit_param_b;
} EgRenderW8LinearPayload;

typedef struct EgRenderW8DampedPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    u8 reserved_10[0x10];
    EgRenderW8Vec4 hit_pos;
    u8 reserved_30[0x18];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u32 reserved_54;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW8HitEntry *hit_handle;
} EgRenderW8DampedPayload;

typedef struct EgRenderW8ArcingPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    u8 reserved_10[0x44];
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW8HitEntry *hit_handle;
    EgRenderW8Vec4 angles;
} EgRenderW8ArcingPayload;

typedef union EgRenderW8TaskPayload {
    EgRenderW8LinearPayload linear;
    EgRenderW8DampedPayload damped;
    EgRenderW8ArcingPayload arcing;
    u8 raw[0x310];
} EgRenderW8TaskPayload;

typedef struct EgRenderW8Task {
    u8 reserved_00[0x08];
    s16 slot_id;
    u8 reserved_0a[0x06];
    const EgRenderW8EffectParam *param;
    s32 mode;
    EgRenderW8Entity *owner;
    u8 reserved_1c[0x08];
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 reserved_27;
    const EgRenderW8SubParam *sub_param;
    s32 host_mode;
    EgRenderW8TaskPayload payload;
    u8 reserved_340;
    u8 trail_active_341;
    u8 reserved_342[0x0E];
} EgRenderW8Task;

STATIC_ASSERT(sizeof(EgRenderW8Vec4) == 0x10, "EgRenderW8Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW8ModelSpec) == 0xF0, "EgRenderW8ModelSpec size mismatch");
STATIC_ASSERT(sizeof(EgRenderW8MenuTask) == 0x350, "EgRenderW8MenuTask size mismatch");
STATIC_ASSERT(sizeof(EgRenderW8PartyStatus) == 0x8C, "EgRenderW8PartyStatus size mismatch");
STATIC_ASSERT(sizeof(EgRenderW8EffectParam) == 0xF0, "EgRenderW8EffectParam size mismatch");

static inline EgRenderW8Vec4 eg_render_w8_vec4_scale_xyz(EgRenderW8Vec4 v, f32 s) {
    EgRenderW8Vec4 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
    return out;
}

extern EgRenderW8Vec4 g_egrender_w7_default_scale_vec;
extern EgRenderW8Vec4 g_egmenu_fx_zero_vec;
extern EgRenderW8ModelSpec g_egcore_model_specs[];
extern EgRenderW8MenuTask g_egmenu_tasks[EGRENDER_W8_ENTITY_COUNT];
extern EgRenderW8PartyStatus g_egcore_party_status;
extern EgRenderW8InvItem *g_egscript_inventory_blocks[];
extern u8 *g_egmenu_asset_table_b[EGRENDER_W8_ASSET_TABLE_COUNT];
extern u8 g_egactor_w6_dispatch_lut[EGRENDER_W8_ASSET_TABLE_COUNT];
extern f32 g_egactor_player_pos_y;
extern s32 g_egequip_default_state_id;

extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern void EgActor_TriggerGuardSparkEffect(void);
extern void Entity_ResetSlot(u32 slot_index);
extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);
extern s32 EgField_CancelActiveEntityAction(EgRenderW8Entity *entity, s32 mode);
extern u32 EgBoot_SelectNodeMaterialFrame(EgRenderW8Entity *entity, u32 anim_frame);
extern EgRenderW8HitEntry *EgActor_AllocDrawPacket(
    EgRenderW8Entity *entity,
    u32 param_1,
    u16 param_2,
    u16 param_3,
    EgRenderW8Vec4 *pos_a,
    EgRenderW8Vec4 *pos_b,
    EgRenderW8HitCallback hit_cb,
    f32 radius
);

void EgRender_UpdateLinearProjectileEffect(EgRenderW8Entity *entity, EgRenderW8Task *task);
void EgRender_UpdateDampedVelocityEffect(EgRenderW8Entity *entity, EgRenderW8Task *task);
void EgRender_UpdateArcingScatterEffect(EgRenderW8Entity *entity, EgRenderW8Task *task);
void EgRender_UpdateDirectionalTrailEffect(EgRenderW8Entity *entity, EgRenderW8Task *task);

#endif /* EG_RENDER_EFFECT_LINEAR_PROJECTILE_H */
