#include "common.h"
#include "core/uv_shift_packed.h"

static u64 EgCore_ShiftPackedUv(u64 uv_qword, s32 delta_u, s32 delta_v) {
    u32 u_coord = ((u32)(uv_qword & 0x3FFFULL) + (u32)delta_u) & 0x3FFFU;
    u32 v_coord = ((u32)((uv_qword >> 37) & 0x3FFFULL) + (u32)delta_v) & 0x3FFFU;

    uv_qword &= ~0x3FFFULL;
    uv_qword |= (u64)u_coord;
    uv_qword &= ~(0x3FFFULL << 37);
    uv_qword |= ((u64)v_coord << 37);
    return uv_qword;
}

void EgCore_ScrollModelUvCoords(EgCoreUvModelView *model_view, s32 delta_u, s32 delta_v) {
    u32 buffer_index;
    u32 unit_count = model_view->unit_count;

    for (buffer_index = 0; buffer_index < 2U; buffer_index++) {
        EgCoreDrawSlice *slice_a = model_view->slices_a[buffer_index];
        EgCoreDrawSlice *slice_b = model_view->slices_b[buffer_index];
        u32 unit_index;

        if (slice_a != NULL && unit_count != 0U) {
            void *raw_unit = slice_a->start_unit;
            EgCoreUvUnit *uv_unit = raw_unit;

            for (unit_index = 0; unit_index < unit_count; unit_index++) {
                u32 sub_count = uv_unit->sub_count;
                u8 *sub_bytes = uv_unit->sub_bytes;
                u32 sub_index;

                for (sub_index = 0; sub_index < sub_count; sub_index++) {
                    void *raw_sub = sub_bytes;
                    EgCoreUvSubPacket *sub_pkt = raw_sub;
                    u32 extra_count = sub_pkt->extra_count;

                    sub_pkt->uv_qword = EgCore_ShiftPackedUv(sub_pkt->uv_qword, delta_u, delta_v);
                    sub_bytes += 0x30U + extra_count * 0x20U;
                }
                uv_unit++;
            }
        }

        if (slice_b != NULL && unit_count != 0U) {
            EgCoreDrawUnit *unit_base = slice_b->start_unit;
            void *raw_tail = slice_b->end_tail;
            u8 *tail_bytes = raw_tail;

            for (unit_index = 0; unit_index < unit_count; unit_index++) {
                u32 sub_count = unit_base[unit_index].active_mask;
                u32 sub_index;

                for (sub_index = 0; sub_index < sub_count; sub_index++) {
                    void *raw_tail_sub;
                    EgCoreTailSubPacket *tail_sub;
                    u32 branch_count;
                    void *raw_next;
                    u8 *next_bytes;

                    if (sub_index == 0U) {
                        tail_bytes += 0x30U;
                    }
                    tail_bytes += 0x30U;
                    raw_tail_sub = tail_bytes;
                    tail_sub = raw_tail_sub;
                    tail_sub->uv_qword = EgCore_ShiftPackedUv(tail_sub->uv_qword, delta_u, delta_v);
                    branch_count = tail_sub->flags & 0x7FFFU;
                    raw_next = &tail_sub->branches[branch_count];
                    next_bytes = raw_next;
                    tail_bytes = next_bytes + 0x20U;
                }
            }
        }
    }
}
