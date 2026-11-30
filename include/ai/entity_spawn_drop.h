#ifndef EG_AI_ENTITY_SPAWN_DROP_H
#define EG_AI_ENTITY_SPAWN_DROP_H

#include "common.h"
#include <stdint.h>

#define EG_AI_W6_DYNAMIC_ENTITY_COUNT 32
#define EG_AI_W6_ACTOR_SLICE_SHIFT 13
#define EG_AI_W6_KIND_ARRAY_LEN 128
#define EG_AI_W6_ALT_ARRAY_LEN 4

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} EgAiVec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAiVec4;

typedef struct {
    u8 pad_00[0x14];
    f32 max_y_14;
    f32 min_z_18;
    f32 alt_y_1c;
} EgAiModelBounds;

typedef struct {
    u8 pad_00[0x03];
    u8 item_kind_03;
    u8 pad_04[0x18];
    u16 equip_val_1c;
    u8 pad_1e[0x07];
    u8 flag_25;
    u8 equip_slot_26;
    u8 pad_27[0x15];
    u32 flag_3c;
    u8 pad_40[0x34];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    u8 pad_7c[0x10];
    u8 behavior_entry_8c[0x7D];
    u8 flags_109[7];
    u8 pad_110[0x26];
    u8 keep_y_136;
    u8 death_skip_137;
} EgAiModelConfig;

typedef struct {
    u8 pad_00[0x02];
    s16 item_id_02;
    u8 pad_04[0x04];
    EgAiModelBounds *bounds_08;
    u8 pad_0c[0x18];
    EgAiModelConfig *config_24;
} EgAiModelData;

typedef struct {
    u8 pad_00[0x20];
    f32 move_z_20;
    f32 move_y_24;
    f32 move_x_28;
} EgAiAnimConfig;

typedef struct {
    u8 pad_00[0x04];
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[0x0A];
    EgAiAnimConfig *cfg_14;
} EgAiAnimState;

typedef struct {
    u8 bounce_shift_1a4;
    u8 pad_1a5;
    s16 bounce_vel_1a6;
} EgAiBounceInfo;

typedef union {
    f32 saved_y_1a4;
    EgAiBounceInfo bounce;
} EgAiEntityTail1A4;

typedef struct {
    EgAiVec4 pos_00;
    EgAiVec4 prev_pos_10;
    EgAiVec4 rot_20;
    EgAiVec4 scale_30;
    u8 pad_40[0xC0];
    f32 color_100;
    f32 color_104;
    f32 color_108;
    f32 color_10c;
    EgAiModelData *model_data_110;
    u32 pad_114;
    EgAiAnimState *anim_118;
    u8 pad_11c[0x20];
    s16 slot_index_13c;
    u8 pad_13e;
    u8 alpha_flag_13f;
    u8 pad_140;
    u8 type_141;
    u8 spawn_flag_142;
    u8 flag_143;
    u8 spawn_flag_144;
    u8 pad_145[3];
    u32 saved_ptr_148;
    u8 pad_14c[0x0B];
    u8 sfx_id_157;
    u8 reward_flag_158;
    u8 pad_159[0x0B];
    f32 base_y_164;
    u8 pad_168[8];
    u8 flag_170;
    u8 pad_171[0x2F];
    u8 active_1a0;
    u8 timer_1a1;
    u8 state_byte_1a2;
    u8 bounce_1a3;
    EgAiEntityTail1A4 u_1a4;
    f32 step_angle_1a8;
    u8 pad_1ac[4];
} EgAiDynamicSlot;

typedef struct {
    EgAiVec4 pos_00;
    EgAiVec4 prev_pos_10;
    EgAiVec4 rot_20;
    EgAiVec4 scale_30;
    u8 pad_40[0xC0];
    f32 color_100;
    f32 color_104;
    f32 color_108;
    f32 color_10c;
    EgAiModelData *model_data_110;
    u32 pad_114;
    EgAiAnimState *anim_118;
    u8 pad_11c[0x20];
    s16 slot_index_13c;
    u8 pad_13e;
    u8 alpha_flag_13f;
    u8 pad_140;
    u8 type_141;
    u8 spawn_flag_142;
    u8 flag_143;
    u8 spawn_flag_144;
    u8 pad_145[3];
    u32 saved_ptr_148;
    u8 pad_14c[0x0B];
    u8 sfx_id_157;
    u8 reward_flag_158;
    u8 pad_159[0x0B];
    f32 base_y_164;
    u8 pad_168[8];
    u8 flag_170;
    u8 pad_171[0x2F];
    u8 active_1a0;
    u8 timer_1a1;
    u8 state_byte_1a2;
    u8 bounce_1a3;
    EgAiEntityTail1A4 u_1a4;
    f32 step_angle_1a8;
    u8 pad_1ac[0x3B];
    u8 drop_sfx_a_1e7;
    u8 drop_flag_a_1e8;
    u8 pad_1e9[0x0E];
    u8 drop_sfx_b_1f7;
    u8 drop_flag_b_1f8;
    u8 pad_1f9[0x0F];
    f32 alpha_208;
    f32 drop_y_off_20c;
    u8 pad_210;
    u8 active_211;
    u8 pad_212[0x0E];
} EgAiEntity;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0c[0x1D5];
    u8 script_id_1e1;
    u8 pad_1e2[0x1E];
} EgAiWorldObject;

typedef struct {
    u8 pad_00[0x08];
    u8 prev_phase_08;
    u8 phase_09;
    u8 pad_0a[0x0A];
    f32 angle_14;
    u8 pad_18[0x4A];
    u8 flag_62;
    u8 pad_63[3];
    u8 flag_66;
    u8 sub_67;
    u8 pad_68[2];
    u8 action_6a;
    u8 pad_6b[0x4B];
    u8 mode_b6;
    u8 pad_b7[0x19];
    EgAiVec3 pos_d0;
    u8 saved_flags_dc[7];
    u8 pad_e3;
    EgAiWorldObject *target_obj_e4;
} EgAiState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 pad_10[0x14];
    f32 yaw_24;
    u8 pad_28[0x28C];
    f32 hover_offset_2b4;
} EgAiSpawnPos;

typedef struct {
    u8 pad_00[0x02];
    s16 item_id_02;
    u8 pad_04[0x3C];
} EgAiEntityTemplate;

typedef struct {
    u32 word0;
    u8 flag_04;
    u8 pad_05;
    u16 val_06;
} EgAiSlotEntry;

typedef struct {
    u32 flags;
    u8 pad_04[0x78];
    u8 slot_ids[2][8];
} EgAiPartyStatus;

typedef struct {
    u8 pad_00[0x24];
    u32 pool_ptr_24;
    u8 pad_28[0x08];
    u32 tex_ptr_30;
    u8 pad_34[0x0C];
} EgAiRenderSlot;

typedef struct {
    u8 pad_00[0x24];
    u32 anim_slot_24;
    u32 data_ptr_28;
    u32 pad_2c;
    u32 tex_data_30;
    u8 pad_34[0x0C];
} EgAiEffectPreset;

typedef struct {
    u8 pad_00[0x35];
    u8 flag_35;
} EgAiSpawnedParticle;

typedef struct {
    u8 pad_00[0x40];
} EgAiRenderCtx;

typedef union {
    u32 words[10];
    u8 bytes[40];
} EgAiGroupTableRow;

extern EgAiDynamicSlot g_egboot_static_nodes_1b0[EG_AI_W6_DYNAMIC_ENTITY_COUNT];
extern EgAiEntity g_egboot_static_nodes_220[EG_AI_W6_DYNAMIC_ENTITY_COUNT];
extern EgAiSpawnPos g_egfield_spawn_pos;
extern f32 g_egactor_player_pos_y;
extern s32 g_egcore_overlay_locked;
extern u32 g_egequip_default_state_id;
extern s32 g_egequip_reward_table;
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egcore_draw_slice_cursor;
extern void *g_egscript_render_slot_pool;
extern void *g_eganim_texture_bank;
extern void *g_egworld_save_chunk_a_target;
extern u8 *g_egactor_group_table;
extern EgAiModelConfig *g_egscript_inventory_blocks[];
extern EgAiSlotEntry g_egactor_slot_entries[];
extern u8 g_eganim_overlay_bank_slots[];
extern EgAiPartyStatus g_egcore_party_status;
extern u32 g_egfield_player_rigs[];
extern u32 g_egfield_equip_slots[];
extern u32 g_egrender_secondary_templates[];
extern u32 g_egmenu_alt_sub_entities[];
extern u8 g_egactor_lookup_table_a[];
extern EgAiEffectPreset g_egrender_effect_presets[];
extern u32 g_eganim_slot_list[];
extern s32 g_egfield_warp_sound_handle;

extern EgAiRenderCtx g_egai_w6_render_ctx_base[];
extern EgAiEntityTemplate g_egai_w6_entity_tmpl_hi[16];
extern EgAiEntityTemplate g_egai_w6_entity_tmpl_lo[4];
extern EgAiEntityTemplate g_egai_w6_particle_tmpl[4];
extern f32 g_egai_w6_orbit_pos_thresh;
extern f32 g_egai_w6_orbit_pos_angle_off;
extern f32 g_egai_w6_orbit_pos_radius;
extern f32 g_egai_w6_orbit_neg_thresh;
extern f32 g_egai_w6_orbit_neg_angle_off;
extern f32 g_egai_w6_orbit_neg_radius;
extern f32 g_egai_w6_orbit_back_radius;
extern f32 g_egai_w6_orbit_turn_scale;
extern f32 g_egai_w6_yaw_thresh_0;
extern f32 g_egai_w6_yaw_scale_0;
extern f32 g_egai_w6_yaw_target_0;
extern f32 g_egai_w6_yaw_thresh_1;
extern f32 g_egai_w6_yaw_scale_1;
extern f32 g_egai_w6_yaw_target_1;
extern f32 g_egai_w6_yaw_thresh_2;
extern f32 g_egai_w6_yaw_scale_2;
extern f32 g_egai_w6_yaw_target_2;
extern f32 g_egai_w6_yaw_thresh_3;
extern f32 g_egai_w6_yaw_scale_3;
extern f32 g_egai_w6_yaw_thresh_4;
extern f32 g_egai_w6_yaw_scale_4;
extern f32 g_egai_w6_yaw_target_4;
extern f32 g_egai_w6_yaw_thresh_5;
extern f32 g_egai_w6_yaw_scale_5;
extern f32 g_egai_w6_yaw_target_5;
extern f32 g_egai_w6_yaw_scale_6;
extern f32 g_egai_w6_yaw_target_6;
extern f32 g_egai_w6_yaw_scale_far;
extern f32 g_egai_w6_spin_yaw_step;
extern f32 g_egai_w6_bounce_yaw_step;
extern f32 g_egai_w6_drop_vel_x_a;
extern f32 g_egai_w6_target_x;
extern f32 g_egai_w6_target_z;
extern f32 g_egai_w6_drop_vel_x_b;
extern s32 g_egai_w6_render_pipeline_ready;
extern u8 g_egai_w6_actor_slice_pool[];

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 sqrtf(f32 value);
extern f32 atan2f(f32 y, f32 x);
extern void atof(s32 sound_id);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
extern void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
extern void EgCore_AddOverlayPoints(s32 tier);
extern void EgCore_ScrollModelUvCoords(void *model_view, s32 delta_u, s32 delta_v);
extern s32 EgField_UpdateEntityAnim(EgAiEntity *entity, s32 anim_id, s32 step_param);
extern void *EgField_AdvancePacketChainA(void *packet, u32 count);
extern void *EgField_OffsetTexPacketChain(void *head, u32 tbp_offset, u32 cbp_offset, u32 count);
extern void *EgField_AdvancePacketChainB(void *packet, u32 count);
extern void EgField_OpenEntityText(EgAiEntity *entity);
extern void EgEquip_UpdateEntityVisualScale(EgAiEntity *entity, const EgAiState *state);
extern void EgEquip_IncrementActiveCount(EgAiEntity *entity);
extern EgAiWorldObject *EgActor_FindNearbyWorldObject(void);
extern s32 EgScript_AllocSlotTag(s32 tag);
extern void EgCombat_InitRenderMemoryPools(s32 pool_mode);
extern u32 EgCombat_AllocRenderSlot(u8 index, u8 channel, u8 priority);
extern u32 EgCombat_AllocAltRenderSlot(u8 index, u8 channel, u8 priority);
extern s32 EgCombat_UpdateAllRenderSlots(s32 param);
extern void EgMenu_DrawTransitionScreen(s32 mode);
extern u8 *EgMenu_InitAssetTables(u8 *cursor, s32 table_type);
extern void EgRender_FlushBuffers(u32 script_id, void *param);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgWorld_StepVec3Towards(const EgAiVec3 *target, EgAiVec3 *current, f32 step);
extern void EgWorld_ReleaseEntitySound(EgAiEntity *owner);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgUtil_PollCdStream(s32 wait_until_done);
extern s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);

extern void func_0011E170(void *ctx, s32 mode, s32 param_a, s32 param_b);
extern void func_0011E458(EgAiEntity *slot, EgAiEntityTemplate *tmpl, s32 mode, const EgAiEntity *owner, s32 param_4, s32 param_5);
extern void func_001382C8(EgAiEntity *entity);
extern void func_0013E1D0(EgAiEntity *entity, EgAiState *state);
extern void func_0013E2B8(EgAiEntity *entity, EgAiState *state, s32 mode, s32 param_3);
extern void func_0013ECF8(void *a, void *b);
extern void func_0014DAF0(EgAiEntity *entity);
extern void func_0014DBB8(EgAiEntity *entity);
extern s32 func_0014E1E0(s32 item_id, s32 mode, s32 flags);
extern void func_0016E840(void);
extern void func_0016E850(void);
extern EgAiSpawnedParticle *func_001702B0(EgAiEntity *entity, s32 kind, s32 flags, s32 lifetime, const EgAiVec4 *pos, const EgAiVec4 *rot, void (*callback)(void *, void *), f32 speed);
extern void func_00194458(void);
extern s32 func_001A8470(EgAiSpawnPos *spawn_pos, s32 sound_handle, s32 channel, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7, s32 param_8);
extern f32 func_001B0380(f32 angle_a, f32 angle_b);
extern void func_001B06B8(s32 channel, u32 buffer_addr, s32 mode, s32 transfer_size);

static inline EgAiEntity *egai_w6_slot_to_entity(EgAiDynamicSlot *slot) {
    return (EgAiEntity *)(void *)slot;
}

static inline u32 *egai_w6_entity_words(EgAiEntity *entity) {
    return (u32 *)(void *)entity;
}

static inline u32 *egai_w6_slot_words(EgAiDynamicSlot *slot) {
    return (u32 *)(void *)slot;
}

static inline const EgAiVec3 *egai_w6_state_pos_d0(const EgAiState *state) {
    return &state->pos_d0;
}

static inline EgAiVec3 *egai_w6_entity_pos_vec3(EgAiEntity *entity) {
    return (EgAiVec3 *)(void *)&entity->pos_00;
}

static inline void egai_w6_set_slot_byte2(EgAiSlotEntry *entry, u8 val) {
    entry->word0 = (entry->word0 & ~0x00FF0000U) | ((u32)val << 16);
}

static inline u16 egai_w6_group_slot_offset(const u8 *table, s32 group, s32 slot) {
    const u8 *row = table + (group * 0x28) + (slot * 4);
    return *(const u16 *)(const void *)row;
}

static inline u16 egai_w6_group_extra_offset(const u8 *table) {
    return *(const u16 *)(const void *)(table + 0x20);
}

static inline void egai_w6_set_draw_slice_slot_pool(s32 slot_index) {
    g_egcore_draw_slice_cursor = (void *)&g_egai_w6_actor_slice_pool[slot_index << EG_AI_W6_ACTOR_SLICE_SHIFT];
}

static inline u32 egai_w6_align_slice_cursor(u32 extra_bytes) {
    u32 cur = (u32)(uintptr_t)g_egcore_draw_slice_cursor + extra_bytes;
    u32 aligned = Memory_AlignUp(cur, 0x10U);
    g_egcore_draw_slice_cursor = (void *)(uintptr_t)aligned;
    return aligned;
}

static inline u32 egai_w6_align_pool_cursor(void) {
    u32 aligned = Memory_AlignUp((u32)(uintptr_t)g_egcore_draw_pool_cursor, 0x10U);
    g_egcore_draw_pool_cursor = (u32 *)(uintptr_t)aligned;
    return aligned;
}

static inline u32 *egai_w6_ptr_to_u32_ptr(u32 addr) {
    return (u32 *)(uintptr_t)addr;
}

static inline void *egai_w6_addr_to_ptr(u32 addr) {
    return (void *)(uintptr_t)addr;
}

static inline u32 egai_w6_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void egai_w6_advance_slice_cursor(s32 delta) {
    u32 addr = (u32)(uintptr_t)g_egcore_draw_slice_cursor + (u32)delta;
    g_egcore_draw_slice_cursor = (void *)(uintptr_t)addr;
}

static inline u8 *egai_w6_pool_bytes_offset(u32 *ptr, s32 byte_off) {
    return ((u8 *)(void *)ptr) + byte_off;
}

static inline u32 *egai_w6_bytes_to_u32_ptr(u8 *ptr) {
    return (u32 *)(void *)ptr;
}

static inline u8 *egai_w6_pool_cursor_bytes(void) {
    return (u8 *)(void *)g_egcore_draw_pool_cursor;
}

static inline void egai_w6_set_pool_cursor_from_bytes(u8 *ptr) {
    g_egcore_draw_pool_cursor = (u32 *)(void *)ptr;
}

static inline EgAiRenderSlot *egai_w6_render_slot_at(s32 tag) {
    u8 *base = (u8 *)g_egscript_render_slot_pool;
    return (EgAiRenderSlot *)(void *)(base + (tag << 6));
}

static inline u32 *egai_w6_zero_u32_ptr(void *ptr) {
    return (u32 *)ptr;
}

static inline u32 *egai_w6_tmpl_u32_ptr(EgAiEntityTemplate *tmpl) {
    return (u32 *)(void *)tmpl;
}

static inline u32 *egai_w6_presets_u32_ptr(EgAiEffectPreset *presets) {
    return (u32 *)(void *)presets;
}

void EgAi_UpdateEntityOrbitBobAndSpawn(EgAiEntity *entity, EgAiState *state);
void EgAi_UpdateEntityDeathAndPhase(EgAiEntity *entity, EgAiState *state);
void EgAi_UpdateCompanionBehavior(EgAiEntity *entity, EgAiState *state);
void EgAi_RebuildInventorySlotEntries(void);
void EgAi_CollectDropReward(EgAiEntity *entity);
void EgAi_UpdateAllDynamicEntities(void);
s32 EgAi_SpawnDynamicEntity(EgAiEntity *owner, s32 entity_id, s32 force_replace);
s32 EgAi_TrySpawnChestOrDrop(EgAiEntity *owner, s32 entity_id);
void EgAi_LoadPartyStageResources(void);
void EgAi_InitPartyRenderPipeline(s32 mode);

#endif /* EG_AI_ENTITY_SPAWN_DROP_H */
