#ifndef EG_ACTOR_ALLOC_DRAW_PACKET_H
#define EG_ACTOR_ALLOC_DRAW_PACKET_H

#include "common.h"

#define EG_ACTOR_W11_DRAW_PACKET_COUNT 128
#define EG_ACTOR_W11_TASK_COUNT 350

typedef struct EgActorW11Entity EgActorW11Entity;
typedef struct EgActorW11DrawPacket EgActorW11DrawPacket;

typedef void (*EgActorW11PacketCallback)(EgActorW11Entity *entity, EgActorW11Entity *target, EgActorW11DrawPacket *packet);

typedef struct EgActorW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorW11Vec4;

typedef struct EgActorW11ModelInfo {
    u8 *bone_data;
    u8 kind_byte;
    u8 reserved_05[3];
} EgActorW11ModelInfo;

typedef struct EgActorW11EntityInfo {
    u8 reserved_00[0x92];
    u16 resist_92;
    u8 reserved_94[0x64];
    s16 def_a_0;
    s16 def_a_1;
    s16 def_a_2;
    s16 def_b_0;
    s16 def_b_1;
    s16 def_b_2;
    s16 def_b_3;
    u8 reserved_106[2];
} EgActorW11EntityInfo;

typedef struct EgActorW11EntityData {
    u8 reserved_00[0x24];
    EgActorW11EntityInfo *info;
} EgActorW11EntityData;

struct EgActorW11Entity {
    EgActorW11Vec4 pos;
    u8 reserved_010[0x100];
    EgActorW11EntityData *data_ptr;
    u32 reserved_114;
    EgActorW11ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x6E];
};

struct EgActorW11DrawPacket {
    u16 half_lo;
    u8 flags_byte;
    u8 attr_byte;
    s16 result_half;
    u8 pad_06;
    s8 pad_07;
    EgActorW11Entity *entity;
    f32 depth;
    EgActorW11Vec4 vec_primary;
    EgActorW11Vec4 vec_secondary;
    EgActorW11PacketCallback callback;
    u8 mode_flag_34;
    u8 sub_flag_35;
    u8 skip_stage1;
    u8 pad_37;
    f32 param_38;
    f32 param_3c;
};

typedef struct EgActorW11Task {
    u8 reserved_00[0x2C];
    s32 host_mode;
    u8 reserved_30[0x320];
} EgActorW11Task;

typedef struct EgActorW11PlayerStateRef {
    u8 reserved_00[4];
    u8 state_flag;
    u8 reserved_05[3];
} EgActorW11PlayerStateRef;

typedef struct EgActorW11PartyStatus {
    u32 flags;
    u8 reserved_04[0x18];
    s16 stat_1c;
    u8 reserved_1e[0x06];
    s16 cur_hp;
    s16 max_disp_hp;
    u8 reserved_28[0x04];
    s16 stat_2c;
    s16 stat_2e;
    s16 stat_30;
    s16 stat_32;
    s16 stat_34;
    u8 reserved_36[0x12];
    s16 stat_48;
    s16 stat_4a;
    s16 stat_4c;
    s16 stat_4e;
    s16 stat_50;
    s16 stat_52;
    s16 stat_54;
    u16 stat_56;
    u8 reserved_58[0x10];
    u16 flags_68[2];
    u8 reserved_6c[0x10];
    u8 bank_slots[2][8];
} EgActorW11PartyStatus;

typedef struct EgActorW11InvItem {
    u8 reserved_00[0x42];
    u16 stat_42;
    u8 reserved_44[4];
} EgActorW11InvItem;

typedef struct EgActorW11PlayerStatus {
    u8 reserved_00[0x94];
    f32 float_94;
    u8 reserved_98[2];
    s16 short_9a;
} EgActorW11PlayerStatus;

extern EgActorW11DrawPacket g_egmenu_draw_packets[EG_ACTOR_W11_DRAW_PACKET_COUNT];
extern EgActorW11Task g_egmenu_tasks[EG_ACTOR_W11_TASK_COUNT];
extern EgActorW11PlayerStateRef *g_egmenu_fx_player_state;
extern EgActorW11PartyStatus g_egcore_party_status;
extern EgActorW11InvItem *g_egscript_inventory_blocks[];
extern EgActorW11PlayerStatus g_egfield_player_status;
extern s16 g_egcore_overlay_timer;
extern s32 g_egfield_guard_effect_id;

extern s32 EgScript_UpdateEquipDurability(s32 equip_slot, s32 mode, s32 amount);
extern s32 EgEquip_ScaleSlotDamageByAnim(const EgActorW11Entity *entity, s32 value);
extern s32 EgWorld_PlaySoundEffectAtPos(EgActorW11Vec4 *pos, s32 effect_id, s32 bank_id, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);

s32 EgActor_ReturnZero(void);
void EgActor_NoOp(void);
EgActorW11DrawPacket *EgActor_AllocDrawPacket(
    EgActorW11Entity *entity,
    u32 flags_byte,
    u16 half_lo,
    u16 result_half,
    const EgActorW11Vec4 *pos_a,
    const EgActorW11Vec4 *pos_b,
    EgActorW11PacketCallback hit_cb,
    f32 depth
);
EgActorW11DrawPacket *EgActor_AllocRangeDrawPacket(
    EgActorW11Entity *entity,
    u32 flags_byte,
    u16 half_lo,
    u16 result_half,
    const EgActorW11Vec4 *pos_a,
    const EgActorW11Vec4 *pos_b,
    EgActorW11PacketCallback hit_cb,
    f32 param_a,
    f32 param_b
);
s32 EgActor_ComputeHitDamage(const EgActorW11DrawPacket *packet, const EgActorW11Entity *target);
void EgActor_TriggerGuardSparkEffect(EgActorW11Entity *entity, EgActorW11Entity *target, EgActorW11DrawPacket *packet);

#endif /* EG_ACTOR_ALLOC_DRAW_PACKET_H */
