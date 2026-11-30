#include "eg_vu0_state.h"

/** Global portable VU0 macro-mode register file mirror. */
EgVu0State g_eg_vu0 = {
    { { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    0.0f,
    0.0f,
    0u,
    0u,
    0u
};
