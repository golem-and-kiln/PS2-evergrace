#ifndef EG_BOOT_GS_TEXTURE_DISPLAY_H
#define EG_BOOT_GS_TEXTURE_DISPLAY_H

#include "common.h"
#include "boot/submit_node_cull.h"

#define EGBOOT_GIF_D2_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGBOOT_GIF_D2_MADR ((volatile u32 *)(u64)0x1000A010U)
#define EGBOOT_GIF_D2_QWC ((volatile u32 *)(u64)0x1000A020U)

#define EGBOOT_PKT_ALPHA_PHYS 0x0177A120U
#define EGBOOT_PKT_CLAMP_PHYS 0x0177A140U
#define EGBOOT_PKT_TEX1_PHYS 0x0177A2C0U
#define EGBOOT_PKT_ALPHA_UNCACHED ((volatile EgBootGsAdPacket *)(u64)0x2177A120U)
#define EGBOOT_PKT_CLAMP_UNCACHED ((volatile EgBootGsAdPacket *)(u64)0x2177A140U)
#define EGBOOT_PKT_TEX1_UNCACHED ((volatile EgBootGsAdPacket *)(u64)0x2177A2C0U)

#define EGBOOT_STORE_RING_BASE 0x0177BB00U
#define EGBOOT_STORE_RING_STRIDE 0x70
#define EGBOOT_EE_PHYS_MASK 0x0FFFFFFFU
#define EGBOOT_EE_UNCACHED_BIT 0x20000000U
#define EGBOOT_UNCACHED_U32(addr) (((u32)(addr) & EGBOOT_EE_PHYS_MASK) | EGBOOT_EE_UNCACHED_BIT)

#define EGBOOT_PARTICLE_COUNT 256
#define EGBOOT_PARTICLE_DEPTH_SCALE 100000.0f
#define EGBOOT_MIP_LOD_TABLE_LEN 32
#define EGBOOT_SCREEN_OFF_X_FIXED 0x6C0
#define EGBOOT_SCREEN_OFF_Y_FIXED 0x790

typedef struct EgBootGsAdPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 data;
    u64 addr;
} EgBootGsAdPacket;

typedef struct EgBootW6DisplayEnv {
    u64 pad_00[0x2C];
    u64 reg_160;
    u64 pad_168[3];
    u64 reg_180;
    u64 pad_188[0x29];
    u64 reg_2d0;
    u64 pad_2d8[3];
    u64 reg_2f0;
    u64 pad_2f8;
} EgBootW6DisplayEnv;

typedef struct EgBootW6ParticleSlot {
    u32 pad_00[0x1E];
    f32 sort_depth;
    u32 pad_7c[0x2E];
    s32 ot_bucket;
    u32 pad_138;
    u8 pad_13c[3];
    u8 ot_table_select;
    u8 pad_140[5];
    u8 visible_flag;
    u8 pad_146[2];
    u32 pad_148;
    void *ot_next;
    u32 pad_150[5];
    s16 active;
    u16 pad_166;
    u32 pad_168[2];
} EgBootW6ParticleSlot;

typedef struct GsTextureDisplayEgBootSpriteQword {
    u32 w[4];
} GsTextureDisplayEgBootSpriteQword;

typedef struct EgBootScriptFlags {
    u8 active;
    u8 sub_flag;
    u16 extra_flags;
} EgBootScriptFlags;

typedef struct EgBootOverlayCfgHead {
    s32 status;
    u32 pad_04[3];
    u8 active;
    u8 pad_11[3];
} EgBootOverlayCfgHead;

_Static_assert(sizeof(EgBootGsAdPacket) == 0x20, "EgBootGsAdPacket size");
_Static_assert(sizeof(EgBootW6DisplayEnv) == 0x300, "EgBootW6DisplayEnv size");
_Static_assert(sizeof(GsTextureDisplayEgBootSpriteQword) == 0x10, "EgBootSpriteQword size");

extern EgBootW6DisplayEnv g_egcore_display_env;
extern s32 g_egcore_display_env_flag;
extern u32 g_egcore_gif_buffer_index;
extern s32 g_egboot_vif_buffer_index;
extern s32 g_egboot_load_slot_index;
extern s32 g_egboot_store_slot_index;
extern f32 g_egboot_mip_lod_table[EGBOOT_MIP_LOD_TABLE_LEN];
extern EgBootW6ParticleSlot g_egrender_particles[EGBOOT_PARTICLE_COUNT];
extern EgBootScriptFlags g_eganim_script_paused;

extern void EgAnim_ClearGsTextureMemory(void);
extern void EgUtil_InitCdStream(void);
extern void EgUtil_InitTimerStub(void);
extern void SCE__sceSifInitIopHeap(void);
extern void EgWorld_InitSoundSystem(void);
extern void EgWorld_ResetDefaultWeights(void);
extern void EgBoot_InitMemoryArenas(void);
extern void EgField_InitAllSpawnSlots(void);
extern void EgRender_NoopStub(void);
extern void EgActor_ResetSlotTables(void);

extern void SCE__sceGsSetDefDBuffDc(EgBootW6DisplayEnv *env, s32 psm, s32 width, s32 height, s32 ztest, s32 zpsm, s32 clear);
extern void sceGsSyncV(s32 mode);
extern void sceGsSetDefLoadImage(u32 lp, s16 dbp, s16 dbw, s16 dpsm, s16 dsax, s16 dsay, s16 rrw, s16 rrh);
extern void sceGsExecLoadImage(u32 lp, void *src_addr);
extern void sceGsSetDefStoreImage(u32 sp, s16 sbp, s16 sbw, s16 spsm, s16 ssax, s16 ssay, s16 rrw, s16 rrh);
extern void SCE__sceGsExecStoreImage(u32 sp, void *dst_addr);
extern void EgBoot_SetGsPabe(s32 enable);
extern void EgBoot_WriteGsRegPacked16(s32 reg, s32 val_a, s32 val_b, s32 val_c, s32 val_d);
extern void EgBoot_WriteGsRegPacked15(s32 reg, s32 val_a, s32 val_b, s32 val_c);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void EgBoot_UpdateParticleTransformScaled(EgBootW6ParticleSlot *slot);

void EgBoot_InitDisplayBuffers(void);
void EgBoot_InitSubsystems(void);
void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c);
void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
void EgBoot_SetGsClamp(s32 reg, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv);
void EgBoot_SetGsTex1(s32 reg, s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k);
void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);
void EgBoot_InitGraphicsState(void);
void EgBoot_SubmitParticleDrawTasks(void);
GsTextureDisplayEgBootSpriteQword *EgBoot_AppendSpriteGifQuad(
    GsTextureDisplayEgBootSpriteQword *out_pkt,
    const GsTextureDisplayEgBootSpriteQword *uv_pair,
    const GsTextureDisplayEgBootSpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);

#endif /* EG_BOOT_GS_TEXTURE_DISPLAY_H */
