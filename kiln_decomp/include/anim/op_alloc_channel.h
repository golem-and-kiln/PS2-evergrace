#ifndef EG_ANIM_OP_ALLOC_CHANNEL_H
#define EG_ANIM_OP_ALLOC_CHANNEL_H

#include <string.h>
#include "common.h"

typedef struct EgAnimW14Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW14Vec4;

typedef union EgAnimW14PartyStatus {
    u32 flags_00;
    struct {
        u8 pad_00;
        u8 bgm_volume_scale_01;
        u8 pad_02;
        u8 pad_03;
    } bytes;
} EgAnimW14PartyStatus;

typedef struct EgAnimW14ChannelSlot {
    s32 channel_owner_00;
    u8 active_04;
    u8 mode_05;
    s16 val_06;
    void *target_08;
    u8 reserved0c[4];
} EgAnimW14ChannelSlot;

typedef struct EgAnimW14AllocChannelOp {
    u32 target_kind;
    u32 target_id;
    s32 channel_owner_08;
    u8 mode_0c;
    u8 pad_0d[0x33];
    s32 active;
} EgAnimW14AllocChannelOp;

typedef struct EgAnimW14DrawQueueEntry {
    u8 mode_00;
    u8 pad_01[3];
    s16 tbp_04;
    s16 val_06;
    s16 w_08;
    s16 h_0a;
    s16 stride_0c;
    s16 lines_0e;
    union {
        struct {
            s16 val_10;
            s16 val_12;
        } s16_pair;
        u32 src_10;
    };
    u32 src_14;
} EgAnimW14DrawQueueEntry;

typedef struct EgAnimW14RenderSlot {
    u8 bytes[0x150];
} EgAnimW14RenderSlot;

typedef struct EgAnimW14InputLatch {
    EgAnimW14RenderSlot slot_0;
    EgAnimW14RenderSlot slot_1;
    EgAnimW14RenderSlot slot_2;
    EgAnimW14Vec4 vecs_3f0[256];
    f32 rot_x_13f0[256];
    f32 rot_y_17f0[256];
    u32 *tex_ptrs_1bf0[5];
    u32 *fill_buf_1c04;
    u8 save_tier_1c08;
    u8 tex_bank_pending_1c09;
    u8 result_1c0a;
    u8 next_submode_1c0b;
    u8 state_1c0c;
    u8 mode_1c0d;
    u8 cursor_index_1c0e;
    u8 confirm_hold_1c0f;
    u8 alpha_1c10;
    u8 alpha_1c11;
    u8 overlay_alpha_1c12;
    u8 card_alpha_1c13;
    u8 pulse_alpha_1c14;
    u8 sub_arrow_alpha_1c15;
    u8 backdrop_alpha_1c16;
    u8 lr_blend_weight_1c17;
    u8 crossfade_t_1c18;
    u8 submenu_alpha_1c19;
    u8 fade_1c1a;
    u8 highlight_wipe_1c1b;
    u8 tex_wipe_row_1c1c;
    u8 bg_scroll_phase_1c1d;
    u8 autoload_state_1c1e;
    u8 pad_1c1f;
    s16 s16_1c20;
    s16 s16_1c22;
    s16 s16_1c24;
    s16 s16_1c26;
    s16 s16_1c28;
    s16 s16_1c2a;
    s16 s16_1c2c;
    s16 s16_1c2e;
    s16 s16_1c30;
    s16 s16_1c32;
    s16 s16_1c34;
    s16 s16_1c36;
    s16 s16_1c38;
    s16 s16_1c3a;
    s16 s16_1c3c;
    s16 s16_1c3e;
    s16 s16_1c40;
    s16 s16_1c42;
    s16 s16_1c44;
    s16 s16_1c46;
    s16 s16_1c48;
    s16 s16_1c4a;
    s16 s16_1c4c;
    s16 s16_1c4e;
    s16 s16_1c50;
    s16 s16_1c52;
    s16 s16_1c54;
    s16 s16_1c56;
    s16 s16_1c58;
    s16 s16_1c5a;
    s32 s32_1c5c;
    s16 s16_1c60;
    s16 s16_1c62;
    s16 s16_1c64;
    s16 s16_1c66;
    s16 s16_1c68;
    s16 s16_1c6a;
    s16 s16_1c6c;
    s16 s16_1c6e;
    s16 s16_1c70;
    s16 s16_1c72;
    s32 s32_1c74;
    u8 pad_1c78[8];
} EgAnimW14InputLatch;

typedef struct EgAnimW14TextBoxState {
    u8 bytes[0x10];
} EgAnimW14TextBoxState;

typedef struct EgAnimW14MenuOverlay {
    u8 pad_000[0x391];
    u8 state_391;
    u8 pad_392[0x122];
    EgAnimW14TextBoxState text_box_4b4;
    u8 pad_4c4;
    u8 sub_mode_4c5;
    u8 cursor_4c6;
    u8 sub_val_4c7;
    u8 sub_state_4c8;
    u8 pad_4c9[0x21];
    u8 confirm_lock_4ea;
    u8 pad_4eb[5];
} EgAnimW14MenuOverlay;

typedef struct EgAnimW14HudOverlay {
    u32 pad_00;
    u32 saved_tint_word_04;
    u8 pad_08[0x12];
    s16 timer_targets[5];
    u8 pad_24[8];
    u32 flags_2c;
    u8 pad_30[0x14];
    u8 saved_bytes_44[12];
    u8 pad_50[0x20];
} EgAnimW14HudOverlay;

typedef struct EgAnimW14SubsysRequest {
    u8 active_00;
    u8 pad_01;
    u8 save_found_02;
    u8 pad_03[0x0C];
    u8 done_0f;
    u8 pad_10[0x08];
} EgAnimW14SubsysRequest;

typedef struct EgAnimW14SpawnPos {
    u8 pad_00[0x2A0];
    s16 stat_2a0;
    u8 pad_2a2[2];
} EgAnimW14SpawnPos;

STATIC_ASSERT(sizeof(EgAnimW14Vec4) == 0x10, "EgAnimW14Vec4 size");
STATIC_ASSERT(sizeof(EgAnimW14PartyStatus) == 0x04, "EgAnimW14PartyStatus size");
STATIC_ASSERT(sizeof(EgAnimW14AllocChannelOp) == 0x44, "EgAnimW14AllocChannelOp size");
STATIC_ASSERT(sizeof(EgAnimW14DrawQueueEntry) == 0x18, "EgAnimW14DrawQueueEntry size");
STATIC_ASSERT(sizeof(EgAnimW14RenderSlot) == 0x150, "EgAnimW14RenderSlot size");
STATIC_ASSERT(offsetof(EgAnimW14InputLatch, s32_1c74) - offsetof(EgAnimW14InputLatch, save_tier_1c08) == 0x6C, "EgAnimW14InputLatch tail offset");
STATIC_ASSERT(sizeof(EgAnimW14TextBoxState) == 0x10, "EgAnimW14TextBoxState size");
STATIC_ASSERT(sizeof(EgAnimW14MenuOverlay) == 0x4F0, "EgAnimW14MenuOverlay size");
STATIC_ASSERT(offsetof(EgAnimW14MenuOverlay, text_box_4b4) == 0x4B4, "EgAnimW14MenuOverlay text_box_4b4 offset");
STATIC_ASSERT(offsetof(EgAnimW14MenuOverlay, confirm_lock_4ea) == 0x4EA, "EgAnimW14MenuOverlay byte_4ea offset");
STATIC_ASSERT(sizeof(EgAnimW14HudOverlay) == 0x70, "EgAnimW14HudOverlay size");
STATIC_ASSERT(offsetof(EgAnimW14HudOverlay, timer_targets) == 0x1A, "EgAnimW14HudOverlay timer_targets offset");
STATIC_ASSERT(offsetof(EgAnimW14HudOverlay, flags_2c) == 0x2C, "EgAnimW14HudOverlay flags_2c offset");
STATIC_ASSERT(offsetof(EgAnimW14HudOverlay, saved_bytes_44) == 0x44, "EgAnimW14HudOverlay saved_bytes_44 offset");
STATIC_ASSERT(sizeof(EgAnimW14SubsysRequest) == 0x18, "EgAnimW14SubsysRequest size");
STATIC_ASSERT(offsetof(EgAnimW14SubsysRequest, done_0f) == 0x0F, "EgAnimW14SubsysRequest done_0f offset");
STATIC_ASSERT(offsetof(EgAnimW14SpawnPos, stat_2a0) == 0x2A0, "EgAnimW14SpawnPos stat_2a0 offset");

/* Existing canonical globals */
extern EgAnimW14ChannelSlot g_eganim_w6_channel_slots[16];
extern s32 g_eganim_draw_queue_count;
extern EgAnimW14DrawQueueEntry g_eganim_w7_draw_queue[];
extern EgAnimW14InputLatch *g_eganim_input_latch;
extern EgAnimW14MenuOverlay *g_eganim_menu_overlay;
extern void *g_egscript_active_tex_packet;
extern void *g_egscript_vram_texture_handles[7];
extern u32 *g_egboot_main_heap_ptr;
extern EgAnimW14SubsysRequest g_eganim_subsys_request;
extern u8 g_egcombat_w6_bgm_base_volume;
extern EgAnimW14PartyStatus g_egcore_party_status;
extern u32 g_egequip_default_state_id;
extern u8 g_egcombat_color_slots[];
extern s32 g_egfield_warp_sound_handle;
extern EgAnimW14HudOverlay g_egcore_hud_overlay;
extern EgAnimW14SpawnPos g_egfield_spawn_pos;
extern s32 g_egequip_reward_table;

/* New Band 0x19 Wave 14 globals */
extern const char g_eganim_w14_str_attack_pressure_help[];

/* Existing canonical callees */
extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
extern void *EgField_UploadTexAndClut(void *tex_header);
extern void GifDma_SendDefaultChain(void);
extern s32 EgUtil_PollCdStream(s32 wait_until_done);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgStage_LoadAnimTextureBank(s32 mode);
extern void EgWorld_LoadCdArchive(s32 entry_index, void *buffer, s32 buffer_size);
extern s32 EgWorld_ScanMemCardPresence(EgAnimW14SubsysRequest *task);
extern s32 EgWorld_AutoLoadNewestSave(EgAnimW14SubsysRequest *task);
extern s32 EgScript_CalcFlagCompletionPercent(void);
extern s32 EgScript_CalcSlotGroupCompletionPercent(s32 slot_group);
extern s32 EgWorld_FadeOutSoundHandleSlot(s32 slot_idx, s32 volume);
extern void EgWorld_StartStageBgm(s32 bgm_id);
extern void EgAnim_EnqueueTexUpload(u32 src_addr, s16 tbp, s16 dsax, s16 dsay, s16 width, s16 height);
extern s32 EgWorld_PlaySoundEffect(s32 bank_idx, s32 sub_idx, s32 note, s32 base_pitch, s32 pan, s32 volume);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void EgAnim_InitEquipmentPreviewStats(void);
extern s32 rand(void);
extern void EgStage_ClearSaveChunkB(void);
extern void EgCombat_InitTextBox(EgAnimW14TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const char *text);
extern void EgWorld_RestoreSoundBankFadeStates(void);
extern void EgAnim_UploadFontTexturePages(void);
extern void EgStage_UpdateOptionsMenuInput(EgAnimW14MenuOverlay *submenu);
extern void EgAnim_ResetDrawQueueCount(void);
extern void EgWorld_RunSelectMenuLoop(s32 mode);
extern void EgWorld_RunShopMenuLoop(void);
extern void EgAnim_RunHudMenuArenaLoop(void);
extern void EgAnim_RunTexWorkFadeLoop(void);
extern f32 EgUtil_WrapAngle(f32 angle);

/* Pure inline helpers (casts / bit conversions live here, not in .c) */
static inline void *eganim_w14_ptr_add_bytes(void *base, u32 byte_offset) {
    return (void *)((u8 *)base + byte_offset);
}

static inline u32 *eganim_w14_latch_words_1c0c(EgAnimW14InputLatch *latch) {
    return (u32 *)(void *)&latch->state_1c0c;
}

static inline u32 *eganim_w14_hud_overlay_words(EgAnimW14HudOverlay *hud) {
    return (u32 *)(void *)hud;
}

static inline f32 eganim_w14_f32_from_bits(u32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

/* Wave 14 lifted functions */
s32 EgAnim_OpAllocChannelSlot(void *ctx, EgAnimW14AllocChannelOp *op);
void EgAnim_EnqueueWaveTexUpload(
    u32 src_addr,
    s16 tbp,
    s16 dsax,
    s16 dsay,
    s16 width,
    s16 height,
    s16 amp,
    s16 freq_shift,
    s16 wave_height
);
void EgAnim_UpdateStatusPreviewMenu(void);

#endif /* EG_ANIM_OP_ALLOC_CHANNEL_H */
