#include "stage/load_scene_data.h"

static void egstage_w9_assign_entity_callbacks(EgStageW9EntityNode1B0 *node, s32 has_fog, s32 allow_alt_lit) {
    s32 use_alt = (allow_alt_lit != 0) && ((node->meta_110->flags_04 & 4U) != 0U);
    if (has_fog == 0) {
        if (use_alt != 0) {
            node->cb_124 = (node->proj_variant_147 != 0U) ? EgBoot_ProjectWaterReflectVerts : EgBoot_TransformProjectVertsSkyHorizon;
            node->cb_130 = EgBoot_SubmitEntityGifLitUnprojected;
        } else {
            node->cb_124 = (node->proj_variant_147 != 0U) ? EgBoot_TransformProjectVertsWave : EgBoot_TransformProjectVerts;
            node->cb_130 = EgBoot_SubmitEntityGifTexturedLit;
        }
    } else {
        if (use_alt != 0) {
            node->cb_124 = (node->proj_variant_147 != 0U) ? EgCore_TransformProjectVertsSkyHorizonFog : EgCore_TransformProjectVertsFogSkyHorizon;
            node->cb_130 = EgBoot_SubmitEntityGifLitUnprojected;
        } else {
            node->cb_124 = (node->proj_variant_147 != 0U) ? EgCore_TransformProjectVertsFogWave : EgBoot_TransformProjectVertsFog;
            node->cb_130 = EgBoot_SubmitEntityGifTexturedLit;
        }
    }
    node->cb_128 = NULL;
    node->cb_12c = EgBoot_LightVertsFloat;
}

static void egstage_w9_load_texture_sections(
    s32 *slot_tags,
    u32 *tex_list_a,
    u32 *tex_list_b,
    u32 *tex_list_c,
    u32 *tex_offset_a_out,
    u32 *tex_offset_b_out) {
    u32 *pool_ptr = egstage_w9_u32_ptr_from_addr(Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U));
    u32 count = pool_ptr[0];
    u32 tex_offset_a = 0U;
    u32 tex_offset_b = 0U;
    s32 idx_a = 0;
    s32 idx_b = 0;
    s32 i;

    pool_ptr += 4;
    for (i = 0; i < (s32)count; i++) {
        u32 kind = pool_ptr[0];
        u32 vram_sbp = pool_ptr[1];
        u32 tex_count = pool_ptr[2];
        u32 slot_idx = pool_ptr[3];

        if ((kind >= 1U) && (kind <= 5U)) {
            switch (kind - 1U) {
                case 0U:
                case 1U:
                    pool_ptr += 4;
                    pool_ptr = (u32 *)EgField_AdvancePacketChainA(pool_ptr + 4, pool_ptr[0]);
                    break;
                case 2U: {
                    u32 cur_off = tex_offset_a;
                    void *pkt;
                    u32 aligned;
                    s32 dl_bytes;

                    pool_ptr += 4;
                    tex_offset_a = cur_off + tex_count;
                    pkt = EgField_OffsetTexPacketChain(pool_ptr + 4, 0U, cur_off << 2, pool_ptr[0]);
                    pool_ptr = (u32 *)EgField_AdvancePacketChainA(pkt, pool_ptr[0]);
                    aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
                    tex_list_a[idx_a] = aligned;
                    g_egcore_draw_slice_cursor = aligned;
                    idx_a += 1;
                    dl_bytes = EgBoot_DownloadGsTexture(
                        egstage_w9_ptr_from_addr(aligned),
                        0x1E40,
                        0,
                        0,
                        (s32)(vram_sbp << 6),
                        0x20,
                        0);
                    g_egcore_draw_slice_cursor += (u32)dl_bytes;
                    break;
                }
                case 3U: {
                    u32 cur_off = tex_offset_b;
                    void *pkt;
                    u32 aligned;
                    s32 dl_bytes;

                    pool_ptr += 4;
                    tex_offset_b = cur_off + tex_count;
                    pkt = EgField_OffsetTexPacketChain(pool_ptr + 4, 0U, cur_off << 2, pool_ptr[0]);
                    pool_ptr = (u32 *)EgField_AdvancePacketChainA(pkt, pool_ptr[0]);
                    aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
                    tex_list_b[idx_b] = aligned;
                    g_egcore_draw_slice_cursor = aligned;
                    idx_b += 1;
                    dl_bytes = EgBoot_DownloadGsTexture(
                        egstage_w9_ptr_from_addr(aligned),
                        0x1E40,
                        0,
                        0,
                        (s32)(vram_sbp << 6),
                        0x20,
                        0);
                    g_egcore_draw_slice_cursor += (u32)dl_bytes;
                    break;
                }
                case 4U: {
                    s32 tag = EgScript_AllocSlotTag(1);
                    void *pkt;
                    u32 aligned;
                    s32 dl_bytes;

                    pool_ptr += 4;
                    pkt = EgField_OffsetTexPacketChain(
                        pool_ptr + 4,
                        0U,
                        (u32)((tag << 2) - 0x20),
                        pool_ptr[0]);
                    pool_ptr = (u32 *)EgField_AdvancePacketChainA(pkt, pool_ptr[0]);
                    slot_tags[slot_idx] = tag;
                    aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
                    tex_list_c[slot_idx] = aligned;
                    g_egcore_draw_slice_cursor = aligned;
                    dl_bytes = EgBoot_DownloadGsTexture(
                        egstage_w9_ptr_from_addr(aligned),
                        0x1E40,
                        0,
                        0,
                        (s32)(vram_sbp << 6),
                        0x20,
                        0);
                    g_egcore_draw_slice_cursor += (u32)dl_bytes;
                    break;
                }
                default:
                    break;
            }
        }
    }

    *tex_offset_a_out = tex_offset_a;
    *tex_offset_b_out = tex_offset_b;
}

static void egstage_w9_setup_party_rigs(s32 stage_id) {
    static const EgStageW9Vec4 identity_scale = {1.0f, 1.0f, 1.0f, 1.0f};
    static const EgStageW9Vec4 zero_vec = {0.0f, 0.0f, 0.0f, 1.0f};
    s32 side;

    for (side = 0; side < 2; side++) {
        u32 *cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
        s32 active_side;

        if (cur[0] == 0U) {
            g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4);
            continue;
        }

        active_side = (s32)(g_egcore_party_status.flags_00 & 1U);
        if (side == active_side) {
            g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4);
            EgCore_InitDrawSlot(&g_egstage_w9_party_rig_a, 6, stage_id, 0xA);
            EgCore_InitEntitySlot(
                egstage_w9_party_work_u8(g_egstage_w9_party_work_a),
                &g_egstage_w9_party_rig_a,
                6,
                &zero_vec,
                &zero_vec,
                &identity_scale);
            active_side = (s32)(g_egcore_party_status.flags_00 & 1U);
            if (active_side == 0) {
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_a, 0x13);
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_a, 0x0B);
            } else if (active_side == 1) {
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_a, 0x19);
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_a, 0x13);
            }
            cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
            if (cur[0] != 0U) {
                g_egstage_w9_party_rig_a.extra_ptr_28 = cur + 4;
                EgMenu_InitActionTimeline(g_egstage_w9_party_probe_a, egstage_w9_addr_from_ptr(cur + 4));
                cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
            } else {
                g_egstage_w9_party_rig_a.extra_ptr_28 = NULL;
            }
            g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4 + cur[0]);
            EgMenu_RebuildPlayer0FullEquipSlots();
        } else {
            g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4);
            EgCore_InitDrawSlot(&g_egstage_w9_party_rig_b, 6, stage_id, 0xA);
            EgCore_InitEntitySlot(
                egstage_w9_party_work_u8(g_egstage_w9_party_work_b),
                &g_egstage_w9_party_rig_b,
                6,
                &zero_vec,
                &zero_vec,
                &identity_scale);
            active_side = ((g_egcore_party_status.flags_00 & 1U) == 0U) ? 1 : 0;
            if (active_side == 0) {
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_b, 0x13);
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_b, 0x0B);
            } else if (active_side == 1) {
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_b, 0x19);
                EgField_AllocTrackLink(&g_egstage_w9_party_rig_b, 0x13);
            }
            cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
            if (cur[0] != 0U) {
                g_egstage_w9_party_rig_b.extra_ptr_28 = cur + 4;
                EgMenu_InitActionTimeline(g_egstage_w9_party_probe_b, egstage_w9_addr_from_ptr(cur + 4));
                cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
            } else {
                g_egstage_w9_party_rig_b.extra_ptr_28 = NULL;
            }
            g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4 + cur[0]);
            EgMenu_RebuildPlayer0FullEquipSlots();
        }
    }
}

static void egstage_w9_load_entity_templates(
    s32 *slot_tags,
    const u32 *tex_list_a,
    const u32 *tex_list_b,
    const u32 *tex_list_c,
    u32 *tex_offset_a,
    u32 *tex_offset_b) {
    u32 *hdr = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
    u32 tmpl_count = hdr[4];
    u32 rig_a_cnt = hdr[5];
    u32 rig_b_cnt = hdr[6];
    u32 cnt_a = 0U;
    u32 cnt_b = 0U;
    s32 idx_a = 0;
    s32 idx_b = 0;
    u32 i;

    g_egstage_w9_rig_b_count = (s32)rig_b_cnt;
    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(hdr + 12);
    g_egstage_w9_rig_a_count = (s32)rig_a_cnt;
    g_egstage_w9_rig_a_list = egstage_w9_rig_slot_ptr(g_egcore_draw_slice_cursor);
    g_egcore_draw_slice_cursor += rig_a_cnt << 6;
    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egstage_w9_rig_a_list)), rig_a_cnt << 4);

    g_egstage_w9_rig_b_list = egstage_w9_rig_slot_ptr(g_egcore_draw_slice_cursor);
    g_egcore_draw_slice_cursor += rig_b_cnt << 6;
    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egstage_w9_rig_b_list)), rig_b_cnt << 4);

    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egactor_spawn_templates)), 0x80U);

    for (i = 0U; i < tmpl_count; i++) {
        u32 *entry = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
        u32 kind = entry[0];

        if ((kind >= 1U) && (kind <= 5U)) {
            switch (kind - 1U) {
                case 0U: {
                    u32 item_id = entry[1];
                    EgStageW9RigSlot *slot = &g_egstage_w9_rig_a_list[cnt_a];

                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(entry + 4);
                    EgCore_InitDrawSlot(slot, 1, (s32)item_id, (s32)cnt_a);
                    cnt_a += 1U;
                    slot->tex_ptr_24 = egstage_w9_ptr_from_addr(g_egcore_draw_pool_cursor);
                    g_egcore_draw_pool_cursor += 0x20U;
                    break;
                }
                case 1U: {
                    u32 item_id = entry[1];
                    EgStageW9RigSlot *slot = &g_egstage_w9_rig_b_list[cnt_b];
                    u32 *cur;
                    u32 *next;

                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(entry + 4);
                    EgCore_InitDrawSlot(slot, 2, (s32)item_id, (s32)cnt_b);
                    cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
                    slot->tex_ptr_24 = cur;
                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur) + 0xC0U;
                    slot->extra_ptr_28 = (cur[0x30] != 0U) ? (void *)(cur + 0x34) : NULL;
                    cnt_b += 1U;
                    next = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(next + 4 + next[0]);
                    break;
                }
                case 2U: {
                    u32 item_id = entry[1];
                    EgStageW9RigSlot *slot = &g_egactor_spawn_templates[idx_a];
                    EgStageW9TemplateMeta *meta;
                    u32 *cur;

                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(entry + 4);
                    EgCore_InitDrawSlot(slot, 3, (s32)item_id, idx_a);
                    EgCore_ScrollModelUvCoords(slot, 0, (s32)(*tex_offset_a << 2));
                    slot->anim_ptr_30 = egstage_w9_ptr_from_addr(tex_list_a[idx_a]);
                    if ((item_id == 0x3CU) || (item_id == 0x4DU)) {
                        EgField_AllocTrackLink(slot, 0x19);
                        EgField_AllocTrackLink(slot, 0x13);
                    }
                    meta = g_eganim_slot_list[item_id];
                    slot->tex_ptr_24 = meta;
                    cur = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
                    slot->extra_ptr_28 = (cur[0] != 0U) ? (void *)(cur + 4) : NULL;
                    idx_a += 1;
                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(cur + 4 + cur[0]);
                    *tex_offset_a += (u32)meta->tex_count_132;
                    break;
                }
                case 3U: {
                    u32 item_id = entry[1];
                    EgStageW9RigSlot *slot = &g_egai_w6_entity_tmpl_hi[idx_b];
                    EgStageW9InvItem *inv_item;

                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(entry + 4);
                    EgCore_InitDrawSlot(slot, 4, (s32)item_id, idx_b);
                    EgCore_ScrollModelUvCoords(slot, 0, (s32)(*tex_offset_b << 2));
                    slot->anim_ptr_30 = egstage_w9_ptr_from_addr(tex_list_b[idx_b]);
                    inv_item = egstage_w9_lookup_inv_block((s32)item_id);
                    slot->tex_ptr_24 = inv_item;
                    idx_b += 1;
                    *tex_offset_b += (u32)inv_item->tex_count_19;
                    break;
                }
                case 4U: {
                    u32 slot_idx = entry[1];
                    s32 tag = slot_tags[slot_idx];
                    EgStageW9RigSlot *slot;

                    g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(entry + 4);
                    if (tag == -1) {
                        tag = EgScript_AllocSlotTag(1);
                    }
                    slot = &g_egscript_render_slot_pool[tag];
                    EgCore_InitDrawSlot(slot, 5, (s32)slot_idx, tag);
                    EgCore_ScrollModelUvCoords(slot, 0, (tag << 2) - 0x20);
                    g_egactor_lookup_table_a[slot_idx] = (u8)tag;
                    slot->anim_ptr_30 = egstage_w9_ptr_from_addr(tex_list_c[slot_idx]);
                    slot->tex_ptr_24 = egstage_w9_ptr_from_addr(g_egcore_draw_pool_cursor);
                    g_egcore_draw_pool_cursor += 0x10U;
                    break;
                }
                default:
                    break;
            }
        }
    }
}

static void egstage_w9_spawn_entities_a(const u8 *stage_hdr, s32 has_fog) {
    static const EgStageW9Vec4 scale_one = {1.0f, 1.0f, 1.0f, 1.0f};
    const u8 *rec_base = stage_hdr + 0x10U;
    u16 count_a = egstage_w9_read_u16_at(stage_hdr, 0U);
    u32 aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
    EgStageW9Vec4 pos;
    EgStageW9Vec4 rot;
    s32 i;

    g_egboot_entity_a_list = egstage_w9_node220_ptr(aligned);
    g_egboot_entity_a_count = (s32)count_a;
    g_egcore_draw_slice_cursor = aligned + ((u32)count_a * 0x220U);
    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(aligned), (u32)count_a * 0x88U);

    pos.w = 1.0f;
    rot.x = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        const EgStageW9StageRecordA *rec = egstage_w9_record_a(rec_base, i);
        EgStageW9EntityNode220 *node = &g_egboot_entity_a_list[i];
        s32 rig_idx = 0;
        s32 k;

        if ((g_egstage_w9_rig_a_count > 0) && (g_egstage_w9_rig_a_list[0].id_02 != (s16)rec->rig_id_12)) {
            for (k = 1; k < g_egstage_w9_rig_a_count; k++) {
                if (g_egstage_w9_rig_a_list[k].id_02 == (s16)rec->rig_id_12) {
                    rig_idx = k;
                    break;
                }
            }
        }

        pos.x = rec->x;
        pos.y = rec->y;
        pos.z = rec->z;
        rot.y = EgUtil_WrapAngle((f32)rec->angle_11 * 1.57079637f);

        EgCore_InitEntitySlot(node, &g_egstage_w9_rig_a_list[rig_idx], 1, &pos, &rot, &scale_one);
        node->base.id_13c = (s16)i;
        node->base.param_148 = rec->param_0c;
        node->base.proj_variant_147 = node->base.meta_110->flags_24->proj_variant_alt_01;
        egstage_w9_assign_entity_callbacks(&node->base, has_fog, 1);
        node->base.dirty_state_145 = 2U;
        node->b21b = rec->b14;
        node->b21c = rec->b15;
    }
}

static const u8 *egstage_w9_spawn_entities_b(const u8 *stage_hdr, const u8 *rec_base, s32 has_fog) {
    static const EgStageW9Vec4 scale_one = {1.0f, 1.0f, 1.0f, 1.0f};
    u16 count_b = egstage_w9_read_u16_at(stage_hdr, 2U);
    u32 aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
    EgStageW9Vec4 pos;
    EgStageW9Vec4 rot;
    s32 i;

    g_egboot_entity_b_list = egstage_w9_node200_ptr(aligned);
    g_egboot_entity_b_count = (s32)count_b;
    g_egcore_draw_slice_cursor = aligned + ((u32)count_b << 9);
    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(aligned), (u32)count_b << 7);

    pos.w = 1.0f;
    rot.x = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        const EgStageW9StageRecordB *rec = egstage_w9_record_b(rec_base, i);
        EgStageW9EntityNode200 *node = &g_egboot_entity_b_list[i];
        EgStageW9ModelMeta *meta;
        s32 rig_idx = 0;
        s32 k;
        size_t name_len;

        if ((g_egstage_w9_rig_b_count > 0) && (g_egstage_w9_rig_b_list[0].id_02 != (s16)rec->rig_id_02)) {
            for (k = 1; k < g_egstage_w9_rig_b_count; k++) {
                if (g_egstage_w9_rig_b_list[k].id_02 == (s16)rec->rig_id_02) {
                    rig_idx = k;
                    break;
                }
            }
        }

        pos.x = rec->x;
        pos.y = rec->y;
        pos.z = rec->z;
        rot.y = EgUtil_WrapAngle(rec->rot_y);

        EgCore_InitEntitySlot(node, &g_egstage_w9_rig_b_list[rig_idx], 2, &pos, &rot, &scale_one);
        meta = node->base.meta_110;
        node->base.id_13c = (s16)i;
        node->base.param_148 = rec->param_14;
        node->base.proj_variant_147 = meta->flags_24->proj_variant_base_06;
        egstage_w9_assign_entity_callbacks(&node->base, has_fog, 0);

        node->b1e0 = rec->b18;
        node->b1e1 = rec->b19;
        node->b1e9 = rec->b1a;
        node->b1ea = rec->b1b;
        node->u16_1e4 = rec->u16_1c;
        node->b1e6 = rec->b20;
        node->b1e7 = rec->b1e;
        node->b1e8 = rec->b1f;
        node->b1ec = rec->b23;
        node->b1ed = rec->b01;

        node->base.scale.w = 1.0f;
        if (rec->f24 == 0.0f) {
            node->base.scale.x = 1.0f;
            node->base.scale.z = 1.0f;
        } else {
            node->base.scale.x = rec->f24;
            node->base.scale.z = rec->f24;
        }
        node->base.scale.y = (rec->f28 == 0.0f) ? 1.0f : rec->f28;

        node->flags_1f0[6] = rec->b1a;
        egstage_w9_set_node200_flags(node, rec->b21, rec->b22, meta->flags_24->flags_20);

        if ((meta->flags_24->random_anim_mode_00 == 2U) && ((meta->has_anim_state_01 & 1U) != 0U)) {
            s32 r = rand();
            f32 scale_rand = (f32)(node->base.anim_118->duration_08 - 1U) * 4.656612873077393e-10f;
            EgField_StepEntityAnimRepeat(node, (s32)((f32)r * scale_rand), 1);
        }

        name_len = strlen(egstage_w9_cstr(rec->str_2c));
        if (name_len != 0U) {
            u32 dst_addr = g_egcore_draw_slice_cursor;
            node->flags_1f0[6] = 0xFFU;
            Memory_CopyBytes(egstage_w9_u8_ptr_from_addr(dst_addr), rec->str_2c, (u32)name_len);
            node->str_1fc = egstage_w9_u8_ptr_from_addr(dst_addr);
            dst_addr += (u32)name_len;
            egstage_w9_u8_ptr_from_addr(dst_addr)[0] = 0U;
            g_egcore_draw_slice_cursor = Memory_AlignUp(dst_addr + 1U, 0x10U);
        }

        EgMenu_InitActionTimeline(node->probe_1d0, node->base.meta_110->probe_28);
        node->base.dirty_state_145 = 2U;
    }

    return rec_base + ((u32)g_egboot_entity_b_count * 0x40U);
}

static const u8 *egstage_w9_spawn_static_nodes_220(const u8 *stage_hdr, const u8 *rec_base) {
    static const EgStageW9Vec4 scale_one = {1.0f, 1.0f, 1.0f, 1.0f};
    u16 count_c = egstage_w9_read_u16_at(stage_hdr, 4U);
    u32 saved_slice_cursor = g_egcore_draw_slice_cursor;
    EgStageW9Vec4 pos;
    EgStageW9Vec4 rot;
    s32 i;

    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egboot_static_nodes_220)), 0x1100U);

    pos.w = 1.0f;
    rot.x = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;

    for (i = 0; i < (s32)count_c; i++) {
        const EgStageW9StageRecordC *rec = egstage_w9_record_c(rec_base, i);
        s32 tmpl_idx = 0;
        s32 k;
        EgStageW9TemplateMeta *meta;

        if (g_egactor_spawn_templates[0].id_02 != (s16)rec->rig_id_02) {
            tmpl_idx = 8;
            for (k = 1; k < (s32)EGSTAGE_W9_SPAWN_TMPL_A_COUNT; k++) {
                if (g_egactor_spawn_templates[k].id_02 == (s16)rec->rig_id_02) {
                    tmpl_idx = k;
                    break;
                }
            }
        }

        meta = egstage_w9_tmpl_meta_ptr(g_egactor_spawn_templates[tmpl_idx].tex_ptr_24);
        if ((meta->b134 == 0U) && ((s8)rec->b21 == 0)) {
            EgStageW9SpawnOffsetEntry *off_entry = &g_egactor_spawn_offsets[tmpl_idx];
            off_entry->b00 = rec->b18;
            off_entry->b01 = rec->b19;
            off_entry->u16_04 = rec->u16_1c;
            off_entry->b06 = rec->b20;
            off_entry->b07 = rec->b1e;
            off_entry->b08 = rec->b1f;
            off_entry->b02 = rec->b1a;
            off_entry->b03 = rec->b1b;
        } else {
            EgStageW9EntityNode220 *node = &g_egboot_static_nodes_220[i];

            pos.x = rec->x;
            pos.y = rec->y;
            pos.z = rec->z;
            rot.y = EgUtil_WrapAngle(rec->rot_y);
            g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[i];

            EgCore_InitEntitySlot(node, &g_egactor_spawn_templates[tmpl_idx], 3, &pos, &rot, &scale_one);
            node->base.prev_pos = node->base.pos;
            node->base.id_13c = (s16)i;
            node->base.param_148 = rec->param_14;
            node->u16_200 = (rec->u16_26 != 0U) ? rec->u16_26 : meta->u16_02;

            node->f208 = (rec->f28 == 0.0f) ? meta->f08 : (meta->f08 * rec->f28);
            node->base.scale.x = (rec->f28 == 0.0f) ? meta->f10 : (meta->f10 * rec->f28);
            node->base.scale.z = (rec->f28 == 0.0f) ? meta->f10 : (meta->f10 * rec->f28);

            node->f204 = (rec->f2c == 0.0f) ? meta->f04 : (meta->f04 * rec->f2c);
            node->f20c = (rec->f2c == 0.0f) ? meta->f0c : (meta->f0c * rec->f2c);
            node->base.scale.y = (rec->f2c == 0.0f) ? meta->f10 : (meta->f10 * rec->f2c);

            node->b212 = rec->b21;
            node->b1f0 = rec->b18;
            node->b1f1 = rec->b19;
            node->u16_1f4 = rec->u16_1c;
            node->b1f6 = rec->b20;
            node->b1f7 = rec->b1e;
            node->b1f8 = rec->b1f;
            node->b1f2 = rec->b1a;
            node->b1f3 = rec->b1b;
            EgEquip_InitActorByPattern(node);
        }
    }

    g_egcore_draw_slice_cursor = saved_slice_cursor;
    EgField_BuildActorSpatialGrid();
    return rec_base + ((u32)count_c * 0x50U);
}

static void egstage_w9_spawn_static_nodes_1b0(s32 stage_id, const u8 *stage_hdr, const u8 *rec_base) {
    static const EgStageW9Vec4 scale_one = {1.0f, 1.0f, 1.0f, 1.0f};
    u16 count_d = egstage_w9_read_u16_at(stage_hdr, 6U);
    EgStageW9Vec4 pos;
    EgStageW9Vec4 rot;
    s32 i;

    Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egboot_static_nodes_1b0)), 0xD80U);

    pos.w = 1.0f;
    rot.x = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;

    for (i = 0; i < (s32)count_d; i++) {
        const EgStageW9StageRecordD *rec = egstage_w9_record_d(rec_base, i);
        EgStageW9EntityNode1B0 *node = &g_egboot_static_nodes_1b0[i];
        s32 tmpl_idx = 0;
        s32 k;

        if (rec->b1c != 0U) {
            continue;
        }

        if (g_egai_w6_entity_tmpl_hi[0].id_02 != (s16)rec->rig_id_02) {
            for (k = 1; k < (s32)EGSTAGE_W9_SPAWN_TMPL_B_COUNT; k++) {
                if (g_egai_w6_entity_tmpl_hi[k].id_02 == (s16)rec->rig_id_02) {
                    tmpl_idx = k;
                    break;
                }
            }
        }

        pos.x = rec->x;
        pos.y = rec->y;
        pos.z = rec->z;
        rot.y = EgUtil_WrapAngle(rec->rot_y);

        EgCore_InitEntitySlot(node, &g_egai_w6_entity_tmpl_hi[tmpl_idx], 4, &pos, &rot, &scale_one);
        node->id_13c = (s16)i;
        node->param_148 = rec->param_14;
        node->scene_flag_150 = rec->b18;
        node->sfx_id_157 = rec->b19;
        node->reward_flag_158 = rec->b1a;
        if (FlagTable_GetBit(stage_id, (s32)rec->b1a) != 0) {
            node->dead_flag_143 = 1U;
        }
        node->dirty_state_145 = 2U;
        EgAi_InitEquipItemInstance(node);
    }
}

void EgStage_LoadStageSceneData(s32 stage_id) {
    s32 slot_tags[128];
    u32 tex_list_a[8];
    u32 tex_list_b[16];
    u32 tex_list_c[128];
    u32 tex_offset_a = 0U;
    u32 tex_offset_b = 0U;
    u32 spu_addr = EGSTAGE_W9_SPU_BASE_ADDR;
    u32 size_2;
    u32 *hdr;
    const u8 *scratch;
    const u8 *stage_hdr;
    const u8 *rec_cur;
    s32 has_fog;
    s32 i;

    g_egcore_draw_pool_cursor = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
    g_egcore_draw_slice_cursor = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
    for (i = 0; i < 128; i++) {
        slot_tags[i] = -1;
        tex_list_c[i] = 0U;
    }

    do {
        u32 aligned_pool = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
        u32 off_a = egstage_w9_read_stage_tbl_u32(stage_id, 0x08U);
        u32 size_a = egstage_w9_read_stage_tbl_u32(stage_id, 0x0CU);
        u32 off_b;
        u32 size_b;
        u32 *snd_hdr;

        EgUtil_StartCdRead(5, aligned_pool, off_a, size_a);
        EgScript_WaitUntilReady(0);
        egstage_w9_load_texture_sections(slot_tags, tex_list_a, tex_list_b, tex_list_c, &tex_offset_a, &tex_offset_b);

        g_eganim_w8_state_flag_a = tex_offset_a;
        g_eganim_w8_state_flag_b = tex_offset_b;
        aligned_pool = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
        g_egcore_draw_pool_cursor = aligned_pool;
        off_b = egstage_w9_read_stage_tbl_u32(stage_id, 0x10U);
        size_b = egstage_w9_read_stage_tbl_u32(stage_id, 0x14U);
        EgUtil_StartCdRead(5, aligned_pool, off_b, size_b);
        EgScript_WaitUntilReady(0);

        hdr = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
        g_egrender_script_table = NULL;
        g_egcore_hud_tex_cfg = hdr + 4;
        hdr += 4U + hdr[0];
        g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(hdr);
        g_egrender_script_count = hdr[0];
        if (hdr[0] != 0U) {
            g_egrender_script_table = hdr + 4;
        }
        g_egcore_draw_pool_cursor = egstage_w9_addr_from_ptr(hdr + 4U + hdr[0]);

        Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(&g_egstage_w9_party_rig_a)), 0x10U);
        Memory_ZeroWords(g_egstage_w9_party_work_a, 0x54U);
        Memory_ZeroWords(egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(&g_egstage_w9_party_rig_b)), 0x10U);
        Memory_ZeroWords(g_egstage_w9_party_work_b, 0x54U);

        egstage_w9_setup_party_rigs(stage_id);

        g_egcore_draw_slice_cursor = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
        tex_offset_a = 0U;
        tex_offset_b = 0U;

        hdr = egstage_w9_u32_ptr_from_addr(g_egcore_draw_pool_cursor);
        Memory_CopyWords(egstage_w9_u32_ptr(g_egboot_scratch_bank_ptr_0), hdr + 4U + hdr[0], hdr[1]);
        egstage_w9_load_entity_templates(slot_tags, tex_list_a, tex_list_b, tex_list_c, &tex_offset_a, &tex_offset_b);

        snd_hdr = g_egstage_w9_stage_script_ptr;
        snd_hdr[0] = 0U;
        g_egstage_w9_sound_bank_a = NULL;
        g_egstage_w9_sound_bank_b = NULL;

        size_2 = egstage_w9_read_stage_tbl_u32(stage_id, 0x04U);
        if (size_2 != 0U) {
            u32 off_2 = egstage_w9_read_stage_tbl_u32(stage_id, 0x00U);
            EgUtil_StartCdRead(5, egstage_w9_addr_from_ptr(snd_hdr), off_2, size_2);
            EgScript_WaitUntilReady(0);
        }
    } while (size_2 == 0U);

    g_egboot_root_scene_node.meta_110 = NULL;
    scratch = g_egboot_scratch_bank_ptr_0;
    if (scratch[0x171] != 0U) {
        EgAi_InitPartyRenderPipeline(1);
        EgMenu_RebuildPlayer1FullEquipSlots();
    }
    EgBoot_FlushRenderPasses(0, 0, 0);
    EgCombat_FlushPendingVoiceSlots();

    {
        u32 *snd_hdr = g_egstage_w9_stage_script_ptr;
        u32 snd_count = snd_hdr[0];
        u8 *snd_cur = egstage_w9_u8_ptr_from_addr(egstage_w9_addr_from_ptr(snd_hdr + 0x10));

        for (i = 0; i < (s32)snd_count; i++) {
            u32 type = egstage_w9_read_u32_at(snd_cur, 0U);
            u32 slot_idx = egstage_w9_read_u32_at(snd_cur, 4U);
            u32 step_words = egstage_w9_read_u32_at(snd_cur, 8U);

            if (type == 0U) {
                if (g_egstage_w9_sound_bank_a == NULL) {
                    g_egstage_w9_sound_bank_a = snd_cur + 0x40U;
                } else {
                    g_egstage_w9_sound_bank_b = snd_cur + 0x40U;
                }
            } else if (type == 1U) {
                EgWorld_ReloadSoundHandleBank(&g_egstage_w9_sound_handle_1, snd_cur + 0x40U, spu_addr);
                EgWorld_PollAndReleaseActiveVoice(1);
                spu_addr += egstage_w9_read_u32_at(snd_cur, 0x44U);
            } else if (type == 2U) {
                EgWorld_ReloadSoundHandleBank(&g_egstage_w9_sound_handle_tbl[slot_idx], snd_cur + 0x40U, spu_addr);
                EgWorld_PollAndReleaseActiveVoice(1);
                spu_addr += egstage_w9_read_u32_at(snd_cur, 0x44U);
            }
            snd_cur += (step_words << 2) + 0x40U;
        }
    }

    memcpy(&g_egequip_env_state, scratch, sizeof(g_egequip_env_state));
    scratch += 0x1B0U;
    has_fog = (g_egequip_env_state.f34 == 0.0f) ? 0 : 1;

    EgStage_InitLightingAndFog(
        g_egequip_env_state.f10,
        g_egequip_env_state.f14,
        g_egequip_env_state.f18,
        (f32)g_egequip_env_state.b28,
        (f32)g_egequip_env_state.b29,
        (f32)g_egequip_env_state.b2a,
        g_egequip_env_state.f00,
        g_egequip_env_state.f04,
        g_egequip_env_state.f08,
        (s32)g_egequip_env_state.b3c,
        (s32)g_egequip_env_state.b3e,
        g_egequip_env_state.f34);

    g_egstage_w9_env_scalar_b4 = 0.0f;
    g_egstage_w9_env_scalar_b0 = 0.0f;
    Memory_CopyWords(
        egstage_w9_u32_ptr_from_addr(egstage_w9_addr_from_ptr(g_egequip_w7_layer_spawn_table)),
        egstage_w9_u32_const_ptr(scratch),
        0x80U);
    stage_hdr = scratch + 0x200U;

    for (i = 0; i < (s32)EGSTAGE_W9_LAYER_SPAWN_COUNT; i++) {
        EgStageW9LayerSpawnEntry *layer = &g_egequip_w7_layer_spawn_table[i];
        if ((layer->u16_00 != 0U) || (layer->u16_02 != 0U)) {
            if (layer->f04 > 50.0f) {
                layer->f04 = 50.0f;
            }
        }
    }

    egstage_w9_spawn_entities_a(stage_hdr, has_fog);
    rec_cur = stage_hdr + 0x10U + ((u32)g_egboot_entity_a_count * 0x20U);
    rec_cur = egstage_w9_spawn_entities_b(stage_hdr, rec_cur, has_fog);
    rec_cur = egstage_w9_spawn_static_nodes_220(stage_hdr, rec_cur);
    egstage_w9_spawn_static_nodes_1b0(stage_id, stage_hdr, rec_cur);

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        EgField_InitEntityShadowWork(&g_egboot_entity_a_list[i]);
    }
    EgStage_UpdateSceneNodeCollisions();
}

static s32 egstage_w9_adjust_u8_dec(u8 *val_ptr, u8 hold_cnt, u8 min_val) {
    u8 cur = *val_ptr;
    if ((u32)cur < (u32)min_val + 1U) {
        return 0;
    }
    if (hold_cnt < EGSTAGE_W9_PAD_FAST_REPEAT_MIN) {
        *val_ptr = (u8)(cur - 1U);
    } else if (cur == (u8)(min_val + 1U)) {
        *val_ptr = min_val;
    } else {
        *val_ptr = (u8)(cur - 2U);
    }
    return 1;
}

static s32 egstage_w9_adjust_u8_inc(u8 *val_ptr, u8 hold_cnt, u8 max_val) {
    u8 cur = *val_ptr;
    if (cur >= max_val) {
        return 0;
    }
    if (hold_cnt < EGSTAGE_W9_PAD_FAST_REPEAT_MIN) {
        *val_ptr = (u8)(cur + 1U);
    } else if (cur == (u8)(max_val - 1U)) {
        *val_ptr = max_val;
    } else {
        *val_ptr = (u8)(cur + 2U);
    }
    return 1;
}

static void egstage_w9_handle_options_confirm(EgStageW9SubMenu *submenu, EgStageW9OptionsState *options) {
    s32 str_idx = 0;
    const u8 *text;

    submenu->repeat_state = 0U;
    if (options->text_box.state != 0U) {
        if (options->cursor_row < 5U) {
            switch (options->cursor_row) {
                case 0U:
                    if (options->cursor_col == 0U) {
                        str_idx = 0x16;
                    } else if (options->cursor_col == 1U) {
                        str_idx = 0x17;
                    } else if (options->cursor_col == 2U) {
                        str_idx = 0x02;
                    }
                    break;
                case 1U:
                    str_idx = 0x18;
                    break;
                case 2U:
                    if (options->cursor_col == 0U) {
                        str_idx = 0x19;
                    } else if (options->cursor_col == 1U) {
                        str_idx = 0x1A;
                    } else if (options->cursor_col == 2U) {
                        str_idx = 0x1B;
                    } else if (options->cursor_col == 3U) {
                        str_idx = 0x29;
                    }
                    g_egcore_hud_overlay.flags_2c |= 0x40000000U;
                    break;
                case 3U:
                    if (options->cursor_col == 0U) {
                        str_idx = 0x1C;
                    } else if (options->cursor_col == 1U) {
                        str_idx = 0x1D;
                    } else if (options->cursor_col == 2U) {
                        str_idx = 0x1E;
                    }
                    break;
                case 4U:
                    str_idx = 0x1F;
                    break;
                default:
                    break;
            }
        }
    } else if (options->cursor_row < 5U) {
        switch (options->cursor_row) {
            case 0U:
                str_idx = 1;
                break;
            case 1U:
                str_idx = 3;
                break;
            case 2U:
                str_idx = 0;
                break;
            case 3U:
                str_idx = 4;
                break;
            case 4U:
                str_idx = 5;
                break;
            default:
                break;
        }
    }

    text = StringTable_GetEntry(0, str_idx);
    EgCombat_InitTextBox(&submenu->text_box_398, 0, 0, 0x40, text);
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
}

static void egstage_w9_handle_options_square(EgStageW9OptionsState *options, const EgStageW9PadInput *pad) {
    if (pad->btn_square == 0U) {
        Math_StepTowardU8(0U, &options->pressure_val, 8U);
        options->pressure_active = 0U;
        return;
    }
    if (options->cursor_row != 2U) {
        return;
    }

    g_egcore_hud_overlay.flags_2c |= 0x40000000U;
    if (options->cursor_col == 1U) {
        if (pad->btn_square == 1U) {
            g_egcore_party_status.pressure_03 = pad->analog_37;
        } else if (g_egcore_party_status.pressure_03 < pad->analog_37) {
            g_egcore_party_status.pressure_03 = pad->analog_37;
        }
    } else if (options->cursor_col == 2U) {
        u8 max_p = g_egcore_party_status.pressure_03;
        if (pad->btn_square == 1U) {
            options->pressure_active = 1U;
            options->pressure_val = pad->analog_37;
            if (max_p < pad->analog_37) {
                options->pressure_val = max_p;
                options->pressure_active = 0U;
            }
        } else if (options->pressure_active != 0U) {
            if (options->pressure_val < pad->analog_37) {
                options->pressure_val = pad->analog_37;
                if (max_p < pad->analog_37) {
                    options->pressure_val = max_p;
                    options->pressure_active = 0U;
                }
            } else {
                Math_StepTowardU8(0U, &options->pressure_val, 8U);
                options->pressure_active = 0U;
            }
        } else {
            Math_StepTowardU8(0U, &options->pressure_val, 8U);
            options->pressure_active = 0U;
        }
        g_egcore_hud_overlay.flags_2c |= 0x40000000U;
    }

    if (options->cursor_col != 2U) {
        Math_StepTowardU8(0U, &options->pressure_val, 8U);
        options->pressure_active = 0U;
    }
}

static void egstage_w9_handle_options_vertical(EgStageW9OptionsState *options, const EgStageW9PadInput *pad) {
    u8 row = options->cursor_row;
    s32 play_sfx = 0;

    if (egstage_w9_pad_repeat_pressed(pad->dir_up) != 0) {
        if (row == 0U) {
            u8 col = (u8)((options->cursor_col + 2U) % 3U);
            options->cursor_col = col;
            if ((col == 2U) && (g_egcore_party_status.bgm_vol_01 == 0U) && (g_egcore_party_status.se_vol_02 == 0U)) {
                options->cursor_col = 1U;
            }
            play_sfx = 1;
        } else if (row == 2U) {
            if ((pad->ctrl_type_40 == 2U) && (((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U)) {
                g_egcore_hud_overlay.flags_2c |= 0x40000000U;
                options->cursor_col = (u8)((options->cursor_col + 3U) & 3U);
            } else {
                options->cursor_col = (u8)(3U - options->cursor_col);
            }
            play_sfx = 1;
        } else if (row == 3U) {
            options->cursor_col = (u8)((options->cursor_col + 2U) % 3U);
            play_sfx = 1;
        } else if (row == 4U) {
            if (options->swap_active == 0U) {
                u8 next = (u8)(options->btn_slot_a - 1U);
                options->btn_slot_a = (next == 3U) ? 11U : next;
            } else {
                u8 next = (u8)(options->btn_slot_b - 1U);
                options->btn_slot_b = (next == 3U) ? 11U : next;
                if (options->btn_slot_b == options->btn_slot_a) {
                    next = (u8)(options->btn_slot_b - 1U);
                    options->btn_slot_b = (next == 3U) ? 11U : next;
                }
            }
            play_sfx = 1;
        }
    } else if (egstage_w9_pad_repeat_pressed(pad->dir_down) != 0) {
        if (row == 0U) {
            u8 col = (u8)((options->cursor_col + 1U) % 3U);
            options->cursor_col = col;
            if ((col == 1U) && (g_egcore_party_status.bgm_vol_01 == 0U) && (g_egcore_party_status.se_vol_02 == 0U)) {
                options->cursor_col = 0U;
            }
            play_sfx = 1;
        } else if (row == 2U) {
            if ((pad->ctrl_type_40 == 2U) && (((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U)) {
                g_egcore_hud_overlay.flags_2c |= 0x40000000U;
                options->cursor_col = (u8)((options->cursor_col + 1U) & 3U);
            } else {
                options->cursor_col = (u8)(3U - options->cursor_col);
            }
            play_sfx = 1;
        } else if (row == 3U) {
            options->cursor_col = (u8)((options->cursor_col + 1U) % 3U);
            play_sfx = 1;
        } else if (row == 4U) {
            if (options->swap_active == 0U) {
                u8 next = (u8)(options->btn_slot_a + 1U);
                options->btn_slot_a = (next == 12U) ? 4U : next;
            } else {
                u8 next = (u8)(options->btn_slot_b + 1U);
                options->btn_slot_b = (next == 12U) ? 4U : next;
                if (options->btn_slot_b == options->btn_slot_a) {
                    next = (u8)(options->btn_slot_b + 1U);
                    options->btn_slot_b = (next == 12U) ? 4U : next;
                }
            }
            play_sfx = 1;
        }
    }

    if (play_sfx != 0) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
}

static void egstage_w9_handle_options_horizontal_row0(EgStageW9OptionsState *options, const EgStageW9PadInput *pad) {
    if (options->cursor_col == 2U) {
        if ((egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) ||
            (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0)) {
            g_egcore_party_status.flags_00 ^= (u8)(1U << 6);
            if (((g_egcore_party_status.flags_00 >> 6) & 1U) != 0U) {
                EgWorld_ResumeSoundSlots();
            } else {
                EgWorld_PauseSoundSlots();
            }
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        }
        return;
    }

    if (egstage_w9_pad_fast_repeat_pressed(pad->dir_left) != 0) {
        if ((options->cursor_col == 0U) && (egstage_w9_adjust_u8_dec(&g_egcore_party_status.bgm_vol_01, pad->dir_left, 0U) != 0)) {
            EgWorld_StartStageBgm(((s32)g_egcombat_w6_bgm_base_volume * (s32)g_egcore_party_status.bgm_vol_01) / 0xFF);
            if (egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            }
        } else if ((options->cursor_col == 1U) && (egstage_w9_adjust_u8_dec(&g_egcore_party_status.se_vol_02, pad->dir_left, 0U) != 0)) {
            EgWorld_SetBgmMasterVolume((s32)(g_egcore_party_status.se_vol_02 >> 1));
            if (egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            }
        } else if (egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, -1, 0, 0x3F, -1);
        }
    } else if (egstage_w9_pad_fast_repeat_pressed(pad->dir_right) != 0) {
        if ((options->cursor_col == 0U) && (egstage_w9_adjust_u8_inc(&g_egcore_party_status.bgm_vol_01, pad->dir_right, 0xFFU) != 0)) {
            EgWorld_StartStageBgm(((s32)g_egcombat_w6_bgm_base_volume * (s32)g_egcore_party_status.bgm_vol_01) / 0xFF);
            if (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            }
        } else if ((options->cursor_col == 1U) && (egstage_w9_adjust_u8_inc(&g_egcore_party_status.se_vol_02, pad->dir_right, 0xFFU) != 0)) {
            EgWorld_SetBgmMasterVolume((s32)(g_egcore_party_status.se_vol_02 >> 1));
            if (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            }
        } else if (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, -1, 0, 0x3F, -1);
        }
    }
}

static void egstage_w9_handle_options_horizontal_row3(EgStageW9OptionsState *options, const EgStageW9PadInput *pad) {
    s32 changed = 0;

    if (egstage_w9_pad_fast_repeat_pressed(pad->dir_left) != 0) {
        if (options->cursor_col < 3U) {
            s32 ok = egstage_w9_adjust_u8_dec(&g_egcore_party_status.tint_rgb_8c[options->cursor_col], pad->dir_left, 0U);
            if (egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, (ok != 0) ? 0 : 3, -1, 0, 0x3F, -1);
            }
        }
        changed = 1;
    } else if (egstage_w9_pad_fast_repeat_pressed(pad->dir_right) != 0) {
        if (options->cursor_col < 3U) {
            s32 ok = egstage_w9_adjust_u8_inc(&g_egcore_party_status.tint_rgb_8c[options->cursor_col], pad->dir_right, 0x80U);
            if (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, (ok != 0) ? 0 : 3, -1, 0, 0x3F, -1);
            }
        }
        changed = 1;
    }

    if (changed != 0) {
        u32 tint = ((u32)g_egcore_party_status.tint_rgb_8c[0] << 16) |
                   ((u32)g_egcore_party_status.tint_rgb_8c[1] << 8) |
                   (u32)g_egcore_party_status.tint_rgb_8c[2];
        if ((tint - 1U) < 0xFFU) {
            tint |= 0x100U;
        }
        g_egcore_hud_overlay.window_tint_04 = tint;
    }
}

void EgStage_UpdateOptionsMenuInput(EgStageW9SubMenu *submenu) {
    EgStageW9OptionsState *options = &submenu->options;
    const EgStageW9PadInput *pad = &g_egcombat_color_slots[0];
    u32 eq_ul;
    u32 eq_ulr;

    if (submenu->menu_state != 4U) {
        return;
    }

    eq_ul = (pad->dir_up == pad->dir_left) ? 1U : 0U;
    eq_ulr = (eq_ul == (u32)pad->dir_right) ? 1U : 0U;
    if ((eq_ulr == (u32)pad->dir_down) && (pad->dir_up != 0U)) {
        return;
    }

    if (((submenu->text_box_398.state & 1U) != 0U) ||
        ((submenu->text_box_3a8.state & 1U) != 0U) ||
        ((options->text_box.state & 1U) != 0U)) {
        return;
    }

    if ((submenu->text_box_398.state != 0U) || (submenu->text_box_3a8.state != 0U)) {
        if ((pad->btn_confirm == 1U) || (pad->btn_cross == 1U) || (pad->btn_cancel == 1U)) {
            submenu->repeat_state = 5U;
        }
        if ((submenu->repeat_state != 5U) || (egstage_w9_pad_confirm_cross_cancel_mask(pad) != 0U)) {
            return;
        }
        submenu->repeat_state = 0U;
        if (submenu->text_box_398.state != 0U) {
            submenu->text_box_398.state = 3U;
        } else {
            submenu->text_box_3a8.state = 3U;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        return;
    }

    if ((options->cursor_row == 2U) && (pad->ctrl_type_40 != 2U)) {
        options->cursor_col = (u8)((options->cursor_col / 3U) * 3U);
    }

    if (pad->btn_confirm == 1U) {
        submenu->repeat_state = 1U;
    }
    if ((submenu->repeat_state == 1U) && (pad->btn_confirm == 0U)) {
        egstage_w9_handle_options_confirm(submenu, options);
        return;
    }

    if (options->text_box.state != 0U) {
        if (pad->btn_cancel == 1U) {
            submenu->repeat_state = 4U;
        }
        if ((submenu->repeat_state == 4U) && (pad->btn_cancel == 0U)) {
            submenu->repeat_state = 0U;
            if ((options->cursor_row == 4U) && (options->swap_active == 1U)) {
                options->swap_active = 0U;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
            } else {
                options->text_box.state = 3U;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
            }
        }

        egstage_w9_handle_options_square(options, pad);

        if (pad->btn_cross == 1U) {
            submenu->repeat_state = 3U;
        }
        if ((submenu->repeat_state == 3U) && (pad->btn_cross == 0U)) {
            submenu->repeat_state = 0U;
            if (options->cursor_row == 2U) {
                if (options->cursor_col == 3U) {
                    options->text_box.state = 3U;
                    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
                }
            } else if (options->cursor_row == 4U) {
                if (options->swap_active == 0U) {
                    u8 next = (u8)(options->btn_slot_a + 1U);
                    options->btn_slot_b = (next == 12U) ? 4U : next;
                } else {
                    u8 tmp = g_egcore_hud_overlay.btn_map_44[options->btn_slot_a];
                    g_egcore_hud_overlay.btn_map_44[options->btn_slot_a] =
                        g_egcore_hud_overlay.btn_map_44[options->btn_slot_b];
                    g_egcore_hud_overlay.btn_map_44[options->btn_slot_b] = tmp;
                }
                options->swap_active = (options->swap_active == 0U) ? 1U : 0U;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
            } else {
                options->text_box.state = 3U;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
            }
        }

        egstage_w9_handle_options_vertical(options, pad);

        if (options->cursor_row == 0U) {
            egstage_w9_handle_options_horizontal_row0(options, pad);
        } else if (options->cursor_row == 1U) {
            if (((egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) ||
                 (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0)) &&
                ((pad->ctrl_type_40 == 1U) || (pad->ctrl_type_40 == 2U))) {
                g_egcore_party_status.flags_00 ^= (u8)(1U << 1);
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
            }
        } else if (options->cursor_row == 2U) {
            if (options->cursor_col == 0U) {
                if (((egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) ||
                     (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0)) &&
                    (pad->ctrl_type_40 == 2U)) {
                    g_egcore_party_status.flags_00 ^= (u8)(1U << 2);
                    g_egcore_hud_overlay.flags_2c |= 0x40000000U;
                    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
                }
            } else if (options->cursor_col == 1U) {
                if (egstage_w9_pad_fast_repeat_pressed(pad->dir_left) != 0) {
                    s32 ok = egstage_w9_adjust_u8_dec(&g_egcore_party_status.pressure_03, pad->dir_left, 1U);
                    if (egstage_w9_pad_repeat_pressed(pad->dir_left) != 0) {
                        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, (ok != 0) ? 0 : 3, -1, 0, 0x3F, -1);
                    }
                } else if (egstage_w9_pad_fast_repeat_pressed(pad->dir_right) != 0) {
                    s32 ok = egstage_w9_adjust_u8_inc(&g_egcore_party_status.pressure_03, pad->dir_right, 0xFFU);
                    if (egstage_w9_pad_repeat_pressed(pad->dir_right) != 0) {
                        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, (ok != 0) ? 0 : 3, -1, 0, 0x3F, -1);
                    }
                }
            }
        } else if (options->cursor_row == 3U) {
            egstage_w9_handle_options_horizontal_row3(options, pad);
        }
        return;
    }

    if (pad->btn_cancel == 1U) {
        submenu->repeat_state = 4U;
    }
    if ((submenu->repeat_state == 4U) && (pad->btn_cancel == 0U)) {
        submenu->menu_state = 0U;
        submenu->repeat_state = 0U;
        options->cursor_row = 0U;
        options->cursor_col = 0U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
        return;
    }

    if (pad->btn_cross == 1U) {
        submenu->repeat_state = 3U;
    }
    if ((submenu->repeat_state == 3U) && (pad->btn_cross == 0U)) {
        submenu->repeat_state = 0U;
        options->text_box.text_alpha = 0U;
        options->text_box.state = 1U;
        options->text_box.text = StringTable_GetEntry(0, -1);
        options->btn_slot_a = 4U;
        options->btn_slot_b = 5U;
        options->cursor_col = 0U;
        options->pressure_val = 0U;
        options->pressure_active = 0U;
        options->swap_active = 0U;

        if (options->cursor_row < 5U) {
            switch (options->cursor_row) {
                case 0U:
                    options->text_box.pos_x = 0xAF;
                    options->text_box.pos_y = 0x96;
                    options->text_box.target_width = 0x145;
                    options->text_box.target_height = 0x6EU;
                    break;
                case 1U:
                    options->text_box.pos_x = 0xD2;
                    options->text_box.pos_y = 0xB4;
                    options->text_box.target_width = 0x109;
                    options->text_box.target_height = 0x3CU;
                    break;
                case 2U:
                    options->text_box.pos_x = 0xAF;
                    options->text_box.pos_y = 0x8C;
                    options->text_box.target_width = 0x14A;
                    options->text_box.target_height = 0x91U;
                    break;
                case 3U:
                    options->text_box.pos_x = 0xC3;
                    options->text_box.pos_y = 0x96;
                    options->text_box.target_width = 0x122;
                    options->text_box.target_height = 0x78U;
                    break;
                case 4U:
                    options->text_box.pos_x = 0x1E;
                    options->text_box.pos_y = 0x64;
                    options->text_box.target_width = 0x244;
                    options->text_box.target_height = 0xD2U;
                    break;
                default:
                    break;
            }
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
    }

    if (egstage_w9_pad_repeat_pressed(pad->dir_up) != 0) {
        options->cursor_row = (u8)((options->cursor_row + 4U) % 5U);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
    if (egstage_w9_pad_repeat_pressed(pad->dir_down) != 0) {
        options->cursor_row = (u8)((options->cursor_row + 1U) % 5U);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
}
