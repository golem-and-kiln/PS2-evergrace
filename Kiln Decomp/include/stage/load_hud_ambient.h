#ifndef EG_STAGE_LOAD_HUD_AMBIENT_H
#define EG_STAGE_LOAD_HUD_AMBIENT_H

#include <stdint.h>
#include <string.h>
#include "common.h"

#define EGSTAGE_W11_STATIC_NODE_COUNT 32
#define EGSTAGE_W11_MAIN_HEAP_BYTES 0x01100000U
#define EGSTAGE_W11_SAVE_CHUNK_B_WORDS 0x140
#define EGSTAGE_W11_SUBMENU_WORDS 0x13C
#define EGSTAGE_W11_HUD_OVERLAY_WORDS 0x1C

typedef struct EgStageW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgStageW11Vec4;

typedef struct EgStageW11GsUploadEntry {
    u8 speed_y;
    u8 height;
    s8 width;
    u8 depth_level;
    s16 x;
    s16 y;
} EgStageW11GsUploadEntry;

typedef struct EgStageW11GsUploadState {
    u8 active;
    u8 max_alpha;
    u8 speed_param;
    u8 pad_03;
    f32 wind_scale;
    f32 spawn_prob;
    u8 pad_0c[0x14];
    u32 rgba[4];
} EgStageW11GsUploadState;

typedef struct EgStageW11RenderBufferConfig {
    u8 mode_type;
    u8 slot_mask;
    s16 item_id;
    s8 step;
    u8 is_enabled;
    u16 pad_06;
    u32 init_pool_cursor;
    u32 init_slice_cursor;
    u32 pool_cursor;
    u32 slice_cursor;
} EgStageW11RenderBufferConfig;

typedef struct EgStageW11GsLoadImage {
    u8 bytes[0x60];
} EgStageW11GsLoadImage;

typedef struct EgStageW11HudOverlay {
    u8 pad_00[0x1A];
    u16 equip_timers[8];
    u8 pad_2a[2];
    u32 flags_2c;
    u32 pad_30;
    s16 save_slot_a;
    s16 save_slot_b;
    u8 pad_38[0x0C];
    u8 slot_order_44[12];
    u8 pad_50[0x20];
} EgStageW11HudOverlay;

typedef struct EgStageW11PartyStatus {
    u8 pad_00[0x8C];
    u8 tint_rgb_8c[3];
    u8 pad_8f;
} EgStageW11PartyStatus;

typedef struct EgStageW11SubMenu {
    u32 words[EGSTAGE_W11_SUBMENU_WORDS];
} EgStageW11SubMenu;

typedef struct EgStageW11ModelBounds {
    u8 pad_00[0x14];
    f32 offset_y_a;
    f32 pad_18;
    f32 offset_y_b;
} EgStageW11ModelBounds;

typedef struct EgStageW11ModelFlags24 {
    u8 pad_00[0x3C];
    u32 skip_bounds_check_3c;
    u8 pad_40[0xF4];
    u8 skip_collision_a_134;
    u8 pad_135[0x0A];
    u8 skip_collision_b_13f;
} EgStageW11ModelFlags24;

typedef struct EgStageW11ModelMeta {
    u8 pad_00[2];
    s16 id_02;
    u8 pad_04[4];
    EgStageW11ModelBounds *bounds_08;
    u8 pad_0c[0x18];
    EgStageW11ModelFlags24 *flags_24;
} EgStageW11ModelMeta;

typedef struct EgStageW11EntityNode1B0 {
    EgStageW11Vec4 pos;
    EgStageW11Vec4 prev_pos;
    u8 pad_20[0xF0];
    EgStageW11ModelMeta *meta_110;
    u8 pad_114[0x50];
    f32 ground_y_164;
    u8 pad_168[0x48];
} EgStageW11EntityNode1B0;

typedef struct EgStageW11EntityNode220 {
    EgStageW11Vec4 pos;
    EgStageW11Vec4 prev_pos;
    u8 pad_20[0xF0];
    EgStageW11ModelMeta *meta_110;
    u8 pad_114[0x8C];
    EgStageW11Vec4 push_work_1a0;
    u8 pad_1b0[0x54];
    f32 step_height_204;
    f32 diameter_208;
    u8 pad_20c[0x14];
} EgStageW11EntityNode220;

_Static_assert(sizeof(EgStageW11Vec4) == 0x10, "EgStageW11Vec4 size");
_Static_assert(sizeof(EgStageW11GsUploadEntry) == 0x08, "EgStageW11GsUploadEntry size");
_Static_assert(sizeof(EgStageW11GsUploadState) == 0x30, "EgStageW11GsUploadState size");
_Static_assert(sizeof(EgStageW11RenderBufferConfig) == 0x18, "EgStageW11RenderBufferConfig size");
_Static_assert(sizeof(EgStageW11GsLoadImage) == 0x60, "EgStageW11GsLoadImage size");
_Static_assert(sizeof(EgStageW11HudOverlay) == 0x70, "EgStageW11HudOverlay size");
_Static_assert(sizeof(EgStageW11PartyStatus) == 0x90, "EgStageW11PartyStatus size");
_Static_assert(sizeof(EgStageW11SubMenu) == 0x4F0, "EgStageW11SubMenu size");
_Static_assert(sizeof(EgStageW11ModelBounds) == 0x20, "EgStageW11ModelBounds size");
_Static_assert(sizeof(EgStageW11ModelFlags24) == 0x140, "EgStageW11ModelFlags24 size");

/* Existing canonical globals */
extern EgStageW11GsUploadState g_egscript_gs_upload_state;
extern s32 g_egscript_gs_upload_pending;
extern EgStageW11GsUploadEntry *g_egmenu_w6_gs_upload_entries;
extern EgStageW11Vec4 g_egmenu_fx_zero_vec;
extern EgStageW11EntityNode220 g_egboot_static_nodes_220[EGSTAGE_W11_STATIC_NODE_COUNT];
extern EgStageW11EntityNode1B0 g_egboot_static_nodes_1b0[EGSTAGE_W11_STATIC_NODE_COUNT];
extern EgStageW11SubMenu g_egcombat_submenu;
extern EgStageW11HudOverlay g_egcore_hud_overlay;
extern EgStageW11PartyStatus g_egcore_party_status;
extern u32 g_egcore_draw_pool_cursor;
extern u32 g_egboot_w10_rand_shift13;
extern u32 g_egboot_main_heap_ptr;
extern void *g_eganim_texture_bank;
extern void *g_egworld_w7_equip_text_bank;
extern EgStageW11RenderBufferConfig g_egscript_render_buffer_config;
extern u32 g_egworld_save_chunk_b[EGSTAGE_W11_SAVE_CHUNK_B_WORDS];

/* External callees */
extern f32 sinf(f32 angle);
extern s32 rand(void);
extern void EgField_UpdateAndResolveCollisions(
    EgStageW11EntityNode220 *actor,
    EgStageW11Vec4 *push_work,
    f32 diameter,
    f32 step_height
);
extern void EgScript_UpdateActorBoundsAndCollision(EgStageW11EntityNode1B0 *entity);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern s32 EgUtil_InitMemoryCard(void);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern void EgUtil_StartCdRead(s32 channel, u32 buf_addr, u32 offset, u32 size);
extern void EgMenu_DrawTransitionScreen(s32 wait_mode);
extern s32 EgUtil_PollCdStream(s32 channel);
extern void *EgField_UploadTexAndClut(void *tex_header);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void *EgField_OffsetTexPacket(void *packet, u32 tbp_offset, u32 cbp_offset);
extern void *EgField_UploadTexOnly(void *tex_header);
extern void sceGsSetDefLoadImage(
    EgStageW11GsLoadImage *lp,
    s16 dbp,
    s16 dbw,
    s16 dpsm,
    s16 dsax,
    s16 dsay,
    s16 rrw,
    s16 rrh
);
extern void FlushCache(s32 mode);
extern void sceGsExecLoadImage(EgStageW11GsLoadImage *lp, const void *src_addr);

/* Pure inline helpers */
static inline void *egstage_w11_ptr_from_addr(u32 addr) {
    return (void *)(uintptr_t)addr;
}

static inline EgStageW11GsUploadEntry *egstage_w11_upload_entries_from_addr(u32 addr) {
    return (EgStageW11GsUploadEntry *)(uintptr_t)addr;
}

static inline u32 egstage_w11_read_u32_at_addr(u32 base_addr, u32 offset) {
    u32 val;
    const u8 *base = (const u8 *)(uintptr_t)base_addr;
    memcpy(&val, base + offset, sizeof(val));
    return val;
}

static inline u32 egstage_w11_heap_remaining(u32 cursor) {
    return (g_egboot_main_heap_ptr + EGSTAGE_W11_MAIN_HEAP_BYTES) - cursor;
}

void EgStage_UpdateSceneNodeCollisions(void);
void EgStage_Noop(void);
void EgStage_LoadHudTextures(s32 wait_mode);
void EgStage_LoadAnimTextureBank(s32 mode);
void EgStage_ClearSaveChunkB(void);
void EgStage_ConfigureRenderBuffer(s32 mode_type, s32 item_id, s32 slot_mask);
void EgStage_UpdateAmbientParticles(void);
void EgStage_InitAmbientParticles(
    s32 count,
    s32 max_alpha,
    s32 speed_param,
    f32 wind_scale,
    f32 spawn_prob,
    u32 rgba0,
    u32 rgba1,
    u32 rgba2,
    u32 rgba3
);
void EgStage_LoadGsImageRect(
    const void *src,
    s32 dbp,
    s32 dpsm,
    s32 dsax,
    s32 dsay,
    s32 width,
    s32 height
);
void EgStage_ResetMenuAndHudState(void);

#endif /* EG_STAGE_LOAD_HUD_AMBIENT_H */
