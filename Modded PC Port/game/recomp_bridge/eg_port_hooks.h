#ifndef EG_PORT_HOOKS_H
#define EG_PORT_HOOKS_H

#include <cstdint>
#include "ps2_runtime.h"

namespace eg_port_hooks
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn));
    bool isInGameplay(const uint8_t *rdram);
    void applyModernPadHooks(uint8_t *rdram, uint8_t *padBuf);
} // namespace eg_port_hooks

#endif /* EG_PORT_HOOKS_H */
