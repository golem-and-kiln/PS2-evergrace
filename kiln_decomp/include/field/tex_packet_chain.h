#ifndef EG_FIELD_TEX_PACKET_CHAIN_H
#define EG_FIELD_TEX_PACKET_CHAIN_H

#include "common.h"

#define EGFIELD_W10_EQUIP_SLOT_COUNT 15
#define EGFIELD_W10_SPAWN_SLOT_COUNT 40

typedef struct EgFieldW10Actor EgFieldW10Actor;

typedef struct EgFieldW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW10Vec4;

typedef struct EgFieldW10MeshBounds {
    f32 radius_x;
    u8 reserved_04[8];
    f32 top_y;
    f32 bottom_y;
} EgFieldW10MeshBounds;

typedef struct EgFieldW10EntityInfo {
    u8 reserved_00[0x10];
    u8 flags_10;
    u8 flags_11;
    u8 flags_12;
    u8 reserved_13[0x2D];
    u8 kind_40;
    u8 reserved_41[0xF3];
    u8 range_mode_134;
} EgFieldW10EntityInfo;

typedef struct EgFieldW10Rig {
    u8 reserved_00[0x18];
    void *mesh_18;
    EgFieldW10MeshBounds *bounds_1c;
    u32 reserved_20;
    EgFieldW10EntityInfo *info_24;
} EgFieldW10Rig;

typedef struct EgFieldW10ShadowWork {
    f32 scale_00;
    u32 reserved_04[3];
    union {
        EgFieldW10Actor **list_10;
        f32 weight_10;
    } slot_10;
    void *buf_14;
    EgFieldW10Actor *lowest_entity_18;
    f32 range_1c;
} EgFieldW10ShadowWork;

typedef struct EgFieldW10TargetSub {
    u8 reserved_00[4];
    f32 y;
    u8 reserved_08[0x14];
    f32 speed_scale_1c;
} EgFieldW10TargetSub;

struct EgFieldW10Actor {
    EgFieldW10Vec4 pos;
    u8 reserved_10[0x20];
    f32 scale_x_30;
    f32 scale_y_34;
    u8 reserved_38[0xD8];
    EgFieldW10Rig *rig;
    u32 reserved_114;
    EgFieldW10TargetSub *sub_118;
    EgFieldW10ShadowWork *shadow_11c;
    u8 reserved_120[0x21];
    u8 mode_141;
    u8 reserved_142[0x76];
    f32 slope_1b8;
    u8 reserved_1bc[0x2C];
    u8 reward_bit_1e8;
    u8 reserved_1e9[0x09];
    u8 voice_id_1f2;
    u8 reserved_1f3[0x15];
    f32 radius_208;
    u8 reserved_20c[0x86];
    u8 voice_id_292;
    u8 reserved_293[0x13];
    s16 timer_2a6;
    f32 range_2a8;
    f32 body_radius_2ac;
};

typedef struct EgFieldW10PlayerStatus {
    u8 reserved_00[2];
    u8 slope_override_02;
    u8 reserved_03;
    f32 move_speed_04;
    u8 reserved_08[0x0C];
    f32 move_anim_speed_14;
    s32 timer_18;
    s32 timer_1c;
    u8 reserved_20[0x20];
    u8 action_mode_40;
    u8 idle_frames_41;
    u8 reserved_42[2];
    f32 scatter_angle_44;
    u8 reserved_48[0x18];
    u8 dash_frames_60;
    u8 non_dash_frames_61;
    u8 reserved_62[0x0E];
    s8 queue_idx_70;
    u8 cur_action_71;
    s8 queued_action_72;
    s8 queue_state_73;
    u8 reset_guard_74;
    u8 skill_cancel_flag_75;
    u8 skill_active_flag_76;
    u8 skill_marker_flag_77;
    u32 reserved_78;
    u32 action_state_7c;
    EgFieldW10Actor *target_80;
    s8 action_queue_84[5];
    u8 reserved_89[7];
    u32 action_param_90;
    u32 charge_ratio_94;
    u8 reserved_98;
    u8 queue_expire_flag_99;
    u16 timer_9a;
    u32 timer_9c;
    u8 reserved_a0[0x30];
    u8 crouch_flag_d0;
    u8 crouch_end_d1;
    u8 reserved_d2[2];
    u32 crouch_timer_d4;
    u8 reserved_d8[8];
    u8 lock_flag_e0;
    u8 lock_flag_e1;
    u8 reserved_e2[2];
    f32 target_dist_e4;
    u32 reserved_e8;
    f32 target_yaw_ec;
    u8 reserved_f0[8];
    EgFieldW10Actor *target_f8;
    EgFieldW10Actor *target_fc;
    u8 reserved_100[0x10];
    u8 target_mode_110;
    u8 target_submode_111;
    u8 reserved_112[6];
    EgFieldW10Actor *target_118;
    u8 reserved_11c[0xAA];
    s8 special_skill_flag_1c6;
    u8 reserved_1c7[0x49];
    u8 warp_flag_210;
    u8 reserved_211[3];
    EgFieldW10Actor *warp_target_214;
    u8 reserved_218[0x7A];
    u8 voice_id_292;
    u8 reserved_293;
} EgFieldW10PlayerStatus;

typedef struct EgFieldW10ColorSlots {
    u8 reserved_00[0x18];
    f32 stick_mag_18;
    f32 stick_angle_1c;
    u8 reserved_20[8];
    f32 trigger_28;
    u8 reserved_2c[0x14];
    u8 pad_mode_40;
} EgFieldW10ColorSlots;

typedef struct EgFieldW10EquipSlot {
    u8 reserved_000[0x110];
    EgFieldW10Rig *rig_part;
    u8 reserved_114[0x3C];
} EgFieldW10EquipSlot;

typedef struct EgFieldW10PartyStatus {
    u32 parity;
    u8 reserved_04[0x60];
    u16 slot_64[2];
    u8 reserved_68[4];
    u16 slot_6c[2];
    u8 reserved_70[0x0C];
    u8 slot_7c[2][8];
} EgFieldW10PartyStatus;

typedef struct EgFieldW10HudOverlay {
    u8 reserved_00[0x13];
    u8 active_slot[2];
} EgFieldW10HudOverlay;

typedef struct EgFieldW10TexPacket {
    u32 byte_stride;
    u32 reserved_04[3];
    u64 tex0;
} EgFieldW10TexPacket;

typedef struct EgFieldW10GsTexHeader {
    u32 total_size;
    u32 image_size;
    u32 reserved_08[2];
    u64 tex0;
} EgFieldW10GsTexHeader;

/* Canonical globals */
extern EgFieldW10PlayerStatus g_egfield_player_status;
extern EgFieldW10ColorSlots g_egcombat_color_slots;
extern EgFieldW10Actor g_egfield_spawn_pos;
extern EgFieldW10EquipSlot g_egfield_equip_slots[EGFIELD_W10_EQUIP_SLOT_COUNT];
extern EgFieldW10PartyStatus g_egcore_party_status;
extern EgFieldW10HudOverlay g_egcore_hud_overlay;
extern EgFieldW10Vec4 g_egmenu_fx_zero_vec;
extern u8 g_egfield_spawn_slots_c[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_i[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_j[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_l[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_m[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_n[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern u8 g_egfield_spawn_slots_o[EGFIELD_W10_SPAWN_SLOT_COUNT];
extern s32 g_egworld_slot_value_00;
extern s32 g_egworld_slot_value_01;
extern s32 g_egworld_slot_value_02;
extern s32 g_egworld_slot_value_03;
extern s32 g_egworld_slot_value_08;
extern s32 g_egworld_slot_value_09;
extern s32 g_egworld_slot_value_10;
extern s32 g_egworld_slot_value_11;
extern s32 g_egworld_slot_value_12;
extern s32 g_egequip_default_state_id;
extern s32 g_egfield_warp_sound_handle;
extern s32 g_egequip_reward_table;
extern void *g_egcore_draw_slice_cursor;
extern u8 *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;

/* New wave-local global */
extern s32 g_egfield_w10_action_idle_flag;

/* Canonical callees */
extern void EgField_RebuildActiveEquipRenderSlots(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void atof(s32 sound_id);
extern void EgField_TriggerWarpMarkerEffect(void);
extern s32 ActorModel_GetAttachSlotId(const EgFieldW10Actor *actor);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void EgField_FindTargetEntity(s32 mode);
extern s32 ActorModel_HasPartTag(const EgFieldW10Actor *actor, s32 target_tag);
extern void EgField_TriggerEquipSkillMarker(void);
extern f32 EgUtil_WrapAngle(f32 angle);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 EgCore_CheckEntityMeshBounds(const EgFieldW10Actor *target, const EgFieldW10Actor *source);
extern EgFieldW10TexPacket *EgField_SetTexPacketVram(EgFieldW10TexPacket *packet, u32 tbp0, u32 cbp);
extern void *EgField_UploadTexClut(EgFieldW10GsTexHeader *tex_header);
extern void EgField_ProcessActorCollision(EgFieldW10Actor *actor);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_idx, u32 bank_slot, s32 op);

/* Lifted functions */
void EgField_UpdatePlayerActionState(s32 mode);
void EgField_InitEntityShadowWork(EgFieldW10Actor *entity);
EgFieldW10TexPacket *EgField_SetTexPacketVramChain(EgFieldW10TexPacket *head, u32 tbp0, u32 cbp, u32 count);
void *EgField_UploadTexClutChain(EgFieldW10GsTexHeader *tex_header, u32 count);
EgFieldW10TexPacket *EgField_AdvanceTexPacketChain(EgFieldW10TexPacket *packet, u32 count);
EgFieldW10TexPacket *EgField_NextTexPacket(EgFieldW10TexPacket *packet);
void EgField_ProcessPlayerCollision(void);
void EgField_UpdateNoOpState(void);

/* Inline helpers to keep .c free of raw pointer casts/arithmetic */
static inline f32 egfield_w10_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

static inline u16 egfield_w10_player_lock_pair(const EgFieldW10PlayerStatus *status) {
    return (u16)((u16)status->lock_flag_e0 | (u16)((u16)status->lock_flag_e1 << 8));
}

static inline void *egfield_w10_align_slice_cursor(void *cursor) {
    u32 aligned = Memory_AlignUp((u32)(uintptr_t)cursor, 0x10U);
    return (void *)(uintptr_t)aligned;
}

static inline EgFieldW10ShadowWork *egfield_w10_shadow_from_ptr(void *ptr) {
    return (EgFieldW10ShadowWork *)ptr;
}

static inline void *egfield_w10_offset_bytes(void *base, u32 offset) {
    return (void *)((u8 *)base + offset);
}

static inline EgFieldW10Actor **egfield_w10_actor_list_at(void *base, u32 offset) {
    return (EgFieldW10Actor **)(void *)((u8 *)base + offset);
}

static inline EgFieldW10Actor *egfield_w10_entity_b_at(s32 index) {
    return (EgFieldW10Actor *)(void *)(g_egboot_entity_b_list + (index << 9));
}

static inline EgFieldW10TexPacket *egfield_w10_advance_packet(EgFieldW10TexPacket *packet, u32 stride) {
    return (EgFieldW10TexPacket *)(void *)((u8 *)(void *)packet + stride);
}

static inline EgFieldW10GsTexHeader *egfield_w10_gs_tex_from_ptr(void *ptr) {
    return (EgFieldW10GsTexHeader *)ptr;
}

#endif /* EG_FIELD_TEX_PACKET_CHAIN_H */
