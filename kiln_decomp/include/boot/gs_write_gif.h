#ifndef EG_BOOT_GS_WRITE_GIF_H
#define EG_BOOT_GS_WRITE_GIF_H

#include "common.h"
#include "boot/vif1_chain_buffer.h"

#define EGBOOT_GIFTAG_AD1_LO 0x1000000000008001ULL
#define EGBOOT_GIFTAG_AD3_LO 0x1000000000008003ULL
#define EGBOOT_GIFTAG_AD_HI 0x000000000000000EULL
#define EGBOOT_GS_REG_TEXCLUT 0x1CULL
#define EGBOOT_GS_REG_FOGCOL 0x3DULL
#define EGBOOT_GS_REG_PABE 0x49ULL
#define EGBOOT_STATIC_NODE_COUNT 32

typedef struct EgBootGifTag {
    u64 tag_lo;
    u64 tag_hi;
} EgBootGifTag;

typedef struct EgBootGifAdEntry {
    u64 data;
    u64 reg;
} EgBootGifAdEntry;

typedef struct EgBootGifAdPacket1 {
    EgBootGifTag tag;
    EgBootGifAdEntry entries[1];
} EgBootGifAdPacket1;

typedef struct EgBootGifAdPacket3 {
    EgBootGifTag tag;
    EgBootGifAdEntry entries[3];
} EgBootGifAdPacket3;

typedef struct EgBootDmacGifDirect {
    u32 chcr;
    u32 pad_04[3];
    const void *madr;
    u32 pad_14[3];
    u32 qwc;
} EgBootDmacGifDirect;

#define EGBOOT_DMAC_GIF_DIRECT ((volatile EgBootDmacGifDirect *)0x1000A000)

typedef struct EgBootNodeStride220 {
    u32 pad_00[68];
    EgBootNodeList *child_list;
    u32 pad_114[2];
    EgBootNodeList *sibling_list;
    u32 pad_120[8];
    u8 pad_140[2];
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 pad_144;
    u8 dirty_state_145;
    u8 pad_146[2];
    u32 pad_148[54];
} EgBootNodeStride220;

typedef struct EgBootNodeStride200 {
    u32 pad_00[68];
    EgBootNodeList *child_list;
    u32 pad_114[2];
    EgBootNodeList *sibling_list;
    u32 pad_120[8];
    u8 pad_140[2];
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 pad_144;
    u8 dirty_state_145;
    u8 pad_146[2];
    u32 pad_148[46];
} EgBootNodeStride200;

typedef struct EgBootNodeStride1B0 {
    u32 pad_00[68];
    EgBootNodeList *child_list;
    u32 pad_114[2];
    EgBootNodeList *sibling_list;
    u32 pad_120[8];
    u8 pad_140[2];
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 pad_144;
    u8 dirty_state_145;
    u8 pad_146[2];
    u32 pad_148[26];
} EgBootNodeStride1B0;

extern EgBootGifAdPacket1 g_egboot_gif_pabe_pkt;
extern EgBootGifAdPacket1 g_egboot_gif_fogcol_pkt;
extern EgBootGifAdPacket1 g_egboot_gif_reg_split_pkt;
extern EgBootGifAdPacket1 g_egboot_gif_reg_packed24_pkt;
extern EgBootGifAdPacket1 g_egboot_gif_reg_packed15_pkt;
extern EgBootGifAdPacket1 g_egboot_gif_reg64_pkt;
extern EgBootGifAdPacket3 g_egboot_gif_triplet_pkt;

extern s32 g_egboot_entity_a_count;
extern EgBootNodeStride220 *g_egboot_entity_a_list;
extern s32 g_egboot_entity_b_count;
extern EgBootNodeStride200 *g_egboot_entity_b_list;
extern EgBootNodeStride1B0 g_egboot_static_nodes_1b0[EGBOOT_STATIC_NODE_COUNT];
extern EgBootNodeStride220 g_egboot_static_nodes_220[EGBOOT_STATIC_NODE_COUNT];
extern EgBootNodeStride220 g_egboot_root_scene_node;
extern s32 g_egboot_scene_dirty_flag;

void EgBoot_SetGsPabe(u32 enable);
void EgBoot_SetGsFogColor(u32 red, u32 green, u32 blue);
void EgBoot_WriteGsRegSplit(u32 gs_reg, u32 data_lo, u32 data_hi);
void EgBoot_WriteGsRegPacked24(u32 gs_reg, u32 low_bits, u32 psm_bits, u32 high_bits);
void EgBoot_WriteGsRegPacked15(u32 gs_reg, u32 ta0_bits, u32 aem_bit, u32 ta1_bits);
void EgBoot_WriteGsReg64(u32 gs_reg, u64 value);
void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
void EgBoot_MarkSceneNodesDirty(void);

#endif /* EG_BOOT_GS_WRITE_GIF_H */
