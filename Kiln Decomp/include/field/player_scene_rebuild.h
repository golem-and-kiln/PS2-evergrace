#ifndef EG_FIELD_PLAYER_SCENE_REBUILD_H
#define EG_FIELD_PLAYER_SCENE_REBUILD_H

#include "common.h"

struct EgFieldActor;
struct EgFieldPushWork;

typedef struct EgFieldActorEntity EgFieldActorEntity;
typedef struct EgFieldGaugeTarget EgFieldGaugeTarget;
typedef struct EgFieldRenderActor EgFieldRenderActor;
typedef struct EgMenuRootContext EgMenuRootContext;
typedef struct EgEquipWave4Actor EgEquipWave4Actor;
typedef struct EgEquipWave4Vec3 EgEquipWave4Vec3;
typedef struct EgCoreModelUnit EgCoreModelUnit;
typedef struct EgCoreUvModelView EgCoreUvModelView;
typedef struct EgFieldDualVec4 EgFieldDualVec4;
typedef struct EgFieldContactLink EgFieldContactLink;
typedef struct EgFieldFadeCtrl EgFieldFadeCtrl;
typedef struct EgFieldModelRig EgFieldModelRig;
typedef struct EgRenderObjectSlots EgRenderObjectSlots;
typedef struct EgRenderSlotHost EgRenderSlotHost;
typedef struct EgMenuFxEntity EgMenuFxEntity;
typedef struct EgMenuFxEntityData EgMenuFxEntityData;
typedef struct EgCombatUnit EgCombatUnit;
typedef struct EgCombatScriptStream EgCombatScriptStream;

typedef void (*EgFieldW7Callback)(void);

typedef struct EgFieldW7Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW7Vec4;

typedef struct EgFieldW7Color3 {
    f32 r;
    f32 g;
    f32 b;
} EgFieldW7Color3;

typedef struct EgFieldW7RigPart {
    u16 pad_00;
    s16 item_id;
    u32 pad_04;
    u32 slice_a0;
    u8 reserved_0c[0x18];
    void *inv_entry;
    void *attach_data;
    u32 pad_2c;
    void *tex_bank;
    u8 reserved_34[0x0C];
} EgFieldW7RigPart;

typedef struct EgFieldW7EquipSlot {
    u8 reserved_000[0x110];
    void *rig_part;
    u32 pad_114;
    void *anim_state;
    void *fade_ctrl;
    void *render_data;
    EgFieldW7Callback cb_124;
    u32 cb_128;
    EgFieldW7Callback cb_12c;
    EgFieldW7Callback cb_130;
    u8 reserved_134[0x1C];
} EgFieldW7EquipSlot;

typedef struct EgFieldW7RenderSlot {
    u8 reserved_00[0x24];
    u32 *pool_cursor;
    u8 reserved_28[0x08];
    void *tex_ptr;
    u8 reserved_34[0x0C];
} EgFieldW7RenderSlot;

typedef struct EgFieldW7QueueBank {
    u8 entries[0x28];
    u8 sub_keys[0x28];
    void *tex_ptrs[0x28];
} EgFieldW7QueueBank;

typedef struct EgFieldW7EnvEntry {
    EgFieldW7Vec4 pos;
    u8 area_id;
    u8 spawn_id;
    u8 reserved_12[2];
    f32 angle_deg;
    u8 reserved_18[8];
} EgFieldW7EnvEntry;

typedef struct EgFieldW7HitRigProps {
    u8 reserved_00[0x05];
    u8 hit_surface_enabled_05;
    u8 reserved_06[0x16];
    void *model_metrics;
    u8 reserved_20[0x02];
    s16 mode_half_22;
    u8 reserved_24[0x07];
    u8 flags_2b;
    u8 reserved_2c[0x68];
    u8 attr_94;
    u8 interval_95;
} EgFieldW7HitRigProps;

typedef struct EgFieldW7HitRig {
    u8 reserved_00[0x24];
    EgFieldW7HitRigProps *properties;
} EgFieldW7HitRig;

typedef struct EgFieldW7ActorBody {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    EgFieldW7Vec4 prev_pos;
    u32 rot_x;
    f32 rot_y;
    u32 rot_z;
    f32 scale_w;
    u32 pad_30;
    f32 hit_scale;
    u8 reserved_38[0xC8];
    f32 rgb_100[3];
    u32 pad_10c;
    void *rig;
    u32 pad_114;
    void *anim_state;
    void *fade_ctrl;
    void *render_data;
    u8 reserved_124[0x1B];
    u8 gif_render_mode_13f;
    u8 pad_140;
    u8 state_141;
    u8 culled_flag_142;
    u8 dead_flag_143;
    u32 pad_144;
    u32 param_148;
    u32 pad_14c;
    u16 action_timer_150;
    u16 pad_152;
    s16 action_dmg_154;
    u8 reserved_156[0x0A];
    u32 action_aux_160[4];
    u8 reserved_170[0x04];
    f32 target_angle_174;
    u8 reserved_178[0x28];
    s32 probe_1a0;
    f32 probe_y_1a4;
    u8 reserved_1a8[0x0B];
    u8 fall_abort_flag_1b3;
    u8 reserved_1b4[0x3C];
    u64 flags_1f0;
    u32 timer_1f8;
    u8 reserved_1fc[0xA4];
    u16 timer_2a0;
    u8 reserved_2a2[0x04];
    u16 timer_2a6;
    f32 range_2a8;
    f32 range_2ac;
    f32 range_2b0;
    f32 range_2b4;
    u16 state_2b8;
    u16 state_2ba;
    u8 crest_active_2bc;
} EgFieldW7ActorBody;

typedef struct EgFieldW7PushImpulses {
    u8 count_00;
    u8 contact_count;
    u8 reserved_02[0x2AE];
    f32 hit_y[0x40];
    f32 hit_w[0x40];
    u8 reserved_4b0[0x100];
    u8 tag_flags[0x80];
    EgFieldW7ActorBody *hit_actors[0x40];
} EgFieldW7PushImpulses;

typedef struct EgFieldW7ContactWork {
    EgFieldW7ActorBody *floor_actor;
    f32 floor_y;
    EgFieldW7ActorBody *step_actor;
    f32 step_y;
    u8 ceil_clamp_10;
    u8 reserved_11[2];
    u8 ground_state_13;
    f32 floor_normal_14;
    u8 reserved_18[0x06];
    u8 gauge_hit_1e;
    u8 plat_hit_1f;
    f32 plat_x;
    f32 plat_y;
    f32 plat_z;
    u32 reserved_2c;
    f32 plat_rot_y;
    f32 plat_surface_y;
    EgFieldW7ActorBody *prev_floor_actor;
} EgFieldW7ContactWork;

/* Standard math / CRT / SDK */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f64 CRT__sin(f64 angle);
extern s32 rand(void);
extern void FlushCache(s32 mode);

/* Canonical globals */
extern u8 g_egcore_hud_overlay[];
extern u8 g_egfield_spawn_marker[];
extern u8 g_egfield_player_status[];
extern u8 g_egfield_spawn_slots_f[];
extern u8 g_egfield_push_impulses[];
extern u32 *g_egscript_inventory_blocks[];
extern u8 g_egequip_env_state[];
extern u8 g_egequip_env_surface_attr;
extern s8 g_egactor_lookup_table_b[80];
extern u32 g_egcore_party_status[];
extern u8 g_eganim_overlay_bank_slots[];
extern u8 g_egfield_spawn_pos[];
extern u16 g_egcore_overlay_timer;
extern u8 g_egboot_active_camera_node[];
extern u8 g_egboot_root_scene_node[];
extern EgFieldW7RigPart g_egfield_player_rigs[10];
extern EgFieldW7EquipSlot g_egfield_equip_slots[15];
extern EgFieldW7RigPart g_egrender_secondary_templates[10];
extern EgFieldW7EquipSlot g_egmenu_alt_sub_entities[15];
extern u32 *g_egcombat_queue_x_offsets[12];
extern void *g_egcombat_queue_offsets[12];
extern u32 *g_egcombat_queue_alt_x_offsets[12];
extern void *g_egcombat_queue_alt_offsets[12];
extern s32 g_egfield_upper_bone_indices[2];
extern EgFieldW7QueueBank g_egcombat_queue_banks[20];
extern s32 g_egscript_gs_packet_table[];
extern s32 g_egfield_warp_sound_handle;
extern s32 g_egfield_guard_effect_id;
extern s32 g_egequip_default_state_id;
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egcore_draw_slice_cursor;
extern s32 g_egcore_overlay_locked;
extern s32 g_egequip_locked_target_id;
extern u8 *g_egboot_entity_b_list;
extern f32 g_egfield_grid_max_y;
extern s32 g_egequip_reward_table;
extern s32 g_eganim_default_area;
extern s32 g_egcombat_prev_menu_state;
extern u32 *g_egmenu_w6_equip_bg_tex;
extern EgFieldW7RenderSlot *g_egscript_render_slot_pool;
extern s32 g_egrender_command_queue_head;
extern s32 g_egworld_w6_bgm_active_flag;

/* New Wave 7 globals */
extern EgFieldW7Color3 g_egfield_w7_crest_glow_colors[4];
extern s32 g_egfield_w7_equip_slot_id_remaps[22];
extern s32 g_egfield_w7_upper_bone_indices_p1[2];
extern s32 g_egfield_w7_equip_sound_handle_10;
extern s32 g_egfield_w7_equip_sound_handle_14;
extern s32 g_egfield_w7_equip_sound_handle_18;
extern EgFieldW7Vec4 g_egfield_w7_unit_scale_vec4;
extern f32 g_egfield_w7_angle_3pi_4;
extern f32 g_egfield_w7_angle_pi_4;
extern f32 g_egfield_w7_angle_pi_2;
extern f32 g_egfield_w7_angle_pi;
extern f32 g_egfield_w7_pulse_phase_step;
extern f32 g_egfield_w7_pulse_color_scale;
extern f32 g_egfield_w7_lockon_spawn_dist;
extern f32 g_egfield_w7_deg_to_rad_a;
extern f32 g_egfield_w7_deg_to_rad_b;
extern f32 g_egfield_w7_spawn_cull_max;
extern f32 g_egfield_w7_spawn_cull_mid;
extern f32 g_egfield_w7_deg_to_rad_c;
extern f32 g_egfield_w7_floor_sentinel_init;
extern f32 g_egfield_w7_ring_angle_pi;
extern f32 g_egfield_w7_floor_max_init;
extern f32 g_egfield_w7_ceil_min_init;
extern f32 g_egfield_w7_floor_above_init;
extern f32 g_egfield_w7_floor_above_sentinel;
extern f32 g_egfield_w7_floor_below_fallback;
extern u8 *g_egfield_w7_equip_mesh_table_ptr;
extern u32 *g_egfield_w7_equip_tex_bank_a0;
extern u32 *g_egfield_w7_equip_tex_bank_a1;
extern u32 *g_egfield_w7_equip_tex_bank_b0;
extern u32 *g_egfield_w7_equip_tex_bank_c0;
extern u32 *g_egfield_w7_equip_tex_bank_c1;

/* Canonical callees */
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void Memory_SwapWords(u32 *first, u32 *second, u32 word_count);
extern void EgBoot_MarkSceneNodesDirty(void);
extern void EgBoot_UpdateSceneNodeVisibility(void);
extern void EgCore_UpdateModelMatrixAndQuad(EgCoreModelUnit *model_unit);
extern void EgCore_ScrollModelUvCoords(EgCoreUvModelView *model_view, s32 delta_u, s32 delta_v);
extern void EgField_UpdateFallDamage(void);
extern void EgField_ApplyRootMotion(EgFieldActorEntity *actor);
extern s32 EgField_CheckGaugeThreshold(EgFieldGaugeTarget *target, f32 next_value, f32 delta_limit);
extern void EgField_FollowMovingPlatform(void);
extern void EgField_SnapPlayerToGround(s32 area_id);
extern s32 EgField_AllocTrackLink(EgFieldModelRig *model_rig, s32 target_id);
extern void EgField_RenderPlayerParts(void);
extern void EgScript_TriggerSideCompletion(void);
extern void EgCombat_SwapPrimaryQueueRows(void);
extern void EgCombat_SwapQueueBankPair(s32 row_index);
extern void EgCombat_AdvanceUnitScript(EgCombatUnit *unit, s32 slot_index, s32 step_count, EgCombatScriptStream *stream);
extern void EgRender_ClearObjectSlots(EgRenderObjectSlots *render_obj);
extern void EgRender_ResetCommandSlots(void);
extern void EgRender_AssignObjectSlots(EgRenderSlotHost *render_host);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgField_UpdateDialogFade(void);
extern void EgField_UpdateUpperBodyAim(s32 mode_param);
extern void EgEquip_ApplyDamageAndEffects(EgEquipWave4Actor *actor, s32 damage, const EgEquipWave4Vec3 *hit_pos);
extern void EgMenu_ClearOwnerEffects(EgMenuFxEntity *query_entity, EgMenuFxEntityData *target_data);
extern void EgAnim_DrawMenuWindowFrame(s32 x, s32 y, s32 w, s32 h);
extern void EgField_UpdateOcclusionFade(const EgFieldDualVec4 *pos, const EgFieldContactLink *contact, EgFieldFadeCtrl *fade_ctrl);
extern void EgField_SubmitRenderCommand3D(const EgFieldRenderActor *actor, EgMenuRootContext *root_ctx);
extern void EgField_UpdateAndResolveCollisions(struct EgFieldActor *actor, struct EgFieldPushWork *push_work, f32 diameter, f32 step_height);
extern void EgBoot_SubmitMeshGifTextured(void);

/* Unnamed callees */
extern s32 EgBoot_CopyGsVramImage(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0);
extern void EgBoot_LightClampVerts(void);
extern s32 EgBoot_SubmitSpriteOverlayGif(u8 *arg);
extern void EgBoot_TransformProjectClipVerts(void);
extern s32 EgCore_InitDrawSlot(void *rig, s32 kind, s32 item_id, s32 slot_idx);
extern s32 EgCore_InitEntitySlot(EgFieldW7EquipSlot *slot, void *rig, s32 kind, const EgFieldW7Vec4 *p0, const EgFieldW7Vec4 *p1, const EgFieldW7Vec4 *scale);
extern void EgField_UpdatePlayerActionState(s32 mode);
extern void EgField_DispatchPlayerStateAndRootMotion(s32 mode);
extern void EgField_ProcessPlayerCollision(void);
extern void EgField_UpdateLockOnTargets(void);
extern void EgField_FindTargetEntity(s32 mode);
extern void EgField_ProcessActorCollision(EgFieldW7ActorBody *actor);
extern void EgMenu_RebuildPlayer0BaseEquipSlots(void);
extern s32 EgMenu_RebuildPlayer1BaseEquipSlots(void);
extern void EgMenu_InitActionTimeline(void *attach_slot, u32 *cursor_ptr);
extern s32 EgAnim_DrawTextGrid(const u8 *text_a, const u8 *text_b, s32 x, s32 y, s32 line_h, s32 flag, s32 count);
extern s32 EgAnim_RecalcPartyEquipStats(void);
extern s32 EgAnim_UpdateStatusTimersAndRegen(void);
extern s32 EgWorld_ReloadSoundHandleBank(s32 *handle_out, u32 *buf, u32 bank_id);
extern s32 EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern s32 EgWorld_StopBgmStream(void);
extern s32 EgWorld_PollAndReleaseActiveVoice(s32 wait_flag);
extern s32 EgWorld_PlaySoundEffectAtPos(void *vec, s32 sfx_handle, s32 bank_id, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
extern f32 EgUtil_AngleSignedDiff(f32 a, f32 b);
extern f32 EgUtil_AngleAbsDiff(f32 a, f32 b);

/* Lifted functions */
void EgField_UpdatePlayerAndSceneFrame(void);
void EgField_ProcessActionInputAndTurn(s32 mode);
void EgField_UpdateCrestPulseAndCamera(void);
void EgField_InitPlayerSpawnAndScene(void);
void EgField_DrawWarpRingAndDialogWindow(void);
void EgField_RebuildAllPlayerRenderSlots(void);
void EgField_RebuildActiveEquipRenderSlots(void);
void EgField_ResolveFloorAndPlatformTargets(struct EgFieldActor *actor);

/* Inline offset / type helpers (keep .c free of raw pointer arithmetic and casts) */
static inline EgFieldW7ActorBody *egfield_w7_actor_from_bytes(u8 *bytes) {
    return (EgFieldW7ActorBody *)(void *)bytes;
}

static inline EgFieldW7ActorBody *egfield_w7_actor_from_opaque(struct EgFieldActor *actor) {
    return (EgFieldW7ActorBody *)(void *)actor;
}

static inline EgFieldW7ActorBody *egfield_w7_entity_b_at(s32 index) {
    return (EgFieldW7ActorBody *)(void *)(g_egboot_entity_b_list + (index << 9));
}

static inline EgFieldW7PushImpulses *egfield_w7_impulses(void) {
    return (EgFieldW7PushImpulses *)(void *)g_egfield_push_impulses;
}

static inline EgFieldW7Color3 *egfield_w7_crest_colors_b(void) {
    return (EgFieldW7Color3 *)(void *)g_egfield_spawn_marker;
}

static inline EgFieldW7EnvEntry *egfield_w7_env_entries(void) {
    return (EgFieldW7EnvEntry *)(void *)(g_egequip_env_state + 0x80);
}

static inline EgFieldW7ContactWork *egfield_w7_contact_of(EgFieldW7ActorBody *actor) {
    return (EgFieldW7ContactWork *)(void *)(&actor->probe_1a0);
}

static inline u8 egfield_w7_status_u8(s32 off) {
    return g_egfield_player_status[off];
}

static inline void egfield_w7_status_set_u8(s32 off, u8 val) {
    g_egfield_player_status[off] = val;
}

static inline u16 egfield_w7_status_u16(s32 off) {
    return *(const u16 *)(const void *)(g_egfield_player_status + off);
}

static inline void egfield_w7_status_set_u16(s32 off, u16 val) {
    *(u16 *)(void *)(g_egfield_player_status + off) = val;
}

static inline s32 egfield_w7_status_s32(s32 off) {
    return *(const s32 *)(const void *)(g_egfield_player_status + off);
}

static inline void egfield_w7_status_set_s32(s32 off, s32 val) {
    *(s32 *)(void *)(g_egfield_player_status + off) = val;
}

static inline f32 egfield_w7_status_f32(s32 off) {
    return *(const f32 *)(const void *)(g_egfield_player_status + off);
}

static inline void egfield_w7_status_set_f32(s32 off, f32 val) {
    *(f32 *)(void *)(g_egfield_player_status + off) = val;
}

static inline u64 egfield_w7_status_u64(s32 off) {
    return *(const u64 *)(const void *)(g_egfield_player_status + off);
}

static inline void egfield_w7_status_set_u64(s32 off, u64 val) {
    *(u64 *)(void *)(g_egfield_player_status + off) = val;
}

static inline s64 egfield_w7_status_s64(s32 off) {
    return *(const s64 *)(const void *)(g_egfield_player_status + off);
}

static inline void egfield_w7_status_set_s64(s32 off, s64 val) {
    *(s64 *)(void *)(g_egfield_player_status + off) = val;
}

static inline u8 *egfield_w7_status_ptr(s32 off) {
    return g_egfield_player_status + off;
}

static inline u64 egfield_w7_actor_u64(const EgFieldW7ActorBody *actor, s32 off) {
    return *(const u64 *)(const void *)((const u8 *)(const void *)actor + off);
}

static inline void egfield_w7_actor_set_u64(EgFieldW7ActorBody *actor, s32 off, u64 val) {
    *(u64 *)(void *)((u8 *)(void *)actor + off) = val;
}

static inline void egfield_w7_copy_vec4(EgFieldW7Vec4 *dst, const EgFieldW7Vec4 *src) {
    *dst = *src;
}

static inline EgFieldW7Vec4 *egfield_w7_actor_vec4(EgFieldW7ActorBody *actor, s32 off) {
    return (EgFieldW7Vec4 *)(void *)((u8 *)(void *)actor + off);
}

static inline void egfield_w7_set_float_ptr(void *base, s32 off, f32 val) {
    *(f32 *)(void *)((u8 *)base + off) = val;
}

static inline u16 egfield_w7_party_u16(s32 off) {
    return *(const u16 *)(const void *)((const u8 *)(const void *)g_egcore_party_status + off);
}

static inline void egfield_w7_party_set_u8(s32 off, u8 val) {
    *((u8 *)(void *)g_egcore_party_status + off) = val;
}

static inline u16 egfield_w7_hud_u16(s32 off) {
    return *(const u16 *)(const void *)(g_egcore_hud_overlay + off);
}

static inline void egfield_w7_hud_set_u16(s32 off, u16 val) {
    *(u16 *)(void *)(g_egcore_hud_overlay + off) = val;
}

static inline u32 egfield_w7_mesh_entry_words(u32 idx, u32 active) {
    const u32 *entry = (const u32 *)(const void *)(g_egfield_w7_equip_mesh_table_ptr + (idx << 6) + (active << 5));
    return entry[1];
}

static inline u32 *egfield_w7_advance_pool_words(u32 *cursor, u32 words) {
    return cursor + words;
}

static inline u32 *egfield_w7_advance_pool_bytes(u32 *cursor, u32 bytes) {
    return (u32 *)(void *)((u8 *)(void *)cursor + bytes);
}

static inline u32 egfield_w7_ptr_word_diff(const void *end, const void *start) {
    return (u32)(((uintptr_t)end - (uintptr_t)start) >> 2);
}

static inline u32 *egfield_w7_u32_ptr(void *p) {
    return (u32 *)p;
}

static inline void *egfield_w7_actor_attach_slot(u8 *actor_bytes, s32 slot_idx) {
    return (void *)(actor_bytes + 0x1E0 + (slot_idx << 4));
}

static inline void *egfield_w7_actor_script_stream(u8 *actor_bytes, s32 off) {
    return (void *)(actor_bytes + off);
}

static inline void egfield_w7_zero_words_ptr(void *dst, u32 words) {
    Memory_ZeroWords((u32 *)dst, words);
}

static inline void egfield_w7_swap_words_at(u8 *a, u8 *b, s32 off, u32 words) {
    Memory_SwapWords((u32 *)(void *)(a + off), (u32 *)(void *)(b + off), words);
}

static inline void egfield_w7_zero_words_at(u8 *base, s32 off, u32 words) {
    Memory_ZeroWords((u32 *)(void *)(base + off), words);
}

static inline void egfield_w7_clear_obj_slots(u8 *base) {
    EgRender_ClearObjectSlots((EgRenderObjectSlots *)(void *)base);
}

static inline void egfield_w7_assign_obj_slots(u8 *base) {
    EgRender_AssignObjectSlots((EgRenderSlotHost *)(void *)base);
}

static inline void egfield_w7_clear_owner_fx(u8 *owner, EgFieldW7RigPart *rig) {
    EgMenu_ClearOwnerEffects((EgMenuFxEntity *)(void *)owner, (EgMenuFxEntityData *)(void *)rig);
}

static inline void egfield_w7_scroll_uv(EgFieldW7RigPart *rig, s32 du, s32 dv) {
    EgCore_ScrollModelUvCoords((EgCoreUvModelView *)(void *)rig, du, dv);
}

static inline s32 egfield_w7_alloc_track_link(EgFieldW7RigPart *rig, s32 target_id) {
    return EgField_AllocTrackLink((EgFieldModelRig *)(void *)rig, target_id);
}

static inline void egfield_w7_update_model_matrix(u8 *base) {
    EgCore_UpdateModelMatrixAndQuad((EgCoreModelUnit *)(void *)base);
}

static inline void egfield_w7_advance_script(u8 *base, s32 slot_idx, s32 step_count, s32 stream_off) {
    EgCombat_AdvanceUnitScript((EgCombatUnit *)(void *)base, slot_idx, step_count, (EgCombatScriptStream *)(void *)(base + stream_off));
}

static inline void egfield_w7_apply_root_motion(u8 *base) {
    EgField_ApplyRootMotion((EgFieldActorEntity *)(void *)base);
}

static inline void egfield_w7_update_collisions(u8 *base, s32 push_off, f32 diam, f32 step_h) {
    EgField_UpdateAndResolveCollisions((struct EgFieldActor *)(void *)base, (struct EgFieldPushWork *)(void *)(base + push_off), diam, step_h);
}

static inline void egfield_w7_update_occlusion(const u8 *pos_base, s32 contact_off, void *fade_ctrl) {
    EgField_UpdateOcclusionFade((const EgFieldDualVec4 *)(const void *)pos_base, (const EgFieldContactLink *)(const void *)(pos_base + contact_off), (EgFieldFadeCtrl *)fade_ctrl);
}

static inline s32 egfield_w7_check_gauge(EgFieldW7ActorBody *actor, f32 next_val, f32 limit) {
    return EgField_CheckGaugeThreshold((EgFieldGaugeTarget *)(void *)actor, next_val, limit);
}

static inline void egfield_w7_submit_render_3d(const EgFieldW7ActorBody *hit_actor, EgFieldW7ActorBody *actor) {
    EgField_SubmitRenderCommand3D((const EgFieldRenderActor *)(const void *)hit_actor, (EgMenuRootContext *)(void *)actor);
}

static inline void egfield_w7_apply_damage(EgFieldW7ActorBody *hit_actor, s32 dmg, const EgFieldW7Vec4 *pos) {
    EgEquip_ApplyDamageAndEffects((EgEquipWave4Actor *)(void *)hit_actor, dmg, (const EgEquipWave4Vec3 *)(const void *)pos);
}

static inline EgFieldW7HitRig *egfield_w7_hit_rig(const EgFieldW7ActorBody *actor) {
    return (EgFieldW7HitRig *)actor->rig;
}

static inline f32 egfield_w7_props_scale(const EgFieldW7HitRigProps *props) {
    return *(const f32 *)(const void *)((const u8 *)props->model_metrics + 0x14);
}

static inline void egfield_w7_set_equip_callbacks(EgFieldW7EquipSlot *slot, const EgFieldW7ActorBody *src) {
    slot->anim_state = src->anim_state;
    slot->fade_ctrl = src->fade_ctrl;
    slot->render_data = src->render_data;
    slot->cb_124 = EgBoot_TransformProjectClipVerts;
    slot->cb_128 = 0U;
    slot->cb_12c = EgBoot_LightClampVerts;
    slot->cb_130 = EgBoot_SubmitMeshGifTextured;
}

static inline EgFieldW7EquipSlot *egfield_w7_equip_slot_plus(EgFieldW7EquipSlot *slot, s32 byte_off) {
    return (EgFieldW7EquipSlot *)(void *)((u8 *)(void *)slot + byte_off);
}

static inline void *egfield_w7_slot_void(EgFieldW7RigPart *rig) {
    return (void *)rig;
}

static inline s32 *egfield_w7_sound_handle_for_slot(s32 slot_idx) {
    if (slot_idx == 0) {
        return &g_egfield_guard_effect_id;
    }
    if (slot_idx < 4) {
        return &g_egfield_w7_equip_sound_handle_10;
    }
    if (slot_idx < 6) {
        return &g_egfield_w7_equip_sound_handle_14;
    }
    return &g_egfield_w7_equip_sound_handle_18;
}

static inline void egfield_w7_set_upper_bone_p0(s32 idx, s32 val) {
    g_egfield_upper_bone_indices[idx] = val;
}

static inline void egfield_w7_set_upper_bone_p1(s32 idx, s32 val) {
    g_egfield_w7_upper_bone_indices_p1[idx] = val;
}

static inline void *egfield_w7_queue_bank_tex(s32 is_p1, s32 slot_idx, s32 entry_idx) {
    return g_egcombat_queue_banks[(is_p1 ? 10 : 0) + slot_idx].tex_ptrs[entry_idx];
}

static inline u8 egfield_w7_queue_bank_entry(s32 is_p1, s32 slot_idx, s32 entry_idx) {
    return g_egcombat_queue_banks[(is_p1 ? 10 : 0) + slot_idx].entries[entry_idx];
}

static inline u8 egfield_w7_queue_bank_subkey(s32 is_p1, s32 slot_idx, s32 entry_idx) {
    return g_egcombat_queue_banks[(is_p1 ? 10 : 0) + slot_idx].sub_keys[entry_idx];
}

static inline s32 egfield_w7_unk118_slot_idx(const void *ptr) {
    return (s32)((const u8 *)ptr)[4];
}

static inline s32 egfield_w7_unk118_step_count(const void *ptr) {
    return (s32)((const u16 *)ptr)[3];
}

#endif /* EG_FIELD_PLAYER_SCENE_REBUILD_H */
