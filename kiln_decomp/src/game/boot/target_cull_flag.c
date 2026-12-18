#include "common.h"
#include "boot/target_cull_flag.h"

static void EgBoot_ApplyTargetCullFlag(u8 *flag_142_out, const EgBootLayerNode *target, u32 active_mask) {
    if (target != NULL && (target->node_type == 1U || target->node_type == 2U)) {
        *flag_142_out = ((target->layer_mask & active_mask) == 0U) ? 1U : 0U;
    }
}

static void EgBoot_WriteVifUnpackRef(EgBootDmaTag *tags, u32 vif_unpack_cmd, u32 ref_qwc, EgBootDmaTag *ref_data) {
    tags[0].ctrl = EGBOOT_DMAC_TAG_CNT_QWC1;
    tags[0].next = NULL;
    tags[0].data0 = 0U;
    tags[0].data1 = 0U;

    tags[1].ctrl = 0U;
    tags[1].next = NULL;
    tags[1].data0 = 0U;
    tags[1].data1 = vif_unpack_cmd;

    tags[2].ctrl = EGBOOT_DMAC_TAG_REF_BASE | ref_qwc;
    tags[2].next = ref_data;
    tags[2].data0 = 0U;
    tags[2].data1 = 0U;
}

void EgBoot_UpdateSceneNodeVisibility(void) {
    u32 active_mask;
    s32 i;

    if (g_egboot_visibility_mode == 1) {
        const EgBootLayerNode *active_cam = g_egboot_active_camera_node;
        if (active_cam != NULL && active_cam->node_type != 3U) {
            g_egboot_active_layer_mask = active_cam->layer_mask;
        }
    }

    active_mask = g_egboot_active_layer_mask;
    if (g_egboot_scene_dirty_flag != 0 || active_mask != g_egboot_prev_layer_mask) {
        if (g_egboot_scene_dirty_flag != 0) {
            g_egboot_scene_dirty_flag = 0;
        }
        g_egboot_prev_layer_mask = active_mask;

        for (i = 0; i < g_egboot_entity_a_count; i++) {
            u32 node_mask = g_egboot_entity_a_list[i].pad_148[0];
            g_egboot_entity_a_list[i].culled_flag_142 = ((node_mask & active_mask) == 0U) ? 1U : 0U;
        }

        for (i = 0; i < g_egboot_entity_b_count; i++) {
            u32 flags_hi = g_egboot_entity_b_list[i].pad_148[43];
            if ((flags_hi & 0xCU) == 0x4U) {
                g_egboot_entity_b_list[i].culled_flag_142 = 0U;
            } else {
                u32 node_mask = g_egboot_entity_b_list[i].pad_148[0];
                g_egboot_entity_b_list[i].culled_flag_142 = ((node_mask & active_mask) == 0U) ? 1U : 0U;
            }
        }
    }

    for (i = 0; i < EGBOOT_STATIC_NODE_COUNT; i++) {
        if (g_egboot_static_nodes_220[i].child_list != NULL) {
            const EgBootLayerNode *target = (const EgBootLayerNode *)(u64)g_egboot_static_nodes_220[i].pad_148[22];
            EgBoot_ApplyTargetCullFlag(&g_egboot_static_nodes_220[i].culled_flag_142, target, active_mask);
        }
    }

    for (i = 0; i < EGBOOT_STATIC_NODE_COUNT; i++) {
        if (g_egboot_static_nodes_1b0[i].child_list != NULL) {
            const EgBootLayerNode *target = (const EgBootLayerNode *)(u64)g_egboot_static_nodes_1b0[i].pad_148[6];
            EgBoot_ApplyTargetCullFlag(&g_egboot_static_nodes_1b0[i].culled_flag_142, target, active_mask);
        }
    }

    if (g_egboot_root_scene_node.child_list != NULL) {
        const EgBootLayerNode *target = (const EgBootLayerNode *)(u64)g_egboot_root_scene_node.pad_148[22];
        EgBoot_ApplyTargetCullFlag(&g_egboot_root_scene_node.culled_flag_142, target, active_mask);
    }
}

EgBootDmaTag *EgBoot_BuildVif1DefaultPacket(EgBootDmaTag *tag, EgBootDmaTag *packet_tags) {
    EgBootDmaTag *old_next = tag->next;

    tag->next = packet_tags;
    EgBoot_WriteVifUnpackRef(&packet_tags[0], EGBOOT_VIF_UNPACK_INIT_A, 3U, g_egboot_vif_init_block_a);
    EgBoot_WriteVifUnpackRef(&packet_tags[3], EGBOOT_VIF_UNPACK_INIT_B, 4U, g_egboot_vif_init_block_b);
    EgBoot_WriteVifUnpackRef(&packet_tags[6], EGBOOT_VIF_UNPACK_INIT_C, 1U, g_egboot_vif_init_block_c);
    EgBoot_WriteVifUnpackRef(&packet_tags[9], EGBOOT_VIF_UNPACK_INIT_D, 32U, g_egboot_vif_init_block_d);
    EgBoot_WriteVifUnpackRef(&packet_tags[12], EGBOOT_VIF_UNPACK_INIT_E, 1U, g_egboot_vif_init_block_e);
    EgBoot_WriteVifUnpackRef(&packet_tags[15], EGBOOT_VIF_UNPACK_INIT_F, 2U, g_egboot_vif_init_block_f);
    EgBoot_WriteVifUnpackRef(&packet_tags[18], EGBOOT_VIF_UNPACK_INIT_G, 1U, g_egboot_vif_init_block_g);

    packet_tags[21].ctrl = EGBOOT_DMAC_TAG_END & ~0x50000000U;
    packet_tags[21].next = old_next;
    packet_tags[21].data0 = 0U;
    packet_tags[21].data1 = 0U;

    return &packet_tags[EGBOOT_VIF_DEFAULT_TAG_COUNT];
}
