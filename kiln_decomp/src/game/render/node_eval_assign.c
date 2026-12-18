#include "render/node_eval_assign.h"

u8 *EgRender_EvalAssignExpr(EgRenderW13ScriptSlot *slot, s32 *unused_running) {
    u8 *stream = slot->pc;
    u8 dst_idx = stream[1];
    u8 term_count = stream[2];
    u8 dst_kind = stream[3];
    s32 int_result = 0;
    f32 float_result = 0.0f;

    (void)unused_running;
    stream += 4;

    if ((dst_kind & 1u) == 0u) {
        u32 lhs_bits = 0u;
        s32 remaining;

        stream = g_egrender_opcode_handlers[stream[0]](slot, stream, &lhs_bits);
        remaining = (s32)term_count - 2;
        if (remaining != -1) {
            do {
                u32 bin_op = eg_render_w13_read_u32(stream);
                u32 rhs_bits = 0u;
                s32 lhs = (s32)lhs_bits;
                s32 rhs;

                stream += 4;
                stream = g_egrender_opcode_handlers[stream[0]](slot, stream, &rhs_bits);
                rhs = (s32)rhs_bits;

                switch (bin_op) {
                    case 0u:
                        lhs_bits = (u32)lhs + (u32)rhs;
                        break;
                    case 1u:
                        lhs_bits = (u32)lhs - (u32)rhs;
                        break;
                    case 2u:
                        lhs_bits = (u32)lhs * (u32)rhs;
                        break;
                    case 3u:
                        if (rhs != 0) {
                            lhs_bits = (u32)(lhs / rhs);
                        }
                        break;
                    case 6u:
                        lhs_bits = (u32)(lhs & rhs);
                        break;
                    case 7u:
                        lhs_bits = (u32)(lhs | rhs);
                        break;
                    case 8u:
                        if (rhs != 0) {
                            lhs_bits = (u32)(lhs % rhs);
                        }
                        break;
                    default:
                        break;
                }
                remaining -= 1;
            } while (remaining != -1);
        }
        int_result = (s32)lhs_bits;
    } else {
        u32 flhs_bits = 0u;
        f32 flhs;
        s32 remaining;

        stream = g_egrender_opcode_handlers[stream[0]](slot, stream, &flhs_bits);
        flhs = eg_render_w13_u32_to_f32(flhs_bits);
        remaining = (s32)term_count - 2;
        if (remaining != -1) {
            do {
                u32 bin_op = eg_render_w13_read_u32(stream);
                u32 frhs_bits = 0u;
                f32 frhs;

                stream += 4;
                stream = g_egrender_opcode_handlers[stream[0]](slot, stream, &frhs_bits);
                frhs = eg_render_w13_u32_to_f32(frhs_bits);

                switch (bin_op) {
                    case 0u:
                        flhs = flhs + frhs;
                        break;
                    case 1u:
                        flhs = flhs - frhs;
                        break;
                    case 2u:
                        flhs = flhs * frhs;
                        break;
                    case 3u:
                        flhs = flhs / frhs;
                        break;
                    default:
                        break;
                }
                remaining -= 1;
            } while (remaining != -1);
        }
        float_result = flhs;
    }

    switch (dst_kind) {
        case 0u:
            slot->ints_20[dst_idx] = (u32)int_result;
            break;
        case 1u:
            slot->floats_60[dst_idx] = float_result;
            break;
        case 2u:
            g_egactor_slot_masks_a[g_egequip_reward_table][dst_idx] = int_result;
            break;
        case 3u:
            g_egactor_slot_masks_b[g_egequip_reward_table][dst_idx] = float_result;
            break;
        case 4u:
            FlagTable_SetBit(g_egequip_reward_table, (s32)dst_idx, int_result);
            break;
        default:
            break;
    }

    return stream;
}

u8 *EgRender_EvalCondBranch(EgRenderW13ScriptSlot *slot, s32 *unused_running) {
    s32 cond_groups[4];
    s32 group_idx = 0;
    s32 logic_op = 2;
    s32 cmp_res = 0;
    u8 *cursor = slot->pc + 4;

    (void)unused_running;
    cond_groups[0] = 1;
    cond_groups[1] = 0;
    cond_groups[2] = 0;
    cond_groups[3] = 0;

    for (;;) {
        u32 lhs_bits = 0u;
        u16 cmp_op;
        u16 is_float;
        u16 next_op;

        cursor = g_egrender_opcode_handlers[cursor[0]](slot, cursor, &lhs_bits);
        cmp_op = eg_render_w13_read_u16(cursor);
        is_float = eg_render_w13_read_u16(cursor + 2);
        cursor += 4;

        if (is_float == 0u) {
            u32 rhs_bits = 0u;
            s32 lhs = (s32)lhs_bits;
            s32 rhs;

            cursor = g_egrender_opcode_handlers[cursor[0]](slot, cursor, &rhs_bits);
            rhs = (s32)rhs_bits;

            switch (cmp_op) {
                case 0u:
                    cmp_res = (lhs > rhs) ? 1 : 0;
                    break;
                case 1u:
                    cmp_res = (lhs >= rhs) ? 1 : 0;
                    break;
                case 2u:
                    cmp_res = (lhs < rhs) ? 1 : 0;
                    break;
                case 3u:
                    cmp_res = (lhs <= rhs) ? 1 : 0;
                    break;
                case 4u:
                    cmp_res = (lhs == rhs) ? 1 : 0;
                    break;
                case 5u:
                    cmp_res = (lhs != rhs) ? 1 : 0;
                    break;
                default:
                    break;
            }
        } else {
            u32 rhs_bits = 0u;
            f32 flhs = eg_render_w13_u32_to_f32(lhs_bits);
            f32 frhs;

            cursor = g_egrender_opcode_handlers[cursor[0]](slot, cursor, &rhs_bits);
            frhs = eg_render_w13_u32_to_f32(rhs_bits);

            switch (cmp_op) {
                case 0u:
                    cmp_res = (frhs < flhs) ? 1 : 0;
                    break;
                case 1u:
                    cmp_res = (frhs <= flhs) ? 1 : 0;
                    break;
                case 2u:
                    cmp_res = (flhs < frhs) ? 1 : 0;
                    break;
                case 3u:
                    cmp_res = (flhs <= frhs) ? 1 : 0;
                    break;
                case 4u:
                    cmp_res = (flhs == frhs) ? 1 : 0;
                    break;
                case 5u:
                    cmp_res = (!(flhs == frhs)) ? 1 : 0;
                    break;
                default:
                    break;
            }
        }

        if (logic_op == 0 || logic_op == 2) {
            cond_groups[group_idx] = cmp_res;
        } else if (logic_op == 1) {
            cond_groups[group_idx] &= cmp_res;
        }

        next_op = eg_render_w13_read_u16(cursor);
        cursor += 4;
        if (next_op == 2u) {
            break;
        }
        if (next_op == 0u) {
            group_idx += 1;
            logic_op = 0;
            cond_groups[group_idx] = 1;
        } else if (next_op == 1u) {
            logic_op = 1;
        }
    }

    if (cond_groups[0] != 0 || cond_groups[1] != 0 || cond_groups[2] != 0 || cond_groups[3] != 0) {
        slot->branch_skip_flag = 0u;
        return cursor;
    }

    {
        u8 *pc = slot->pc;
        u16 skip_words = eg_render_w13_read_u16(pc + 2);

        slot->branch_skip_flag = pc[1];
        return pc + ((u32)skip_words << 2) + 4u;
    }
}

void EgRender_FlushAndEnqueueEnvLayers(void) {
    EgMenu_FlushPendingGsUploads();
    EgRender_EnqueueEnvLayerDraws();
}

void EgRender_ResetAnimChannels(void) {
    Memory_ZeroWords(
        eg_render_w13_anim_channels_words(g_egrender_anim_channels),
        EGRENDER_W13_ANIM_CHANNEL_WORDS
    );
}

s32 EgRender_ClearScriptNodeA(void *unused_ctx, EgRenderW13ScriptNode *node) {
    (void)unused_ctx;
    node->callback = NULL;
    return 0;
}

s32 EgRender_ClearScriptNodeB(void *unused_ctx, EgRenderW13ScriptNode *node) {
    (void)unused_ctx;
    node->callback = NULL;
    return 0;
}

void EgRender_NodeNoop(void) {
}

void EgRender_NoopStub(void) {
}

void EgRender_UpdateAmbientParticles(void) {
    EgStage_UpdateAmbientParticles();
}
