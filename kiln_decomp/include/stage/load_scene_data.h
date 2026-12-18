#ifndef EG_STAGE_LOAD_SCENE_DATA_H
#define EG_STAGE_LOAD_SCENE_DATA_H

#include <stdint.h>
#include <string.h>
#include "common.h"

#define EGSTAGE_W9_PAD_REPEAT_MIN 0x1FU
#define EGSTAGE_W9_PAD_FAST_REPEAT_MIN 0x94U
#define EGSTAGE_W9_LAYER_SPAWN_COUNT 32
#define EGSTAGE_W9_STATIC_NODE_COUNT 32
#define EGSTAGE_W9_SPAWN_TMPL_A_COUNT 8
#define EGSTAGE_W9_SPAWN_TMPL_B_COUNT 16
#define EGSTAGE_W9_SPU_BASE_ADDR 0x00124810U

typedef void (*EgStageW9VoidCb)(void);

typedef struct EgStageW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgStageW9Vec4;

typedef struct EgStageW9PadInput {
    u8 dir_up;
    u8 dir_down;
    u8 dir_left;
    u8 dir_right;
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
    u8 pad_08[0x2F];
    u8 analog_37;
    u8 pad_38[0x08];
    u8 ctrl_type_40;
    u8 pad_41[0x0F];
} EgStageW9PadInput;

typedef struct EgStageW9TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const u8 *text;
} EgStageW9TextBoxState;

typedef struct EgStageW9OptionsState {
    u8 pad_00[8];
    EgStageW9TextBoxState text_box;
    u8 pad_18;
    u8 cursor_row;
    u8 cursor_col;
    u8 pressure_val;
    u8 pressure_active;
    u8 pad_1d[3];
    u8 swap_active;
    u8 btn_slot_a;
    u8 btn_slot_b;
    u8 pad_23;
} EgStageW9OptionsState;

typedef struct EgStageW9SubMenu {
    u8 pad_000[0x391];
    u8 menu_state;
    u8 repeat_state;
    u8 pad_393[5];
    EgStageW9TextBoxState text_box_398;
    EgStageW9TextBoxState text_box_3a8;
    u8 pad_3b8[0xF4];
    EgStageW9OptionsState options;
} EgStageW9SubMenu;

typedef struct EgStageW9PartyStatus {
    u8 flags_00;
    u8 bgm_vol_01;
    u8 se_vol_02;
    u8 pressure_03;
    u8 pad_04[0x88];
    u8 tint_rgb_8c[3];
    u8 pad_8f;
} EgStageW9PartyStatus;

typedef struct EgStageW9HudOverlay {
    u32 pad_00;
    u32 window_tint_04;
    u8 pad_08[0x24];
    u32 flags_2c;
    u8 pad_30[0x14];
    u8 btn_map_44[12];
} EgStageW9HudOverlay;

typedef struct EgStageW9ModelFlags24 {
    u8 random_anim_mode_00;
    u8 proj_variant_alt_01;
    u8 pad_02[4];
    u8 proj_variant_base_06;
    u8 pad_07[0x19];
    u16 flags_20;
} EgStageW9ModelFlags24;

typedef struct EgStageW9ModelMeta {
    u8 pad_00;
    u8 has_anim_state_01;
    s16 id_02;
    u8 flags_04;
    u8 pad_05[0x1F];
    EgStageW9ModelFlags24 *flags_24;
    u32 probe_28;
} EgStageW9ModelMeta;

typedef struct EgStageW9AnimState {
    u8 pad_00[8];
    u16 duration_08;
    u16 pad_0a;
} EgStageW9AnimState;

typedef struct EgStageW9TemplateMeta {
    u8 pad_00[2];
    u16 u16_02;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 f10;
    u8 pad_14[0x11E];
    u8 tex_count_132;
    u8 pad_133;
    u8 b134;
} EgStageW9TemplateMeta;

typedef struct EgStageW9InvItem {
    u8 pad_00[0x19];
    u8 tex_count_19;
} EgStageW9InvItem;

typedef struct EgStageW9RigSlot {
    u8 pad_00[2];
    s16 id_02;
    u8 pad_04[0x20];
    void *tex_ptr_24;
    void *extra_ptr_28;
    u8 pad_2c[4];
    void *anim_ptr_30;
    u8 pad_34[0x0C];
} EgStageW9RigSlot;

typedef struct EgStageW9EntityNode1B0 {
    EgStageW9Vec4 pos;
    EgStageW9Vec4 prev_pos;
    EgStageW9Vec4 rot;
    EgStageW9Vec4 scale;
    u8 pad_40[0xD0];
    EgStageW9ModelMeta *meta_110;
    u32 pad_114;
    EgStageW9AnimState *anim_118;
    u32 pad_11c;
    u32 pad_120;
    EgStageW9VoidCb cb_124;
    EgStageW9VoidCb cb_128;
    EgStageW9VoidCb cb_12c;
    EgStageW9VoidCb cb_130;
    u8 pad_134[8];
    s16 id_13c;
    u8 pad_13e[5];
    u8 dead_flag_143;
    u8 pad_144;
    u8 dirty_state_145;
    u8 pad_146;
    u8 proj_variant_147;
    u32 param_148;
    u8 pad_14c[4];
    u8 scene_flag_150;
    u8 pad_151[6];
    u8 sfx_id_157;
    u8 reward_flag_158;
    u8 pad_159[0x57];
} EgStageW9EntityNode1B0;

typedef struct EgStageW9EntityNode200 {
    EgStageW9EntityNode1B0 base;
    u8 pad_1b0[0x20];
    u32 probe_1d0[4];
    u8 b1e0;
    u8 b1e1;
    u8 pad_1e2[2];
    u16 u16_1e4;
    u8 b1e6;
    u8 b1e7;
    u8 b1e8;
    u8 b1e9;
    u8 b1ea;
    u8 pad_1eb;
    u8 b1ec;
    u8 b1ed;
    u8 pad_1ee[2];
    u8 flags_1f0[8];
    u8 pad_1f8[4];
    u8 *str_1fc;
} EgStageW9EntityNode200;

typedef struct EgStageW9EntityNode220 {
    EgStageW9EntityNode1B0 base;
    u8 pad_1b0[0x40];
    u8 b1f0;
    u8 b1f1;
    u8 b1f2;
    u8 b1f3;
    u16 u16_1f4;
    u8 b1f6;
    u8 b1f7;
    u8 b1f8;
    u8 pad_1f9[7];
    u16 u16_200;
    u8 pad_202[2];
    f32 f204;
    f32 f208;
    f32 f20c;
    u8 pad_210[2];
    u8 b212;
    u8 pad_213[8];
    u8 b21b;
    u8 b21c;
    u8 pad_21d[3];
} EgStageW9EntityNode220;

typedef struct EgStageW9EquipEnvState {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    u8 pad_20[8];
    u8 b28;
    u8 b29;
    u8 b2a;
    u8 pad_2b[9];
    f32 f34;
    u8 pad_38[4];
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 pad_3f[0x171];
} EgStageW9EquipEnvState;

typedef struct EgStageW9LayerSpawnEntry {
    u16 u16_00;
    u16 u16_02;
    f32 f04;
    u32 pad_08;
    u32 pad_0c;
} EgStageW9LayerSpawnEntry;

typedef struct EgStageW9SpawnOffsetEntry {
    u8 b00;
    u8 b01;
    u8 b02;
    u8 b03;
    u16 u16_04;
    u8 b06;
    u8 b07;
    u8 b08;
    u8 pad_09[7];
} EgStageW9SpawnOffsetEntry;

typedef struct EgStageW9StageRecordA {
    f32 x;
    f32 y;
    f32 z;
    u32 param_0c;
    u8 pad_10;
    u8 angle_11;
    u16 rig_id_12;
    u8 b14;
    u8 b15;
    u8 pad_16[10];
} EgStageW9StageRecordA;

typedef struct EgStageW9StageRecordB {
    u8 pad_00;
    u8 b01;
    u16 rig_id_02;
    f32 x;
    f32 y;
    f32 z;
    f32 rot_y;
    u32 param_14;
    u8 b18;
    u8 b19;
    u8 b1a;
    u8 b1b;
    u16 u16_1c;
    u8 b1e;
    u8 b1f;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
    f32 f24;
    f32 f28;
    u8 str_2c[0x14];
} EgStageW9StageRecordB;

typedef struct EgStageW9StageRecordC {
    u8 pad_00[2];
    u16 rig_id_02;
    f32 x;
    f32 y;
    f32 z;
    f32 rot_y;
    u32 param_14;
    u8 b18;
    u8 b19;
    u8 b1a;
    u8 b1b;
    u16 u16_1c;
    u8 b1e;
    u8 b1f;
    u8 b20;
    u8 b21;
    u8 pad_22[4];
    u16 u16_26;
    f32 f28;
    f32 f2c;
    u8 pad_30[0x20];
} EgStageW9StageRecordC;

typedef struct EgStageW9StageRecordD {
    u8 pad_00[2];
    u16 rig_id_02;
    f32 x;
    f32 y;
    f32 z;
    f32 rot_y;
    u32 param_14;
    u8 b18;
    u8 b19;
    u8 b1a;
    u8 pad_1b;
    u8 b1c;
    u8 pad_1d[0x13];
} EgStageW9StageRecordD;

_Static_assert(sizeof(EgStageW9Vec4) == 0x10, "EgStageW9Vec4 size");
_Static_assert(sizeof(EgStageW9PadInput) == 0x50, "EgStageW9PadInput size");
_Static_assert(sizeof(EgStageW9PartyStatus) == 0x90, "EgStageW9PartyStatus size");
_Static_assert(sizeof(EgStageW9HudOverlay) == 0x50, "EgStageW9HudOverlay size");
_Static_assert(sizeof(EgStageW9EquipEnvState) == 0x1B0, "EgStageW9EquipEnvState size");
_Static_assert(sizeof(EgStageW9LayerSpawnEntry) == 0x10, "EgStageW9LayerSpawnEntry size");
_Static_assert(sizeof(EgStageW9SpawnOffsetEntry) == 0x10, "EgStageW9SpawnOffsetEntry size");
_Static_assert(sizeof(EgStageW9StageRecordA) == 0x20, "EgStageW9StageRecordA size");
_Static_assert(sizeof(EgStageW9StageRecordB) == 0x40, "EgStageW9StageRecordB size");
_Static_assert(sizeof(EgStageW9StageRecordC) == 0x50, "EgStageW9StageRecordC size");
_Static_assert(sizeof(EgStageW9StageRecordD) == 0x30, "EgStageW9StageRecordD size");

/* Existing canonical globals */
extern EgStageW9PadInput g_egcombat_color_slots[2];
extern s32 g_egfield_warp_sound_handle;
extern EgStageW9HudOverlay g_egcore_hud_overlay;
extern EgStageW9PartyStatus g_egcore_party_status;
extern u8 g_egcombat_w6_bgm_base_volume;
extern u32 g_egcore_draw_pool_cursor;
extern u32 g_egcore_draw_slice_cursor;
extern u8 *g_egfield_w7_equip_mesh_table_ptr;
extern u32 g_eganim_w8_state_flag_a;
extern u32 g_eganim_w8_state_flag_b;
extern void *g_egrender_script_table;
extern u32 g_egrender_script_count;
extern const void *g_egcore_hud_tex_cfg;
extern u8 *g_egboot_scratch_bank_ptr_0;
extern EgStageW9RigSlot g_egactor_spawn_templates[EGSTAGE_W9_SPAWN_TMPL_A_COUNT];
extern EgStageW9RigSlot g_egai_w6_entity_tmpl_hi[EGSTAGE_W9_SPAWN_TMPL_B_COUNT];
extern EgStageW9RigSlot *g_egscript_render_slot_pool;
extern EgStageW9TemplateMeta *g_eganim_slot_list[];
extern EgStageW9InvItem *g_egscript_inventory_blocks[];
extern u8 g_egactor_lookup_table_a[];
extern EgStageW9EntityNode220 *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern EgStageW9EntityNode200 *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern EgStageW9EntityNode1B0 g_egboot_root_scene_node;
extern EgStageW9EquipEnvState g_egequip_env_state;
extern EgStageW9LayerSpawnEntry g_egequip_w7_layer_spawn_table[EGSTAGE_W9_LAYER_SPAWN_COUNT];
extern EgStageW9EntityNode220 g_egboot_static_nodes_220[EGSTAGE_W9_STATIC_NODE_COUNT];
extern EgStageW9EntityNode1B0 g_egboot_static_nodes_1b0[EGSTAGE_W9_STATIC_NODE_COUNT];
extern EgStageW9SpawnOffsetEntry g_egactor_spawn_offsets[EGSTAGE_W9_SPAWN_TMPL_A_COUNT];
extern u32 g_egequip_work_buffer_ptrs[EGSTAGE_W9_STATIC_NODE_COUNT];

/* New globals in Band 0x15 Wave 9 */
extern u32 g_egstage_w9_party_probe_a[4];
extern u32 g_egstage_w9_party_probe_b[4];
extern EgStageW9RigSlot g_egstage_w9_party_rig_a;
extern u32 g_egstage_w9_party_work_a[0x54];
extern EgStageW9RigSlot g_egstage_w9_party_rig_b;
extern u32 g_egstage_w9_party_work_b[0x54];
extern u32 g_egstage_w9_sound_handle_1;
extern u32 g_egstage_w9_sound_handle_tbl[16];
extern EgStageW9RigSlot *g_egstage_w9_rig_a_list;
extern EgStageW9RigSlot *g_egstage_w9_rig_b_list;
extern s32 g_egstage_w9_rig_a_count;
extern s32 g_egstage_w9_rig_b_count;
extern f32 g_egstage_w9_env_scalar_b0;
extern f32 g_egstage_w9_env_scalar_b4;
extern u32 *g_egstage_w9_stage_script_ptr;
extern u8 *g_egstage_w9_sound_bank_a;
extern u8 *g_egstage_w9_sound_bank_b;

/* External callees */
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern const u8 *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgCombat_InitTextBox(EgStageW9TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const u8 *text);
extern void Math_StepTowardU8(u8 target, u8 *value, u8 step);
extern void EgWorld_StartStageBgm(s32 volume);
extern void EgWorld_SetBgmMasterVolume(s32 volume);
extern void EgWorld_ResumeSoundSlots(void);
extern void EgWorld_PauseSoundSlots(void);
extern void *memset(void *dst, s32 val, size_t len);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern void EgUtil_StartCdRead(s32 channel, u32 buf_addr, u32 offset, u32 size);
extern void EgScript_WaitUntilReady(s32 wait_mode);
extern void *EgField_AdvancePacketChainA(void *packet, u32 count);
extern void *EgField_OffsetTexPacketChain(void *head, u32 tbp_offset, u32 cbp_offset, u32 count);
extern s32 EgScript_AllocSlotTag(s32 tag);
extern s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count);
extern void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
extern void EgCore_InitDrawSlot(void *rig, s32 kind, s32 item_id, s32 slot_idx);
extern s32 EgCore_InitEntitySlot(void *node, void *rig, s32 kind, const EgStageW9Vec4 *pos, const EgStageW9Vec4 *rot, const EgStageW9Vec4 *scale);
extern void EgField_AllocTrackLink(void *rig, s32 target_id);
extern void EgCore_ScrollModelUvCoords(void *rig, s32 delta_u, s32 delta_v);
extern void EgMenu_InitActionTimeline(u32 *probe, u32 val);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgMenu_RebuildPlayer1FullEquipSlots(void);
extern void EgAi_InitPartyRenderPipeline(s32 mode);
extern void EgBoot_FlushRenderPasses(s32 a, s32 b, s32 c);
extern void EgCombat_FlushPendingVoiceSlots(void);
extern void EgWorld_ReloadSoundHandleBank(u32 *handle_ptr, u8 *bank_ptr, u32 spu_addr);
extern void EgWorld_PollAndReleaseActiveVoice(s32 mode);
extern void EgStage_InitLightingAndFog(
    f32 dir_x, f32 dir_y, f32 dir_z,
    f32 col_r, f32 col_g, f32 col_b,
    f32 param_00, f32 param_04, f32 param_08,
    s32 flag_3c, s32 flag_3e, f32 fog_34);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 rand(void);
extern void EgField_StepEntityAnimRepeat(void *node, s32 frame, s32 step_param);
extern size_t strlen(const char *s);
extern void EgEquip_InitActorByPattern(void *node);
extern void EgField_BuildActorSpatialGrid(void);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void EgAi_InitEquipItemInstance(void *node);
extern void EgField_InitEntityShadowWork(void *node);
extern void EgStage_UpdateSceneNodeCollisions(void);
extern void EgBoot_LightVertsFloat(void);
extern void EgBoot_SubmitEntityGifLitUnprojected(void);
extern void EgBoot_TransformProjectVerts(void);
extern void EgBoot_TransformProjectVertsWave(void);
extern void EgBoot_TransformProjectVertsSkyHorizon(void);
extern void EgBoot_ProjectWaterReflectVerts(void);
extern void EgBoot_TransformProjectVertsFog(void);
extern void EgCore_TransformProjectVertsFogWave(void);
extern void EgCore_TransformProjectVertsFogSkyHorizon(void);
extern void EgCore_TransformProjectVertsSkyHorizonFog(void);
extern void EgBoot_SubmitEntityGifTexturedLit(void);

static inline s32 egstage_w9_pad_repeat_pressed(u8 val) {
    return (val == 1U) || ((val >= EGSTAGE_W9_PAD_REPEAT_MIN) && ((val & 3U) == 0U));
}

static inline s32 egstage_w9_pad_fast_repeat_pressed(u8 val) {
    return (val == 1U) ||
           ((val >= EGSTAGE_W9_PAD_REPEAT_MIN) &&
            (((val & 3U) == 0U) || (val >= EGSTAGE_W9_PAD_FAST_REPEAT_MIN)));
}

static inline u32 egstage_w9_pad_confirm_cross_cancel_mask(const EgStageW9PadInput *pad) {
    u32 word;
    memcpy(&word, &pad->btn_confirm, sizeof(word));
    return word & 0xFF00FFFFU;
}

static inline u32 *egstage_w9_u32_ptr_from_addr(u32 addr) {
    return (u32 *)(uintptr_t)addr;
}

static inline void *egstage_w9_ptr_from_addr(u32 addr) {
    return (void *)(uintptr_t)addr;
}

static inline u8 *egstage_w9_u8_ptr_from_addr(u32 addr) {
    return (u8 *)(uintptr_t)addr;
}

static inline u32 egstage_w9_addr_from_ptr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egstage_w9_read_stage_tbl_u32(s32 stage_id, u32 field_off) {
    u32 val;
    const u8 *base = g_egfield_w7_equip_mesh_table_ptr + 0xFA00U + ((u32)stage_id << 5) + field_off;
    memcpy(&val, base, sizeof(val));
    return val;
}

static inline u32 egstage_w9_read_u32_at(const u8 *base, u32 off) {
    u32 val;
    memcpy(&val, base + off, sizeof(val));
    return val;
}

static inline u16 egstage_w9_read_u16_at(const u8 *base, u32 off) {
    u16 val;
    memcpy(&val, base + off, sizeof(val));
    return val;
}

static inline const u32 *egstage_w9_u32_const_ptr(const u8 *ptr) {
    return (const u32 *)(const void *)ptr;
}

static inline u32 *egstage_w9_u32_ptr(u8 *ptr) {
    return (u32 *)(void *)ptr;
}

static inline EgStageW9RigSlot *egstage_w9_rig_slot_ptr(u32 addr) {
    return (EgStageW9RigSlot *)(uintptr_t)addr;
}

static inline EgStageW9EntityNode220 *egstage_w9_node220_ptr(u32 addr) {
    return (EgStageW9EntityNode220 *)(uintptr_t)addr;
}

static inline EgStageW9EntityNode200 *egstage_w9_node200_ptr(u32 addr) {
    return (EgStageW9EntityNode200 *)(uintptr_t)addr;
}

static inline EgStageW9TemplateMeta *egstage_w9_tmpl_meta_ptr(const void *ptr) {
    return (EgStageW9TemplateMeta *)(uintptr_t)ptr;
}

static inline EgStageW9InvItem *egstage_w9_lookup_inv_block(s32 item_id) {
    s32 quot = item_id / 10;
    s32 rem = item_id % 10;
    u32 ptr_idx = (u32)((quot << 1) + rem);
    return g_egscript_inventory_blocks[ptr_idx];
}

static inline const EgStageW9StageRecordA *egstage_w9_record_a(const u8 *base, s32 index) {
    return (const EgStageW9StageRecordA *)(const void *)(base + ((u32)index * 0x20U));
}

static inline const EgStageW9StageRecordB *egstage_w9_record_b(const u8 *base, s32 index) {
    return (const EgStageW9StageRecordB *)(const void *)(base + ((u32)index * 0x40U));
}

static inline const EgStageW9StageRecordC *egstage_w9_record_c(const u8 *base, s32 index) {
    return (const EgStageW9StageRecordC *)(const void *)(base + ((u32)index * 0x50U));
}

static inline const EgStageW9StageRecordD *egstage_w9_record_d(const u8 *base, s32 index) {
    return (const EgStageW9StageRecordD *)(const void *)(base + ((u32)index * 0x30U));
}

static inline void egstage_w9_set_node200_flags(EgStageW9EntityNode200 *node, u8 b21, u8 b22, u16 low_flags) {
    u64 packed;
    memcpy(&packed, node->flags_1f0, sizeof(packed));
    packed &= ~(1ULL << 32);
    packed |= ((u64)(b21 & 1U)) << 32;
    packed &= ~(3ULL << 34);
    packed |= ((u64)(b22 & 3U)) << 34;
    packed = (packed & ~0xFFFFULL) | (u64)low_flags;
    memcpy(node->flags_1f0, &packed, sizeof(packed));
}

static inline const char *egstage_w9_cstr(const u8 *bytes) {
    return (const char *)(const void *)bytes;
}

static inline u8 *egstage_w9_party_work_u8(u32 *work) {
    return (u8 *)(void *)work;
}

void EgStage_LoadStageSceneData(s32 stage_id);
void EgStage_UpdateOptionsMenuInput(EgStageW9SubMenu *submenu);

#endif /* EG_STAGE_LOAD_SCENE_DATA_H */
