#include "core/emit_stq_mesh.h"

static u32 egcore_w15_count_culled_verts(
    const EgCoreW15MeshEntry *entries,
    const EgCoreW15MeshEntry *entries_end,
    const EgCoreW15Quadword *vert_table) {
    const EgCoreW15MeshEntry *entry;
    u32 culled_count = 0U;

    for (entry = entries; entry != entries_end; entry++) {
        s32 vert_idx = (s32)entry->vert_index;
        if ((vert_table[vert_idx].words[3] & EGCORE_W15_VERT_CULL_FLAG) != 0U) {
            culled_count++;
        }
    }
    return culled_count;
}

static void egcore_w15_emit_stq_batch(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshBatch *batch,
    const EgCoreW15MeshEntry *entries_end,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords,
    const EgCoreW15Quadword *rgba_quad,
    const EgCoreW15Vec4 *stq_scale,
    u64 tex0_val,
    s32 apply_atten) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgCoreW15Quadword *pkt = egcore_w15_gif_buf_quad(buf_idx);
    const EgCoreW15MeshEntry *entry = batch->entries;
    u32 adc_window = 0U;
    s32 qwc;

    pkt[0] = *hdr_quad;
    egcore_w15_write_gif_ad(&pkt[1], EGCORE_W15_GIF_TEX1_DEFAULT, EGCORE_W15_GIF_REG_TEX1_1);
    egcore_w15_write_gif_ad(&pkt[2], tex0_val, EGCORE_W15_GIF_REG_TEX0_1);
    gif_tag_scratch->words[0] = (u32)batch->nloop | EGCORE_W15_GIF_NLOOP_EOP;
    pkt[3] = *gif_tag_scratch;
    pkt += 4;

    while (entry != entries_end) {
        s32 vert_idx = (s32)entry->vert_index;
        const EgCoreW15Vec4 *coord = &proj_coords[vert_idx];
        const EgCoreW15Quadword *uv_q = &uv_q_table[vert_idx];
        u32 w3;

        egcore_w15_write_stq_vec(&pkt[0], coord, stq_scale, uv_q);
        pkt[1] = *rgba_quad;
        pkt[2] = vert_table[vert_idx];

        w3 = pkt[2].words[3];
        adc_window = ((adc_window << 1) & 7U) | ((w3 & EGCORE_W15_VERT_CULL_FLAG) >> 15);
        if (adc_window != 0U) {
            pkt[2].words[3] = w3 | EGCORE_W15_VERT_CULL_FLAG;
        }

        if (apply_atten != 0) {
            f32 depth = coord->z;
            s32 z_val = pkt[2].swords[2] - egcore_w15_shift_left_4_s32((s32)depth);
            s32 a_val;

            if (z_val < 0) {
                z_val = 0;
            }
            pkt[2].swords[2] = z_val;

            a_val = pkt[1].swords[3] + (s32)(depth * g_egcore_w15_fog_alpha_scale);
            if (a_val < 0) {
                a_val = 0;
            }
            pkt[1].swords[3] = a_val;
        }

        entry++;
        pkt += 3;
    }

    qwc = egcore_w15_gif_quad_count(pkt, g_egcore_gif_buffers[g_egcore_gif_buffer_index]);
    GifDma_SendScratchpadChain(g_egcore_gif_buffers[g_egcore_gif_buffer_index], qwc);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

static void egcore_w15_emit_mesh_batches(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshDrawHeader *mesh,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords,
    u64 tex0_val,
    s32 check_viewport,
    s32 apply_atten) {
    EgCoreW15Quadword rgba_quad;
    EgCoreW15Vec4 stq_scale;
    s32 remaining_batches;
    const EgCoreW15MeshBatch *batch;

    (void)memset(&rgba_quad, 0, sizeof(rgba_quad));
    remaining_batches = (s32)mesh->batch_count;
    stq_scale = g_egcore_w15_uv_stq_scale;
    rgba_quad.words[3] = EGCORE_W15_DEFAULT_ALPHA;
    batch = mesh->first_batch;

    while (remaining_batches > 0) {
        u32 nloop = (u32)batch->nloop;
        const EgCoreW15MeshEntry *entries = batch->entries;
        const EgCoreW15MeshEntry *entries_end = entries + nloop;

        remaining_batches--;
        if ((u32)batch->batch_type != EGCORE_W15_BATCH_SKIP_TYPE) {
            u32 culled_count = egcore_w15_count_culled_verts(entries, entries_end, vert_table);
            if (culled_count != nloop) {
                if (check_viewport == 0 ||
                    EgCore_IsIndexedQuadInViewport(entries, entries_end, proj_coords) != 0) {
                    egcore_w15_emit_stq_batch(
                        gif_tag_scratch,
                        hdr_quad,
                        batch,
                        entries_end,
                        vert_table,
                        uv_q_table,
                        proj_coords,
                        &rgba_quad,
                        &stq_scale,
                        tex0_val,
                        apply_atten);
                }
            }
        }
        batch = egcore_w15_batch_end(entries, nloop);
    }
}

/* 0x00113660 */
void EgCore_EmitStqMeshBatchAtten(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshDrawHeader *mesh,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *unused_aux,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords) {
    u64 tbp0 = (g_egboot_vif_buffer_index == 0U) ? EGCORE_W15_GS_TBP0_PRIMARY : EGCORE_W15_GS_TBP0_ALT;
    u64 tex0_val = EGCORE_W15_GIF_TEX0_BASE | tbp0;

    (void)unused_aux;
    egcore_w15_emit_mesh_batches(
        gif_tag_scratch,
        hdr_quad,
        mesh,
        vert_table,
        uv_q_table,
        proj_coords,
        tex0_val,
        1,
        1);
}

/* 0x00113938 */
void EgCore_EmitStqMeshBatch(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshDrawHeader *mesh,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *unused_aux,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords) {
    u64 tex0_val = EGCORE_W15_GIF_TEX0_BASE | EGCORE_W15_GS_TBP0_PRIMARY;

    (void)unused_aux;
    egcore_w15_emit_mesh_batches(
        gif_tag_scratch,
        hdr_quad,
        mesh,
        vert_table,
        uv_q_table,
        proj_coords,
        tex0_val,
        0,
        0);
}
