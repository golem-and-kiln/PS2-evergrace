#ifndef EG_WORLD_VEC3_TOWARDS_REMAPPED_H
#define EG_WORLD_VEC3_TOWARDS_REMAPPED_H

#include "common.h"
#include "world/task_finish_group.h"

typedef struct EgWorldVec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldVec3;

typedef struct EgWorldWrappedMover {
    u8 reserved_00[0x10];
    EgWorldVec3 position;
    EgWorldVec3 velocity;
} EgWorldWrappedMover;

typedef struct EgWorldWideWord {
    s32 low_word;
    s32 high_word;
} EgWorldWideWord;

typedef struct EgWorldConfigData {
    u8 reserved_00[0x44];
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
    s32 entry_count;
    EgWorldSoundSubEntry *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 field_0c;
    u8 field_0e;
    u8 field_0f;
} EgWorldSoundBank;

extern EgWorldConfigData g_egworld_config_data;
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
extern s32 EgWorld_McStatusCheck(void);
extern s32 EgWorld_McReadFile(s32 slot_index, s32 param_zero, const char *path, void *buffer, s32 size);
extern s32 EgWorld_McWaitSync(void);
extern void EgWorld_McApplyLoadedData(void *buffer);
extern void EgWorld_SetChannelVolume(s32 port, s32 channel_index, s32 volume);
extern void EgWorld_CommitChannelState(void);
extern void EgWorld_WaitVSync(void);
extern void EgWorld_FreeSoundHandleA(s32 bank_id_b);
extern void EgWorld_FreeSoundHandleB(s32 flag, s32 mask, s32 slot_index);
extern void EgWorld_FreeSoundHandleC(s32 bank_id_a);
extern void EgWorld_FreeMemChunk(void *chunk);

void EgWorld_ApplyRemappedTables(s32 mode);
void EgWorld_WrapMoverPosition(EgWorldWrappedMover *mover);
s32 EgWorld_StepVec3Towards(const EgWorldVec3 *target, EgWorldVec3 *current, f32 step);
s32 EgWorld_LerpStepVec3Towards(const EgWorldVec3 *target, EgWorldVec3 *current, f32 ratio, f32 min_step);
s32 EgWorld_StepMemCardLoad(EgWorldMemCardTask *task, u8 slot_index, u8 port_index);
void EgWorld_FlushFadeOutChannels(void);
s32 EgWorld_ReleaseSoundBank(s32 slot_index);

#endif /* EG_WORLD_VEC3_TOWARDS_REMAPPED_H */
