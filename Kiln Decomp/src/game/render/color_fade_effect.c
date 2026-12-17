#include "render/color_fade_effect.h"

static void eg_render_w14_apply_phase_color(
    EgRenderW14Entity *entity,
    const EgRenderW14PhaseParam *phase,
    u32 dt
) {
    if (dt == 0u) {
        entity->color.x = (f32)phase->color_r;
        entity->color.y = (f32)phase->color_g;
        entity->color.z = (f32)phase->color_b;
        entity->color.w = phase->alpha_start;
    } else {
        entity->color.w = phase->alpha_start + (phase->alpha_step * (f32)dt);
    }
}

void EgRender_UpdateColorFadeEffect(EgRenderW14Entity *entity, EgRenderW14Task *task) {
    EgRenderW14TaskSub30 *sub30 = &task->sub30;
    const EgRenderW14EffectParam *param = task->param;
    u32 frame;
    u32 dur_b;
    s32 in_early_phase;
    /* Original binary dereferences an uninitialized $t3 pointer at 0x00189C2C/0x00189C3C/0x00189CC0. */
    const s32 *t3_ptr = NULL;
    u32 end_limit;

    if (task->phase_stopped_24 == 0) {
        s16 rec_idx = task->source_entity->record_index;
        if (g_egcore_model_specs[rec_idx].active_id == g_egequip_default_state_id) {
            task->phase_stopped_24 = 1;
        }
    }

    entity->rot = g_egmenu_fx_zero_vec;
    entity->rot.x = 0.0f;
    entity->rot.w = 1.0f;
    entity->rot.z = 0.0f;
    entity->pos.w = 1.0f;

    frame = sub30->frame_counter;
    if (task->phase_stopped_24 == 0) {
        if (param->phases[0].dur < 0) {
            if (frame >= sub30->dur_a) {
                sub30->frame_counter = 0u;
                frame = 0u;
            }
            eg_render_w14_apply_phase_color(entity, &param->phases[0], frame);
            dur_b = sub30->dur_b;
            in_early_phase = (frame < dur_b) ? 1 : 0;
        } else if (frame < sub30->dur_a) {
            eg_render_w14_apply_phase_color(entity, &param->phases[0], frame);
            dur_b = sub30->dur_b;
            in_early_phase = (frame < dur_b) ? 1 : 0;
        } else {
            dur_b = sub30->dur_b;
            if (param->phases[1].dur < 0) {
                if (frame >= dur_b) {
                    sub30->frame_counter = sub30->dur_a;
                    frame = sub30->dur_a;
                }
                eg_render_w14_apply_phase_color(entity, &param->phases[1], frame - sub30->dur_a);
                in_early_phase = (frame < dur_b) ? 1 : 0;
            } else if (frame < dur_b) {
                eg_render_w14_apply_phase_color(entity, &param->phases[1], frame - sub30->dur_a);
                in_early_phase = 1;
            } else {
                in_early_phase = 0;
            }
        }
    } else {
        dur_b = sub30->dur_b;
        in_early_phase = (frame < dur_b) ? 1 : 0;
    }

    if (in_early_phase == 0 && frame < sub30->dur_c) {
        eg_render_w14_apply_phase_color(entity, &param->phases[2], frame - dur_b);
    }

    end_limit = (t3_ptr != NULL) ? (u32)*t3_ptr : 0u;
    if (frame < end_limit) {
        Entity_ResetSlot((u32)(s32)task->slot_index);
        return;
    }

    if (entity->color.w > 128.0f) {
        entity->color.w = 128.0f;
    }
    if (entity->color.w < 0.0f) {
        entity->color.w = 0.0f;
    }

    sub30->frame_counter = frame + 1u;
}

s32 EgRender_NodeSetTargetStateByte(EgRenderW14ScriptSlot *slot, EgRenderW14ScriptNode *node) {
    EgRenderW14TargetBody *target = eg_render_w14_ptr_to_target_body(
        EgRender_ResolveTarget(node->args[0], node->args[1], slot)
    );
    u8 *slot_base = NULL;

    if (target != NULL) {
        switch (target->entity_type) {
            case 0u:
                slot_base = target->slot_290;
                break;
            case 1u:
                slot_base = target->slot_210;
                break;
            case 2u:
                slot_base = target->slot_1e0;
                break;
            case 3u:
                slot_base = target->slot_1f0;
                break;
            case 4u:
                slot_base = target->slot_150;
                break;
            default:
                break;
        }
    }

    if (slot_base != NULL) {
        u8 val = (u8)node->args[3];

        switch (node->args[2]) {
            case 0u:
                slot_base[0x1] = val;
                break;
            case 1u:
                slot_base[0x2] = val;
                break;
            case 2u:
                slot_base[0x7] = val;
                break;
            case 3u:
                slot_base[0xA] = val;
                break;
            case 4u:
                slot_base[0xB] = val;
                break;
            case 5u:
                slot_base[0xC] = val;
                break;
            case 6u:
                slot_base[0xD] = val;
                break;
            default:
                break;
        }
    }

    node->callback = NULL;
    return 0;
}
