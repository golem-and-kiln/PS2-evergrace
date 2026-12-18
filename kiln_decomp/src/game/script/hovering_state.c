#include "script/hovering_state.h"

void EgScript_ResetHoveringActorState(EgScriptW14Actor *actor) {
    EgScriptW14ModelSpec *spec = &g_egcore_model_specs[actor->actor_id_13c];

    EgEquip_ResetActorModelState(actor);
    spec->counter_e0 = 0x258;
    spec->hover_active_66 = 1U;
    spec->phase_08 = 0U;
    actor->pos_00.y = g_egfield_spawn_pos.pos_00.y - g_egfield_spawn_pos.hover_offset_2b4;
    spec->pos_d0 = actor->pos_00;
}
