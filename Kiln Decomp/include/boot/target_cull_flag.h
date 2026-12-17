#ifndef EG_BOOT_TARGET_CULL_FLAG_H
#define EG_BOOT_TARGET_CULL_FLAG_H

#include "common.h"
#include "boot/vif1_chain_buffer.h"
#include "boot/gs_write_gif.h"

#define EGBOOT_DMAC_TAG_CNT_QWC1 0x10000001U
#define EGBOOT_DMAC_TAG_REF_BASE 0x30000000U
#define EGBOOT_VIF_UNPACK_INIT_A 0x6C030008U
#define EGBOOT_VIF_UNPACK_INIT_B 0x6C04000BU
#define EGBOOT_VIF_UNPACK_INIT_C 0x6C010010U
#define EGBOOT_VIF_UNPACK_INIT_D 0x6C200023U
#define EGBOOT_VIF_UNPACK_INIT_E 0x6C010015U
#define EGBOOT_VIF_UNPACK_INIT_F 0x6C020016U
#define EGBOOT_VIF_UNPACK_INIT_G 0x6C010020U
#define EGBOOT_VIF_DEFAULT_TAG_COUNT 22

typedef struct EgBootLayerNode {
    u32 pad_00[80];
    u8 pad_140;
    u8 node_type;
    u8 pad_142[2];
    u32 pad_144;
    u32 layer_mask;
} EgBootLayerNode;

extern s32 g_egboot_visibility_mode;
extern EgBootLayerNode *g_egboot_active_camera_node;
extern u32 g_egboot_active_layer_mask;
extern u32 g_egboot_prev_layer_mask;

extern EgBootDmaTag g_egboot_vif_init_block_a[];
extern EgBootDmaTag g_egboot_vif_init_block_b[];
extern EgBootDmaTag g_egboot_vif_init_block_c[];
extern EgBootDmaTag g_egboot_vif_init_block_d[];
extern EgBootDmaTag g_egboot_vif_init_block_e[];
extern EgBootDmaTag g_egboot_vif_init_block_f[];
extern EgBootDmaTag g_egboot_vif_init_block_g[];

void EgBoot_UpdateSceneNodeVisibility(void);
EgBootDmaTag *EgBoot_BuildVif1DefaultPacket(EgBootDmaTag *tag, EgBootDmaTag *packet_tags);

#endif /* EG_BOOT_TARGET_CULL_FLAG_H */
