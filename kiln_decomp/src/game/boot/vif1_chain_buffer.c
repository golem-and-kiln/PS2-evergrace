#include "common.h"
#include "boot/vif1_chain_buffer.h"

void EgBoot_ResetSlotTables(void) {
    s32 i;

    for (i = 0; i < EGBOOT_SLOT_TABLE_LEN; i++) {
        g_egboot_slot_id_table_a[i] = -1;
        g_egboot_slot_id_table_b[i] = -1;
    }
}

s32 EgBoot_IsVifModeEnabled(void) {
    return (g_egboot_vif_mode_flag == 1);
}

void EgBoot_WriteGroupTag(EgBootPacketGroup *group, u32 tag_param) {
    u32 tag_word = tag_param | EGBOOT_GROUP_TAG_PREFIX;
    s32 i;

    for (i = 0; i < 2; i++) {
        EgBootPacketSlot *slot = group->slots[i];
        if (slot != NULL) {
            *slot->write_cursor = tag_word;
        }
    }
}

void EgBoot_InitVif1BufferChain(void) {
    u32 buf_index = g_egboot_vif_buffer_index;
    s32 i;

    for (i = 0; i < 1; i++) {
        g_egboot_vif_chain_tags[buf_index][i].ctrl = EGBOOT_DMAC_TAG_NEXT;
        g_egboot_vif_chain_tags[buf_index][i].next = &g_egboot_vif_chain_tags[buf_index][i + 1];
    }
    g_egboot_vif_chain_tags[buf_index][1].ctrl = EGBOOT_DMAC_TAG_END;
    g_egboot_vif_chain_tags[buf_index][1].next = NULL;
    g_egboot_vif_packet_cursor = g_egboot_vif_packet_buffers[buf_index];
}

s32 EgBoot_HasActiveSiblingWithChildren(EgBootSceneNode *node, EgBootSceneNode *first_candidate) {
    EgBootNodeList *sibling_list = node->sibling_list;
    EgBootSceneNode **end_cursor = sibling_list->nodes;
    EgBootSceneNode *first_node;
    EgBootSceneNode *curr_node;

    while (*end_cursor != NULL) {
        end_cursor++;
    }
    first_node = sibling_list->nodes[0];
    if (first_candidate == first_node) {
        return 0;
    }
    do {
        end_cursor--;
        curr_node = *end_cursor;
        if (curr_node->inactive_flag == 0 && curr_node->child_list->nodes != NULL) {
            return 1;
        }
    } while (curr_node != first_node);

    return 0;
}

void EgBoot_ScaleVec4ByConst(const Vif1ChainBufferEgBootVec4 *src, s32 unused_param, Vif1ChainBufferEgBootVec4 *dst) {
    (void)unused_param;
    dst->x = src->x * g_egboot_vec4_scale.x;
    dst->y = src->y * g_egboot_vec4_scale.y;
    dst->z = src->z * g_egboot_vec4_scale.z;
    dst->w = src->w * g_egboot_vec4_scale.w;
}

void EgBoot_StartGifDma(u32 src_addr, u32 qwc, u32 dma_mode, s32 skip_cache_flush) {
    if (skip_cache_flush == 0) {
        FlushCache(0);
    }
    while ((EGBOOT_DMAC_GIF->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
    EGBOOT_DMAC_GIF->qwc = qwc;
    EGBOOT_DMAC_GIF->madr = src_addr & EGBOOT_DMAC_MADR_MASK;
    EGBOOT_DMAC_GIF->tadr = &g_egboot_gif_default_tag;
    EGBOOT_DMAC_GIF->chcr = (dma_mode << 2) | EGBOOT_DMAC_GIF_START_BASE;
}

void EgBoot_KickVif1MainChain(void) {
    FlushCache(0);
    while ((EGBOOT_DMAC_VIF1->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
    EGBOOT_DMAC_VIF1->qwc = 0U;
    EGBOOT_DMAC_VIF1->madr = 0U;
    EGBOOT_DMAC_VIF1->tadr = &g_egboot_vif_main_tags[0];
    EGBOOT_DMAC_VIF1->chcr = EGBOOT_DMAC_VIF1_START;
}

void EgBoot_KickVif1BufferChain(void) {
    u32 buf_index;

    FlushCache(0);
    buf_index = g_egboot_vif_buffer_index;
    while ((EGBOOT_DMAC_VIF1->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
    EGBOOT_DMAC_VIF1->qwc = 0U;
    EGBOOT_DMAC_VIF1->madr = 0U;
    EGBOOT_DMAC_VIF1->tadr = &g_egboot_vif_chain_tags[buf_index][0];
    EGBOOT_DMAC_VIF1->chcr = EGBOOT_DMAC_VIF1_START;
    g_egboot_vif_buffer_index = (buf_index == 0U) ? 1U : 0U;
}

void EgBoot_InitVif1MainChain(s32 setup_first_tag) {
    s32 i;

    for (i = 0; i < (EGBOOT_SLOT_TABLE_LEN - 1); i++) {
        g_egboot_vif_main_tags[i].ctrl = EGBOOT_DMAC_TAG_NEXT;
        g_egboot_vif_main_tags[i].next = &g_egboot_vif_main_tags[i + 1];
    }
    g_egboot_vif_main_tags[EGBOOT_SLOT_TABLE_LEN - 1].ctrl = EGBOOT_DMAC_TAG_END;
    g_egboot_vif_main_tags[EGBOOT_SLOT_TABLE_LEN - 1].next = NULL;
    g_egboot_vif_main_packet_cursor = g_egboot_vif_packet_buffers[0];
    if (setup_first_tag != 0) {
        g_egboot_vif_main_packet_cursor = (u8 *)EgBoot_BuildVif1DefaultPacket(&g_egboot_vif_main_tags[1], (EgBootDmaTag *)g_egboot_vif_main_packet_cursor);
    }
}

void EgBoot_InitMemoryArenas(void) {
    Memory_ZeroWords(g_egboot_main_heap_arena, 0x440000U);
    Memory_ZeroWords(g_egboot_sub_heap_arena, 0x89800U);
    g_egboot_main_heap_ptr = g_egboot_main_heap_arena;
    g_egboot_sub_heap_ptr = g_egboot_sub_heap_arena;
    g_egboot_scratch_bank_ptr_0 = g_egboot_scratch_bank_0;
    g_egboot_scratch_bank_ptr_1 = g_egboot_scratch_bank_1;
    g_egboot_scratch_bank_ptr_2 = g_egboot_scratch_bank_2;
    g_egboot_scratch_bank_ptr_3 = g_egboot_scratch_bank_3;
}
