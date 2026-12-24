#ifndef EG_WORLD_VEC3_TOWARDS_REMAPPED_H
#define EG_WORLD_VEC3_TOWARDS_REMAPPED_H

#include "common.h"
#include "world/task_finish_group.h"

typedef struct Vec3TowardsRemappedEgWorldVec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec3TowardsRemappedEgWorldVec3;

typedef struct EgWorldWrappedMover {
    u8 reserved_00[0x10];
    Vec3TowardsRemappedEgWorldVec3 position;
    Vec3TowardsRemappedEgWorldVec3 velocity;
} EgWorldWrappedMover;

typedef struct EgWorldWideWord {
    s32 low_word;
    s32 high_word;
} EgWorldWideWord;

typedef struct EgWorldConfigData {
    u8 reserved_00[0x13];
    u8 hud_flag_13;
    u8 hud_alert_flag_14;
    u8 reserved_15[0x1B];
    s32 saved_counter_30;
    s16 equip_a[2];
    s16 equip_b[2];
    s16 equip_c[2];
    u16 equip_d[2];
    u8 remap_indices_b[12];
} EgWorldConfigData;

typedef struct EgWorldMemCardTask {
    u8 reserved_00[0x0E];
    u8 retry_count;
    u8 state;
    u8 reserved_10[3];
    u8 loaded_flag;
} EgWorldMemCardTask;

typedef struct EgWorldMcPortInfo {
    u8 slot_info;
    u8 reserved_01[0x37];
} EgWorldMcPortInfo;

typedef struct EgWorldSoundSubEntry {
    u32 reserved_00;
    void *handle;
} EgWorldSoundSubEntry;

typedef struct EgWorldSoundBank {
    union {
        s32 entry_count;
        u32 bank_param_a;
    };
    union {
        EgWorldSoundSubEntry *sub_entries;
        u32 bank_table_addr;
    };
    union {
        s16 bank_id_a;
        s16 bank_id;
    };
    union {
        s16 bank_id_b;
        s16 voice_handle;
    };
    s16 fade_state_0c;
    union {
        u8 bank_volume_0e;
        u8 volume;
    };
    union {
        u8 slot_occupied_0f;
        u8 active;
    };
} EgWorldSoundBank;

extern EgWorldConfigData g_egcore_hud_overlay;
extern EgWorldSoundBank g_egworld_sound_banks[16];
extern u8 g_egworld_remap_indices_a[12];
extern s32 g_egworld_mapped_table_b[12];
extern s32 g_egworld_mapped_table_a[12];
extern char g_egworld_mc_path_buf[0x100];
extern s32 g_egworld_src_table_a[12];
extern s32 g_egworld_src_table_b[12];
extern EgWorldWideWord g_egworld_src_table_c[12];
extern const char g_egworld_mc_format[];
extern const char g_egworld_mc_product[];
extern f32 g_egworld_bound_min_x;
extern f32 g_egworld_bound_add_x;
extern f32 g_egworld_bound_max_x;
extern f32 g_egworld_bound_sub_x;
extern f32 g_egworld_bound_min_y;
extern f32 g_egworld_bound_add_y;
extern f32 g_egworld_bound_max_y;
extern f32 g_egworld_bound_sub_y;
extern f32 g_egworld_bound_min_z;
extern f32 g_egworld_bound_add_z;
extern f32 g_egworld_bound_max_z;
extern f32 g_egworld_bound_sub_z;
extern u8 g_egworld_mc_drive_char;
extern s32 g_egworld_mapped_table_c[12];
extern EgWorldMcPortInfo g_egworld_mc_port_info[8];
extern u8 g_egworld_save_buffer[0x2448];

extern f32 sqrtf(f32 value);
extern f32 atan2f(f32 y, f32 x);
extern f32 cosf(f32 angle);
extern f32 sinf(f32 angle);
extern s32 EgUtil_StepMemoryCard(void);
extern s32 EgUtil_McQueueCmd6(s32 slot_index, s32 param_zero, const char *path, void *buffer, s32 size);
extern s32 EgUtil_GetCardErrorCode(void);
extern void EgWorld_ApplyLoadedSaveState(void *buffer);
extern void EgUtil_SendVoiceCmd(s32 port, s32 channel_index, s32 volume);
extern void EgUtil_FlushSoundCmdBuffer(void);
extern void SCE__VSync(void);
extern void EgUtil_FreeAuxSoundSlot(s32 bank_id_b);
extern void EgUtil_SendSoundRpcCmd(s32 flag, s32 mask, s32 slot_index);
extern void EgUtil_FreeSoundSlot(s32 bank_id_a);
extern void SCE__internal_sub_001D9C50(void *chunk);

void EgWorld_ApplyRemappedTables(s32 mode);
void EgWorld_WrapMoverPosition(EgWorldWrappedMover *mover);
s32 EgWorld_StepVec3Towards(const Vec3TowardsRemappedEgWorldVec3 *target, Vec3TowardsRemappedEgWorldVec3 *current, f32 step);
s32 EgWorld_LerpStepVec3Towards(const Vec3TowardsRemappedEgWorldVec3 *target, Vec3TowardsRemappedEgWorldVec3 *current, f32 ratio, f32 min_step);
s32 EgWorld_StepMemCardLoad(EgWorldMemCardTask *task, u8 slot_index, u8 port_index);
void EgWorld_FlushFadeOutChannels(void);
s32 EgWorld_ReleaseSoundBank(s32 slot_index);

#endif /* EG_WORLD_VEC3_TOWARDS_REMAPPED_H */
