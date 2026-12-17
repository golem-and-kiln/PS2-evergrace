#include "common.h"
#include "boot/gs_write_gif.h"

static void EgBoot_SendGifPacketSync(const void *packet, u32 qwc) {
    while ((EGBOOT_DMAC_GIF_DIRECT->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
    EGBOOT_DMAC_GIF_DIRECT->qwc = qwc;
    EGBOOT_DMAC_GIF_DIRECT->madr = packet;
    EGBOOT_DMAC_GIF_DIRECT->chcr = EGBOOT_DMAC_CHCR_STR;
    while ((EGBOOT_DMAC_GIF_DIRECT->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
}

static void EgBoot_SendGifSingleAd(EgBootGifAdPacket1 *packet, u64 reg, u64 data) {
    packet->tag.tag_lo = EGBOOT_GIFTAG_AD1_LO;
    packet->tag.tag_hi = EGBOOT_GIFTAG_AD_HI;
    packet->entries[0].data = data;
    packet->entries[0].reg = reg;
    EgBoot_SendGifPacketSync(packet, 2U);
}

void EgBoot_SetGsPabe(u32 enable) {
    EgBoot_SendGifSingleAd(&g_egboot_gif_pabe_pkt, EGBOOT_GS_REG_PABE, (u64)enable);
}

void EgBoot_SetGsFogColor(u32 red, u32 green, u32 blue) {
    u64 packed_color = (u64)red | ((u64)green << 8) | ((u64)blue << 16);
    EgBoot_SendGifSingleAd(&g_egboot_gif_fogcol_pkt, EGBOOT_GS_REG_FOGCOL, packed_color);
}

void EgBoot_WriteGsRegSplit(u32 gs_reg, u32 data_lo, u32 data_hi) {
    u64 packed_data = (u64)data_lo | ((u64)data_hi << 32);
    EgBoot_SendGifSingleAd(&g_egboot_gif_reg_split_pkt, (u64)gs_reg, packed_data);
}

void EgBoot_WriteGsRegPacked24(u32 gs_reg, u32 low_bits, u32 psm_bits, u32 high_bits) {
    u64 packed_data = (u64)low_bits | ((u64)psm_bits << 24) | ((u64)high_bits << 32);
    EgBoot_SendGifSingleAd(&g_egboot_gif_reg_packed24_pkt, (u64)gs_reg, packed_data);
}

void EgBoot_WriteGsRegPacked15(u32 gs_reg, u32 ta0_bits, u32 aem_bit, u32 ta1_bits) {
    u64 packed_data = (u64)ta0_bits | ((u64)aem_bit << 15) | ((u64)ta1_bits << 32);
    EgBoot_SendGifSingleAd(&g_egboot_gif_reg_packed15_pkt, (u64)gs_reg, packed_data);
}

void EgBoot_WriteGsReg64(u32 gs_reg, u64 value) {
    EgBoot_SendGifSingleAd(&g_egboot_gif_reg64_pkt, (u64)gs_reg, value);
}

void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val) {
    EgBootGifAdPacket3 *packet = &g_egboot_gif_triplet_pkt;

    packet->tag.tag_lo = EGBOOT_GIFTAG_AD3_LO;
    packet->tag.tag_hi = EGBOOT_GIFTAG_AD_HI;
    packet->entries[0].data = ((u64)shifted_val << 5) | ((u64)shifted_val << 6);
    packet->entries[0].reg = (u64)reg0;
    packet->entries[1].data = 0ULL;
    packet->entries[1].reg = (u64)reg1;
    packet->entries[2].data = 4ULL;
    packet->entries[2].reg = EGBOOT_GS_REG_TEXCLUT;
    EgBoot_SendGifPacketSync(packet, 4U);
}

void EgBoot_MarkSceneNodesDirty(void) {
    s32 i;

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        g_egboot_entity_a_list[i].culled_flag_142 = 0;
        g_egboot_entity_a_list[i].dirty_state_145 = 2;
    }

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        g_egboot_entity_b_list[i].culled_flag_142 = 0;
        g_egboot_entity_b_list[i].dirty_state_145 = 2;
    }

    for (i = 0; i < EGBOOT_STATIC_NODE_COUNT; i++) {
        if (g_egboot_static_nodes_1b0[i].child_list != NULL) {
            g_egboot_static_nodes_1b0[i].culled_flag_142 = 0;
            g_egboot_static_nodes_1b0[i].dirty_state_145 = 2;
        }
    }

    for (i = 0; i < EGBOOT_STATIC_NODE_COUNT; i++) {
        if (g_egboot_static_nodes_220[i].child_list != NULL) {
            g_egboot_static_nodes_220[i].culled_flag_142 = 0;
            g_egboot_static_nodes_220[i].dirty_state_145 = 2;
        }
    }

    if (g_egboot_root_scene_node.child_list != NULL) {
        g_egboot_root_scene_node.culled_flag_142 = 0;
        g_egboot_root_scene_node.dirty_state_145 = 2;
    }

    g_egboot_scene_dirty_flag = 1;
}
