#ifndef EG_WORLD_POLL_PAD_INPUTS_H
#define EG_WORLD_POLL_PAD_INPUTS_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EGWORLD_W9_GIF_D2_CHCR ((volatile u32 *)(uintptr_t)0x1000A000U)
#define EGWORLD_W9_GIF_D2_MADR ((volatile u32 *)(uintptr_t)0x1000A010U)
#define EGWORLD_W9_GIF_D2_QWC  ((volatile u32 *)(uintptr_t)0x1000A020U)
#define EGWORLD_W9_DMAC_CHCR_ACTIVE 0x100U

#define EGWORLD_W9_PKT_SCISSOR_PHYS 0x01C80D20U
#define EGWORLD_W9_PKT_SCISSOR_UNCACHED ((volatile EgWorldW9ScissorPacket *)(uintptr_t)0x21C80D20U)

typedef struct EgWorldW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW9Vec4;

typedef struct EgWorldW9EnvMatrices {
    EgWorldW9Vec4 rows[16];
} EgWorldW9EnvMatrices;

typedef struct EgWorldW9ViewportRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgWorldW9ViewportRect;

typedef struct EgWorldW9BoundsPair {
    EgWorldW9Vec4 min_vec;
    EgWorldW9Vec4 max_vec;
} EgWorldW9BoundsPair;

typedef struct EgWorldW9MeshCtx {
    EgWorldW9Vec4 pos_offset;
    EgWorldW9Vec4 reserved_10;
    EgWorldW9Vec4 rot_vec;
    u8 reserved_30[0xE0];
} EgWorldW9MeshCtx;

typedef struct EgWorldW9ScissorPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 xyoffset;
    u64 xyoffset_addr;
    u64 scissor;
    u64 scissor_addr;
} EgWorldW9ScissorPacket;

typedef struct EgWorldW9DisplayEnv {
    u8 pad_00[0x80];
    u64 regs_a[4];
    u8 pad_a0[0x150];
    u64 regs_b[4];
    u8 pad_210[0xF0];
} EgWorldW9DisplayEnv;

typedef struct EgWorldW9PadSlot {
    u8 hold_timers[16];
    f32 right_x;
    f32 right_y;
    f32 right_mag;
    f32 right_angle;
    f32 left_x;
    f32 left_y;
    f32 left_mag;
    f32 left_angle;
    u8 pressure_bytes[16];
    u8 mode;
    u8 active_flag;
    u8 reserved_42[14];
} EgWorldW9PadSlot;

typedef struct EgWorldW9ChannelSubBlock {
    u16 reserved_00;
    u16 buttons;
    u8 left_x;
    u8 left_y;
    u8 right_x;
    u8 right_y;
    u8 pressure_bytes[16];
} EgWorldW9ChannelSubBlock;

typedef struct EgWorldW9TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    s8 active_flag;
    s8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW9TaskHeader;

typedef struct EgWorldW9IconWidget {
    EgWorldW9TaskHeader header;
    s32 reserved_10;
    s32 pos_y;
    s32 reserved_18[4];
    s32 highlight_flag;
} EgWorldW9IconWidget;

typedef struct EgWorldW9ListSlot {
    EgWorldW9TaskHeader header;
    EgWorldW9IconWidget *icon_widget;
    s32 item_id;
} EgWorldW9ListSlot;

typedef struct EgWorldW9BgBox {
    EgWorldW9TaskHeader header;
    u8 reserved_10[0x10];
    u8 active_sub_flag;
    u8 reserved_21[3];
} EgWorldW9BgBox;

typedef struct EgWorldW9ArrowWidget {
    EgWorldW9TaskHeader header;
    u8 reserved_10[0x1C];
    u8 active_sub_flag;
    u8 reserved_2d[3];
} EgWorldW9ArrowWidget;

typedef struct EgWorldW9FadeTask {
    EgWorldW9TaskHeader header;
    u8 reserved_10[0x14];
    s32 pos_y;
} EgWorldW9FadeTask;

typedef struct EgWorldW9DetailPanel {
    EgWorldW9TaskHeader header;
    u8 reserved_10[0x85];
    s8 ready_flag;
    u8 reserved_96[2];
} EgWorldW9DetailPanel;

typedef struct EgWorldW9EquipScrollBody {
    EgWorldW9ListSlot *empty_slot;
    EgWorldW9BgBox *bg_box;
    EgWorldW9DetailPanel *detail_panel;
    EgWorldW9FadeTask *fade_task;
    EgWorldW9ArrowWidget *arrow_a;
    EgWorldW9ArrowWidget *up_arrow;
    EgWorldW9ArrowWidget *down_arrow;
    EgWorldW9ListSlot *slots[10];
    s32 reserved_44[2];
    s32 cursor_slot;
    s32 min_item_id;
    s32 max_item_id;
    s32 scroll_top;
} EgWorldW9EquipScrollBody;

typedef struct EgWorldW9EquipScrollTask {
    EgWorldW9TaskHeader header;
    EgWorldW9EquipScrollBody body;
} EgWorldW9EquipScrollTask;

typedef struct EgWorldW9SoundSubItem {
    u8 bank_sub_id_00;
    u8 bank_sub_kind_01;
    u16 flags_02;
} EgWorldW9SoundSubItem;

typedef struct EgWorldW9SoundSubEntry {
    s32 count;
    EgWorldW9SoundSubItem *entries;
} EgWorldW9SoundSubEntry;

typedef struct EgWorldW9SoundBank {
    s32 entry_count;
    EgWorldW9SoundSubEntry *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 fade_state_0c;
    u8 bank_volume_0e;
    u8 slot_occupied_0f;
} EgWorldW9SoundBank;

STATIC_ASSERT(sizeof(EgWorldW9Vec4) == 0x10, "EgWorldW9Vec4 size");
STATIC_ASSERT(sizeof(EgWorldW9EnvMatrices) == 0x100, "EgWorldW9EnvMatrices size");
STATIC_ASSERT(sizeof(EgWorldW9ViewportRect) == 0x10, "EgWorldW9ViewportRect size");
STATIC_ASSERT(sizeof(EgWorldW9BoundsPair) == 0x20, "EgWorldW9BoundsPair size");
STATIC_ASSERT(sizeof(EgWorldW9ScissorPacket) == 0x30, "EgWorldW9ScissorPacket size");
STATIC_ASSERT(sizeof(EgWorldW9DisplayEnv) == 0x300, "EgWorldW9DisplayEnv size");
STATIC_ASSERT(sizeof(EgWorldW9PadSlot) == 0x50, "EgWorldW9PadSlot size");
STATIC_ASSERT(sizeof(EgWorldW9SoundSubItem) == 0x04, "EgWorldW9SoundSubItem size");

extern EgWorldW9PadSlot g_egcombat_color_slots[2];
extern u8 g_egfield_pad_mode;
extern s32 g_egworld_mapped_table_a[12];
extern s32 g_egworld_slot_value_00;
extern s32 g_egworld_slot_value_01;
extern s32 g_egworld_slot_value_02;
extern s32 g_egworld_slot_value_03;
extern s32 g_egworld_slot_value_04;
extern s32 g_egworld_slot_value_05;
extern s32 g_egworld_slot_value_06;
extern s32 g_egworld_slot_value_07;
extern s32 g_egworld_slot_value_08;
extern s32 g_egworld_slot_value_09;
extern s32 g_egworld_slot_value_10;
extern s32 g_egworld_slot_value_11;
extern s32 g_egworld_slot_value_12;
extern s32 g_egworld_slot_value_13;

extern f32 g_egworld_w9_stick_deadzone;
extern f32 g_egworld_w9_stick_inv_span;
extern f32 g_egworld_w9_stick_clamp_max;
extern f32 g_egworld_w9_angle_up_min;
extern f32 g_egworld_w9_angle_up_max;
extern f32 g_egworld_w9_angle_down_min;
extern f32 g_egworld_w9_angle_down_max;

extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern f32 g_eganim_shared_scalar;
extern s32 g_eganim_active_buffer;
extern s32 g_egcore_display_env_flag;
extern EgWorldW9DisplayEnv g_egcore_display_env;
extern EgWorldW9EnvMatrices g_egfield_env_matrices;
extern EgWorldW9Vec4 g_egfield_w8_cam_pos;
extern EgWorldW9Vec4 g_egmenu_fx_zero_vec;
extern EgWorldW9MeshCtx g_egworld_w7_mesh_ctx;
extern s32 g_egfield_warp_sound_handle;
extern u8 g_eganim_icon_lookup[256];
extern u8 g_eganim_list_entry_count;
extern EgWorldW9SoundBank g_egworld_sound_banks[16];
extern s32 g_egworld_w9_bgm_master_vol;
extern s32 g_egworld_w9_active_voice_slot;

extern void EgUtil_PollPadSlots(void);
extern void EgWorld_UpdatePadActuator(EgWorldW9PadSlot *pad_slot);
extern u32 EgUtil_GetChannelState(s32 group, s32 slot);
extern s32 EgUtil_TriggerChannelStart(s32 group, s32 slot, u8 param);
extern s32 EgUtil_TriggerChannelStop(s32 group, s32 slot);
extern EgWorldW9ChannelSubBlock *EgUtil_GetChannelSubBlock(s32 group, s32 slot);
extern void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
extern void EgWorld_ResetSlotGlobals(void);

extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void EgField_UpdateSkyMatrices(void);
extern void EgBoot_SetGsClamp(s32 reg, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv);
extern void EgBoot_UploadNodeEquipTexture(EgWorldW9MeshCtx *ctx);
extern void EgBoot_DispatchNodeRender(EgWorldW9MeshCtx *ctx, s32 mode, void (*callback)(void));
extern void EgBoot_UpdateNodeTransformModeB(void);
extern void EgBoot_UpdateNodeTransformFlip(void);
extern s32 EgField_CancelActiveEntityAction(EgWorldW9MeshCtx *ctx, s32 mode);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);

extern void EgWorld_StartFadeOut(EgWorldW9FadeTask *task);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgWorld_FinishSequenceFade(EgWorldW9EquipScrollTask *task);
extern EgWorldW9DetailPanel *EgAnim_CreateDetailPanel(s32 panel_mode, s32 slot_index);
extern u32 GlobalFlag_TestBitMask(s32 bit_index);
extern EgWorldW9ListSlot *EgAnim_CreateIconWidget(s32 row_index, s32 item_index);

extern void *puts(u32 size);
extern s32 EgUtil_FindFreeSoundSlot(void);
extern s32 EgUtil_SetSlotValue(u32 slot_index, s32 slot_value);
extern s32 EgUtil_LoadSoundBank(s32 slot_index, u32 addr_a, u32 size_a, u32 addr_b, s32 size_b, s8 flag);
extern s32 EgUtil_LoadSoundBankDirect(s32 slot_index, const u8 *addr_a, u32 size_a, const u8 *addr_b, s32 size_b, s8 flag);
extern s32 EgUtil_LoadSoundBankMem(s32 slot_index, s32 bank_id, const u8 *addr_c, s32 size_c);
extern s32 EgUtil_SendSoundSlotCmd1040(s32 bank_id, s32 value);
extern s32 EgUtil_SetSoundSlotVolume(s32 bank_id, s32 volume);
extern s32 EgUtil_TransferSoundBankToSpu(s32 bank_id, s32 mode);
extern s32 EgUtil_CommitSoundBankToSpu(s32 bank_id, s32 mode, s32 bgm_id);
extern void FlushCache(s32 mode);

extern f32 CRT__cosf(f32 angle);

static inline u8 eg_w9_read_mapped_byte(s32 table_index) {
    const u8 *ptr = (const u8 *)(uintptr_t)(u32)g_egworld_mapped_table_a[table_index];
    return ptr[0];
}

static inline void eg_w9_wait_dmac_d2(void) {
    while ((*EGWORLD_W9_GIF_D2_CHCR & EGWORLD_W9_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

static inline void eg_w9_kick_dmac_d2(u32 madr_phys, u32 qwc) {
    *EGWORLD_W9_GIF_D2_QWC = qwc;
    *EGWORLD_W9_GIF_D2_MADR = madr_phys;
    *EGWORLD_W9_GIF_D2_CHCR = EGWORLD_W9_DMAC_CHCR_ACTIVE;
}

static inline void eg_w9_set_scroll_callback(EgWorldW9EquipScrollTask *task, void (*fn)(EgWorldW9EquipScrollTask *)) {
    task->header.callback = (void *)fn;
}

static inline s32 eg_w9_is_dir_repeat_7(u8 val) {
    return (val == 1U) || (val >= 0x18U && (val & 7U) == 0U);
}

static inline s32 eg_w9_read_s32_at(const u8 *base, u32 offset) {
    s32 val;
    memcpy(&val, base + offset, sizeof(val));
    return val;
}

static inline u32 eg_w9_read_u32_at(const u8 *base, u32 offset) {
    u32 val;
    memcpy(&val, base + offset, sizeof(val));
    return val;
}

static inline u16 eg_w9_read_u16_at(const u8 *base, u32 offset) {
    u16 val;
    memcpy(&val, base + offset, sizeof(val));
    return val;
}

static inline EgWorldW9Vec4 eg_w9_vu0_sub_xyz(EgWorldW9Vec4 lhs, EgWorldW9Vec4 rhs) {
    EgWorldW9Vec4 out;
    out.x = lhs.x - rhs.x;
    out.y = lhs.y - rhs.y;
    out.z = lhs.z - rhs.z;
    out.w = lhs.w;
    return out;
}

void EgWorld_PollPadInputsAndSyncSlots(void);
void EgWorld_RenderModelPreviewViewport(
    s32 mode,
    const EgWorldW9ViewportRect *rect,
    const EgWorldW9Vec4 *rot_vec,
    const EgWorldW9BoundsPair *bounds,
    const EgWorldW9Vec4 *cam_pos);
void EgWorld_UpdateEquipGridScroll(EgWorldW9EquipScrollTask *task);
s32 EgWorld_LoadSoundBankSequence(const u8 *seq_data, s32 bgm_id);
s32 EgWorld_ClampedLerpStepVec3Towards(
    const EgWorldW9Vec4 *target,
    EgWorldW9Vec4 *current,
    f32 ratio,
    f32 min_step,
    f32 max_step);

#endif /* EG_WORLD_POLL_PAD_INPUTS_H */
