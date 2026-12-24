#ifndef EG_BOOT_VIF1_CHAIN_BUFFER_H
#define EG_BOOT_VIF1_CHAIN_BUFFER_H

#include "common.h"

#define EGBOOT_SLOT_TABLE_LEN 192
#define EGBOOT_VIF_PACKET_BUF_SIZE 0x10000
#define EGBOOT_DMAC_TAG_NEXT 0x20000000U
#define EGBOOT_DMAC_TAG_END 0x70000000U
#define EGBOOT_DMAC_CHCR_STR 0x100U
#define EGBOOT_DMAC_VIF1_START 0x105U
#define EGBOOT_DMAC_GIF_START_BASE 0x101U
#define EGBOOT_DMAC_MADR_MASK 0x7FFFFFFFU
#define EGBOOT_GROUP_TAG_PREFIX 0x15000000U

typedef struct Vif1ChainBufferEgBootVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vif1ChainBufferEgBootVec4;

typedef struct EgBootPacketSlot {
    u32 pad_00[2];
    u32 *write_cursor;
} EgBootPacketSlot;

typedef struct EgBootPacketGroup {
    u32 pad_00[4];
    EgBootPacketSlot *slots[2];
} EgBootPacketGroup;

typedef struct EgBootDmaTag {
    u32 ctrl;
    struct EgBootDmaTag *next;
    u32 data0;
    u32 data1;
} EgBootDmaTag;

typedef struct EgBootDmacChannel {
    u32 chcr;
    u32 pad_04[3];
    u32 madr;
    u32 pad_14[3];
    u32 qwc;
    u32 pad_24[3];
    const void *tadr;
} EgBootDmacChannel;

#define EGBOOT_DMAC_VIF1 ((volatile EgBootDmacChannel *)0x10009000)
#define EGBOOT_DMAC_GIF ((volatile EgBootDmacChannel *)0x1000A000)

struct EgBootSceneNode;

typedef struct EgBootNodeList {
    u32 pad_00[4];
    struct EgBootSceneNode **nodes;
} EgBootNodeList;

typedef struct EgBootSceneNode {
    u32 pad_00[68];
    EgBootNodeList *child_list;
    u32 pad_114[2];
    EgBootNodeList *sibling_list;
    u32 pad_120[8];
    u8 pad_140[3];
    u8 inactive_flag;
} EgBootSceneNode;

extern s32 g_egboot_slot_id_table_a[EGBOOT_SLOT_TABLE_LEN];
extern s32 g_egboot_slot_id_table_b[EGBOOT_SLOT_TABLE_LEN];
extern u8 g_egboot_vif_packet_buffers[2][EGBOOT_VIF_PACKET_BUF_SIZE];
extern u8 g_egboot_vif_mode_flag;
extern EgBootDmaTag g_egboot_vif_chain_tags[2][2];
extern EgBootDmaTag g_egboot_vif_main_tags[EGBOOT_SLOT_TABLE_LEN];
extern Vif1ChainBufferEgBootVec4 g_egboot_vec4_scale;
extern EgBootDmaTag g_egboot_gif_default_tag;
extern u32 g_egboot_vif_buffer_index;
extern u8 *g_egboot_vif_packet_cursor;
extern u8 *g_egboot_vif_main_packet_cursor;

extern u8 g_egboot_main_heap_arena[];
extern u8 g_egboot_sub_heap_arena[];
extern u8 g_egboot_scratch_bank_0[];
extern u8 g_egboot_scratch_bank_1[];
extern u8 g_egboot_scratch_bank_2[];
extern u8 g_egboot_scratch_bank_3[];
extern u8 *g_egboot_main_heap_ptr;
extern u8 *g_egboot_sub_heap_ptr;
extern u8 *g_egboot_scratch_bank_ptr_0;
extern u8 *g_egboot_scratch_bank_ptr_1;
extern u8 *g_egboot_scratch_bank_ptr_2;
extern u8 *g_egboot_scratch_bank_ptr_3;

extern void FlushCache(s32 mode);
extern EgBootDmaTag *EgBoot_BuildVif1DefaultPacket(EgBootDmaTag *tag, EgBootDmaTag *packet_tags);
extern void Memory_ZeroWords(void *arena_base, u32 arena_size);

void EgBoot_ResetSlotTables(void);
s32 EgBoot_IsVifModeEnabled(void);
void EgBoot_WriteGroupTag(EgBootPacketGroup *group, u32 tag_param);
void EgBoot_InitVif1BufferChain(void);
s32 EgBoot_HasActiveSiblingWithChildren(EgBootSceneNode *node, EgBootSceneNode *first_candidate);
void EgBoot_ScaleVec4ByConst(const Vif1ChainBufferEgBootVec4 *src, s32 unused_param, Vif1ChainBufferEgBootVec4 *dst);
void EgBoot_StartGifDma(u32 src_addr, u32 qwc, u32 dma_mode, s32 skip_cache_flush);
void EgBoot_KickVif1MainChain(void);
void EgBoot_KickVif1BufferChain(void);
void EgBoot_InitVif1MainChain(s32 setup_first_tag);
void EgBoot_InitMemoryArenas(void);

#endif /* EG_BOOT_VIF1_CHAIN_BUFFER_H */
