#include "boot/node_vif_chain.h"

static s32 egboot_w11_matches_rig_group(
    const EgBootW11ModelHeader *target,
    const EgBootW11SceneNode *primary,
    const EgBootW11SceneNode *slots) {
    s32 i;

    if (target == primary->skel_meta) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (target == slots[i].skel_meta) {
            return 1;
        }
    }
    return 0;
}

static void egboot_w11_sync_party_rig_textures(
    const EgBootW11ModelHeader *node_skel,
    EgBootW11ModelHeader **last_skel) {
    if (egboot_w11_matches_rig_group(node_skel, &g_egfield_spawn_pos, g_egfield_equip_slots) != 0) {
        if (egboot_w11_matches_rig_group(*last_skel, &g_egfield_spawn_pos, g_egfield_equip_slots) == 0) {
            EgBoot_UploadGsTexture(
                g_egfield_equip_slots[0].skel_meta->tex_ptr_30,
                0x1E40,
                0,
                0,
                0x100,
                0x20,
                0);
            EgBoot_UploadGsTexture(g_egmenu_w6_equip_bg_tex, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            *last_skel = g_egfield_spawn_pos.skel_meta;
        }
    }

    if (egboot_w11_matches_rig_group(node_skel, &g_egboot_root_scene_node, g_egmenu_alt_sub_entities) != 0) {
        if (egboot_w11_matches_rig_group(*last_skel, &g_egboot_root_scene_node, g_egmenu_alt_sub_entities) == 0) {
            EgBoot_UploadGsTexture(
                g_egmenu_alt_sub_entities[0].skel_meta->tex_ptr_30,
                0x1E40,
                0,
                0,
                0x100,
                0x20,
                0);
            EgBoot_UploadGsTexture(g_egfield_w7_equip_tex_bank_b0, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            *last_skel = g_egboot_root_scene_node.skel_meta;
        }
    }
}

static void egboot_w11_upload_skel_texture_if_changed(
    EgBootW11ModelHeader *skel,
    EgBootW11ModelHeader **last_skel,
    u8 width_shift) {
    if (*last_skel != skel) {
        if (skel->tex_ptr_30 != NULL) {
            EgBoot_UploadGsTexture(
                skel->tex_ptr_30,
                0x1E40,
                0,
                0,
                (s32)width_shift << 6,
                0x20,
                0);
            *last_skel = skel;
        }
    }
}

/* 0x00106160 */
void EgBoot_ProcessOtSceneNodes(void) {
    EgBootW11ModelHeader *last_skel = EGBOOT_W11_MODEL_SENTINEL;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < EGBOOT_W11_OT_BUCKET_COUNT; slot_idx++) {
        EgBootW11SceneNode *node = g_egboot_slot_id_table_b[slot_idx];

        while (node != EGBOOT_W11_OT_SENTINEL) {
            EgBootW11ModelHeader *skel;

            switch (node->vis_stage) {
            case 0:
            case 6:
                egboot_w11_sync_party_rig_textures(node->skel_meta, &last_skel);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 1:
            case 2:
                EgBoot_DispatchNodeRender(node, (s32)node->ot_split_mode_13e, NULL);
                break;

            case 3:
                skel = node->skel_meta;
                egboot_w11_upload_skel_texture_if_changed(
                    skel,
                    &last_skel,
                    skel->flags_24->width_shift_131);
                EgBoot_DispatchNodeRender(node, (s32)node->ot_split_mode_13e, NULL);
                break;

            case 4:
                skel = node->skel_meta;
                egboot_w11_upload_skel_texture_if_changed(
                    skel,
                    &last_skel,
                    skel->flags_24->width_shift_18);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 5:
                skel = node->skel_meta;
                egboot_w11_upload_skel_texture_if_changed(
                    skel,
                    &last_skel,
                    skel->flags_24->width_shift_00);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 9:
                skel = node->skel_meta;
                egboot_w11_upload_skel_texture_if_changed(
                    skel,
                    &last_skel,
                    skel->flags_24->width_shift_131);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 7:
            case 8:
            default:
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;
            }

            node = node->ot_next;
        }
    }
}

static EgBootW11Qword *egboot_w11_append_mesh_vif_packets(
    EgBootW11SceneNode *node,
    EgBootW11Qword *out_pkt) {
    EgBootW11ModelHeader *model = node->skel_meta;

    if ((model->flags_01 & 1U) != 0U) {
        s32 group_count = (s32)model->group_count;
        s32 mesh_slot = 0;
        s32 group_idx;

        for (group_idx = 0; group_idx < group_count; group_idx++) {
            s32 part_count = (s32)model->sub_group->part_count;
            s32 part_idx;

            if (part_count > 0) {
                EgBootW11MeshPart *parts_base = *node->mesh_parts;

                for (part_idx = 0; part_idx < (s32)model->sub_group->part_count; part_idx++) {
                    EgBootW11MeshPart *part = &parts_base[part_idx];

                    if ((s32)part->group_id == group_idx && (group_idx & 0xFF) != 0xFF) {
                        EgBootW11MaterialEntry *mats_base = model->refs_10[0]->materials;

                        if (mats_base[group_idx].active_flag != 0U) {
                            g_egboot_w7_vif_tmpl_mesh[1].words[3] =
                                0x6C040000U | ((u32)(mesh_slot << 2) + 0x44U);
                            g_egboot_w7_vif_tmpl_mesh[2].words[1] = (u32)(uintptr_t)part;
                            egboot_w11_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_mesh, 3U);
                            out_pkt += 3;
                            mesh_slot++;
                        }
                    }
                }
            }
        }
    } else {
        egboot_w11_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_fallback, 3U);
        out_pkt += 3;
    }

    g_egboot_w7_vif_tmpl_node_tail[2].words[1] = (u32)(uintptr_t)(&node->pos_block);
    egboot_w11_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_node_tail, 3U);
    return out_pkt + 3;
}

static EgBootW11Qword *egboot_w11_append_end_chain_tag(
    EgBootW11Qword *out_pkt,
    u32 vif_addr,
    u32 prev_head) {
    out_pkt[0].words[0] = 0x50000000U;
    out_pkt[0].words[1] = vif_addr;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0x20000000U;
    out_pkt[1].words[1] = prev_head;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0U;

    return out_pkt + 2;
}

/* 0x00107230 */
EgBootW11Qword *EgBoot_BuildNodeVifChainAlt(
    EgBootW11SceneNode *node,
    EgBootW11OtBucket *ot_bucket,
    EgBootW11Qword *out_pkt) {
    u32 prev_head = ot_bucket->head;
    void *cb_128;

    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    if (node->vif_skip_cb_147 == 0U) {
        cb_128 = node->cb_128;
        if (cb_128 == NULL) {
            egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0d80, 3U);
        } else if (node->matrix_120[0] == 1U) {
            egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0ed0, 3U);
        } else {
            egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0f00, 3U);
        }
    } else {
        egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0e10, 3U);
        cb_128 = node->cb_128;
    }
    out_pkt += 3;

    egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0f30, 3U);
    out_pkt += 3;

    g_egboot_w7_vif_tmpl_node_head[2].words[1] = (u32)(uintptr_t)(&node->mat_80[0]);
    egboot_w11_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_node_head, 3U);
    out_pkt += 3;

    out_pkt = egboot_w11_append_mesh_vif_packets(node, out_pkt);

    if (cb_128 != NULL) {
        u32 mat_base = (u32)(uintptr_t)node->matrix_120;

        g_egboot_w11_vif_tmpl_1100[2].words[1] = mat_base + 0x10U;
        egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_1100, 3U);
        out_pkt += 3;

        g_egboot_w11_vif_tmpl_1130[2].words[1] = mat_base + 0x50U;
        egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_1130, 3U);
        out_pkt += 3;
    }

    return egboot_w11_append_end_chain_tag(
        out_pkt,
        node->skel_meta->refs_10[node->ot_split_mode_13e]->vif_addr,
        prev_head);
}

/* 0x001075A8 */
EgBootW11Qword *EgBoot_BuildNodeVifChainScaled(
    EgBootW11SceneNode *node,
    EgBootW11OtBucket *ot_bucket,
    EgBootW11Qword *out_pkt) {
    u32 prev_head = ot_bucket->head;
    u8 vis_stage = node->vis_stage;
    EgBootW11Vec4 color_vec;
    u32 init_addr_a;
    u32 init_addr_b;

    ot_bucket->head = (u32)(uintptr_t)out_pkt;

    if (vis_stage == 0U || vis_stage == 3U || vis_stage == 4U || vis_stage == 6U) {
        const EgBootW11UserData11C *user_data = node->user_data;

        if (user_data != NULL) {
            f32 scale = user_data->scale_10;

            color_vec.x = node->color_override_qword_100.x * scale;
            color_vec.y = node->color_override_qword_100.y * scale;
            color_vec.z = node->color_override_qword_100.z * scale;
            color_vec.w = node->color_override_qword_100.w;
        } else {
            color_vec = node->color_override_qword_100;
        }
        init_addr_a = (u32)(uintptr_t)node->matrix_120;
        init_addr_b = init_addr_a + 0x40U;
    } else {
        color_vec = node->color_override_qword_100;
        init_addr_a = (u32)(uintptr_t)g_egboot_vif_init_block_a;
        init_addr_b = (u32)(uintptr_t)g_egboot_vif_init_block_b;
    }

    out_pkt[0].words[0] = 0x10000002U;
    out_pkt[0].words[1] = 0U;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0U;
    out_pkt[1].words[1] = 0U;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0x6C01007DU;

    egboot_w11_copy_vec4_to_qword(&out_pkt[2], &color_vec);
    out_pkt += 3;

    egboot_w11_copy_qwords(out_pkt, g_egboot_w11_vif_tmpl_0ea0, 3U);
    out_pkt += 3;

    out_pkt[0].words[0] = 0x10000001U;
    out_pkt[0].words[1] = 0U;
    out_pkt[0].words[2] = 0U;
    out_pkt[0].words[3] = 0U;

    out_pkt[1].words[0] = 0U;
    out_pkt[1].words[1] = 0U;
    out_pkt[1].words[2] = 0U;
    out_pkt[1].words[3] = 0x6C030008U;

    out_pkt[2].words[0] = 0x30000003U;
    out_pkt[2].words[1] = init_addr_a;
    out_pkt[2].words[2] = 0U;
    out_pkt[2].words[3] = 0U;

    out_pkt[3].words[0] = 0x10000001U;
    out_pkt[3].words[1] = 0U;
    out_pkt[3].words[2] = 0U;
    out_pkt[3].words[3] = 0U;

    out_pkt[4].words[0] = 0U;
    out_pkt[4].words[1] = 0U;
    out_pkt[4].words[2] = 0U;
    out_pkt[4].words[3] = 0x6C04000BU;

    out_pkt[5].words[0] = 0x30000004U;
    out_pkt[5].words[1] = init_addr_b;
    out_pkt[5].words[2] = 0U;
    out_pkt[5].words[3] = 0U;
    out_pkt += 6;

    g_egboot_w7_vif_tmpl_node_head[2].words[1] = (u32)(uintptr_t)(&node->mat_80[0]);
    egboot_w11_copy_qwords(out_pkt, g_egboot_w7_vif_tmpl_node_head, 3U);
    out_pkt += 3;

    out_pkt = egboot_w11_append_mesh_vif_packets(node, out_pkt);

    return egboot_w11_append_end_chain_tag(
        out_pkt,
        node->skel_meta->refs_10[0]->vif_addr,
        prev_head);
}

/* 0x0010A930 */
void EgBoot_DrawPauseFadeOverlay(void) {
    u32 buf_idx;
    s32 pass;
    s32 y_pos;

    if (g_eganim_script_paused == 0U || g_egboot_w11_pause_overlay_skip != 0U) {
        return;
    }

    GifDma_SendDefaultChain();
    buf_idx = g_egcore_gif_buffer_index;
    y_pos = 0x62;

    for (pass = 1; pass >= 0; pass--) {
        s32 timer = (s32)g_egboot_w11_fade_overlay_timer;
        s32 x_base;
        s32 alpha;
        EgBootW11Qword rgba;
        EgBootW11Qword *pkt_base;
        EgBootW11Qword *pkt;
        EgBootW11Qword *pkt_end;

        if (timer < 0x36) {
            s32 rem = 0x36 - timer;

            if (pass != 0) {
                x_base = (rem * 10) + 0x40;
            } else {
                x_base = 0x40 - (rem * 10);
            }
            alpha = 0x80 - ((rem << 7) / 0x36);
        } else if (timer < 0x90) {
            x_base = 0x40;
            alpha = 0x80;
        } else {
            s32 over = timer - 0x90;

            alpha = 0x80 - ((over << 7) / 0x36);
            x_base = 0x40;
        }

        if (pass != 0) {
            rgba.swords[0] = 0x20;
            rgba.swords[1] = 0x20;
            rgba.swords[2] = 0x20;
        } else {
            rgba.swords[0] = 0xFF;
            rgba.swords[1] = 0xFF;
            rgba.swords[2] = 0xFF;
        }
        rgba.swords[3] = alpha;

        pkt_base = egboot_w11_gif_buf(buf_idx);
        pkt = pkt_base;

        pkt[0].words[0] = 0x6U;
        pkt[0].words[1] = 0x10000000U;
        pkt[0].words[2] = 0x0EU;
        pkt[0].words[3] = 0x0U;

        pkt[1].dwords[0] = 0x00000000FFFFFFFFULL;
        pkt[1].dwords[1] = 0x3FULL;

        pkt[2].dwords[0] = 0x0000000131000000ULL | (g_egcore_display_env.dispfb2 & 0x1FFULL);
        pkt[2].dwords[1] = 0x4EULL;

        pkt[3].dwords[0] = 0x00033001ULL;
        pkt[3].dwords[1] = 0x47ULL;

        pkt[4].dwords[0] = 0x44ULL;
        pkt[4].dwords[1] = 0x42ULL;

        pkt[5].dwords[0] = 0x60ULL;
        pkt[5].dwords[1] = 0x14ULL;

        pkt[6].dwords[0] = 0x8007FC85A54222C0ULL;
        pkt[6].dwords[1] = 0x6ULL;

        pkt[7].words[0] = 0x00008002U;
        pkt[7].words[1] = 0x30AF4000U;
        pkt[7].words[2] = 0x513U;
        pkt[7].words[3] = 0x0U;

        pkt_end = EgBoot_AppendSpriteGifQuad(
            pkt + 8,
            g_egboot_w11_pause_uv_pair,
            &rgba,
            x_base + pass,
            y_pos,
            0x200,
            0x20);
        y_pos -= 2;

        GifDma_SendScratchpadChain(
            (u32)(uintptr_t)pkt_base,
            egboot_w11_qwc_diff(pkt_end, pkt_base));

        buf_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
        g_egcore_gif_buffer_index = buf_idx;
    }
}

/* 0x0010B520 */
void EgBoot_DrawOverlayRect(const EgBootW11OverlayCmd *cmd) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW11Qword *pkt_base = egboot_w11_gif_buf(buf_idx);
    EgBootW11Qword *pkt = pkt_base;
    u64 tex_reg;
    u64 tex0_val;

    pkt[0].words[0] = 0x5U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0x0EU;
    pkt[0].words[3] = 0x0U;

    pkt[1].dwords[0] = 0x0000000131000000ULL | (g_egcore_display_env.dispfb2 & 0x1FFULL);
    pkt[1].dwords[1] = 0x4EULL;

    pkt[2].dwords[0] = 0x00033001ULL;
    pkt[2].dwords[1] = 0x47ULL;

    pkt[3].dwords[0] = cmd->alpha_reg_08;
    pkt[3].dwords[1] = 0x42ULL;

    pkt[4].dwords[0] = 0x60ULL;
    pkt[4].dwords[1] = 0x14ULL;

    tex_reg = (g_egcore_display_env_flag != 0) ? g_egcore_display_env.tex_reg_1d0 : g_egcore_display_env.tex_reg_60;
    tex0_val = 0x0000000668000000ULL | ((tex_reg & 0x1FFULL) << 5) | (((tex_reg >> 16) & 0x3FULL) << 14);
    pkt[5].dwords[0] = tex0_val;
    pkt[5].dwords[1] = 0x6ULL;

    pkt[6].words[0] = 0x8002U;
    pkt[6].words[1] = 0x30AB4000U;
    pkt[6].words[2] = 0x513U;
    pkt[6].words[3] = 0x0U;

    pkt[7].words[0] = 0U;
    pkt[7].words[1] = 0U;
    pkt[7].words[2] = 0U;
    pkt[7].words[3] = 0U;

    egboot_w11_vftoi0_qword(&pkt[8], &cmd->rect_vec);

    pkt[9].words[0] = 0x6C00U;
    pkt[9].words[1] = 0x7900U;
    pkt[9].words[2] = 0U;
    pkt[9].words[3] = 0U;

    pkt[10].words[0] = 0x2800U;
    pkt[10].words[1] = 0x0E00U;
    pkt[10].words[2] = 0U;
    pkt[10].words[3] = 0U;

    egboot_w11_vftoi0_qword(&pkt[11], &cmd->rect_vec);

    pkt[12].words[0] = 0x9400U;
    pkt[12].words[1] = 0x8700U;
    pkt[12].words[2] = 0U;
    pkt[12].words[3] = 0U;

    GifDma_SendScratchpadChain(
        (u32)(uintptr_t)pkt_base,
        egboot_w11_qwc_diff(pkt + 13, pkt_base));

    buf_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    g_egcore_gif_buffer_index = buf_idx;

    pkt = egboot_w11_gif_buf(buf_idx);
    pkt[0].words[0] = 0x8001U;
    pkt[0].words[1] = 0x10000000U;
    pkt[0].words[2] = 0x0EU;
    pkt[0].words[3] = 0x0U;

    if (g_egcore_display_env_flag != 0) {
        pkt[1] = g_eganim_zbuf_restore_b;
    } else {
        pkt[1] = g_egcore_zbuf_base_page;
    }
}

static EgBootW11Qword *egboot_w11_flush_gif_buffer(EgBootW11Qword *pkt) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW11Qword *base_ptr = egboot_w11_gif_buf(buf_idx);

    GifDma_SendScratchpadChain(
        (u32)(uintptr_t)base_ptr,
        egboot_w11_qwc_diff(pkt, base_ptr));

    buf_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    g_egcore_gif_buffer_index = buf_idx;
    return egboot_w11_gif_buf(buf_idx);
}

static void egboot_w11_flush_gif_if_nonempty(EgBootW11Qword *pkt) {
    EgBootW11Qword *base_ptr = egboot_w11_gif_buf(g_egcore_gif_buffer_index);

    if (pkt != base_ptr) {
        GifDma_SendScratchpadChain(
            (u32)(uintptr_t)base_ptr,
            egboot_w11_qwc_diff(pkt, base_ptr));
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

static void egboot_w11_write_strip_header(
    EgBootW11Qword **pkt_io,
    EgBootW11Qword *gif_tag_buf,
    const EgBootW11Qword *prim_gif_tag,
    const EgBootW11StripHeader *strip,
    u8 flag_13f,
    u64 tex0_override) {
    EgBootW11Qword *pkt = *pkt_io;

    gif_tag_buf->words[0] = (u32)strip->vtx_count_02 | 0x8000U;
    pkt[0] = *prim_gif_tag;
    pkt += 1;

    if (flag_13f == 0U) {
        pkt[0].dwords[0] = strip->tex1_08;
        pkt[0].dwords[1] = 0x47ULL;
        gif_tag_buf->words[1] = ((u32)strip->prim_00 << 15) | 0x30004000U;
        pkt[1].dwords[0] = strip->tex0_10;
        pkt[1].dwords[1] = 0x42ULL;
    } else {
        pkt[0].dwords[0] = 0x00073001ULL;
        pkt[0].dwords[1] = 0x47ULL;
        gif_tag_buf->words[1] = (((u32)strip->prim_00 | 0x40U) << 15) | 0x30004000U;
        pkt[1].dwords[0] = tex0_override;
        pkt[1].dwords[1] = 0x42ULL;
    }

    pkt[2].dwords[0] = strip->clamp_28;
    pkt[2].dwords[1] = 0x14ULL;
    pkt[3].dwords[0] = strip->tex0_18;
    pkt[3].dwords[1] = 0x6ULL;
    pkt += 4;

    pkt[0] = *gif_tag_buf;
    *pkt_io = pkt + 1;
}

/* 0x0010C4B0 */
void EgBoot_SubmitEntityGifLitUnprojected(
    const EgBootW11SceneNode *entity,
    EgBootW11Qword *gif_tag_buf,
    const EgBootW11Qword *prim_gif_tag,
    const EgBootW11MeshDesc *mesh_desc,
    const EgBootW11Qword *vtx_positions,
    const EgBootW11Vec4 *vtx_colors) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->color_override_qword_100.w) << 32) | 0x68ULL;
    u32 cull_enabled = g_egboot_w9_cull_mode_table[entity->vis_stage];
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW11StripHeader *strip = mesh_desc->strips_34;
    EgBootW11Qword *pkt = egboot_w11_gif_buf(g_egcore_gif_buffer_index);

    while (remaining_strips > 0) {
        const EgBootW11StripVertex *vtx = egboot_w11_strip_vertices(strip);
        u32 vtx_count = strip->vtx_count_02;
        const EgBootW11StripVertex *vtx_end = vtx + vtx_count;
        u32 adc_history = 0U;
        const EgBootW11StripHeader *next_strip;

        remaining_strips -= 1;

        if (cull_enabled != 0U) {
            const EgBootW11StripVertex *scan = vtx;
            u32 culled_count = 0U;

            do {
                if ((vtx_positions[scan->pos_idx_0c].words[3] & 0x8000U) != 0U) {
                    culled_count += 1U;
                }
                scan += 1;
            } while (scan != vtx_end);

            if (culled_count == vtx_count) {
                strip = egboot_w11_next_strip(vtx_end);
                continue;
            }
        }

        egboot_w11_write_strip_header(&pkt, gif_tag_buf, prim_gif_tag, strip, flag_13f, tex0_override);

        do {
            u32 xyzf2_w;

            egboot_w11_copy_vertex_stq(&pkt[0], vtx);
            pkt[1] = egboot_w11_vu0_pack_lit_rgbaq(vtx_colors[vtx->color_idx_0e], vtx->color_10);
            pkt[2] = vtx_positions[vtx->pos_idx_0c];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((xyzf2_w & 0x8000U) >> 15);
            if (adc_history != 0U) {
                pkt[2].words[3] = xyzf2_w | 0x8000U;
            }

            pkt += 3;
            vtx += 1;
        } while (vtx != vtx_end);

        next_strip = egboot_w11_next_strip(vtx_end);
        strip = next_strip;

        if (cull_enabled != 0U) {
            pkt = egboot_w11_flush_gif_buffer(pkt);
        } else {
            EgBootW11Qword *base_ptr = egboot_w11_gif_buf(g_egcore_gif_buffer_index);
            s32 needed_qwc = ((s32)next_strip->vtx_count_02 * 3) + 6;

            if (needed_qwc >= egboot_w11_remaining_qwc(base_ptr, pkt)) {
                pkt = egboot_w11_flush_gif_buffer(pkt);
            }
        }
    }

    egboot_w11_flush_gif_if_nonempty(pkt);
}

/* 0x0010C7E0 */
void EgBoot_SubmitEntityGifTexturedProj(
    const EgBootW11SceneNode *entity,
    EgBootW11Qword *gif_tag_buf,
    const EgBootW11Qword *prim_gif_tag,
    const EgBootW11MeshDesc *mesh_desc,
    const EgBootW11Qword *vtx_positions,
    const EgBootW11Qword *vtx_colors,
    const EgBootW11Vec4 *vtx_proj) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->color_override_qword_100.w) << 32) | 0x68ULL;
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW11StripHeader *strip = mesh_desc->strips_34;
    EgBootW11Qword *pkt = egboot_w11_gif_buf(g_egcore_gif_buffer_index);

    while (remaining_strips > 0) {
        const EgBootW11StripVertex *vtx = egboot_w11_strip_vertices(strip);
        const EgBootW11StripVertex *vtx_end = vtx + strip->vtx_count_02;
        u32 adc_history = 0U;
        const EgBootW11StripHeader *next_strip;
        EgBootW11Qword *base_ptr;
        s32 needed_qwc;

        remaining_strips -= 1;
        egboot_w11_write_strip_header(&pkt, gif_tag_buf, prim_gif_tag, strip, flag_13f, tex0_override);

        do {
            EgBootW11Vec4 proj = vtx_proj[vtx->pos_idx_0c];
            u32 xyzf2_w;

            pkt[0] = egboot_w11_vu0_pack_stq(vtx->u_00, vtx->v_04, proj.z);
            pkt[1] = vtx_colors[vtx->color_idx_0e];
            pkt[2] = vtx_positions[vtx->pos_idx_0c];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((xyzf2_w & 0x8000U) >> 15);
            if (adc_history != 0U) {
                pkt[2].words[3] = xyzf2_w | 0x8000U;
            }

            pkt += 3;
            vtx += 1;
        } while (vtx != vtx_end);

        next_strip = egboot_w11_next_strip(vtx_end);
        strip = next_strip;

        base_ptr = egboot_w11_gif_buf(g_egcore_gif_buffer_index);
        needed_qwc = ((s32)next_strip->vtx_count_02 * 3) + 6;
        if (needed_qwc >= egboot_w11_remaining_qwc(base_ptr, pkt)) {
            pkt = egboot_w11_flush_gif_buffer(pkt);
        }
    }

    egboot_w11_flush_gif_if_nonempty(pkt);
}
