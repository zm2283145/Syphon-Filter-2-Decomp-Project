#include "sf/recovered.h"

uint32_t SniperModeHasCursor(const SfSniperOwner *owner)
{
    const SfSniperModeState *state = (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    uint32_t mode = state->mode_204;
    return mode == 7 || mode == 1;
}

uint32_t SniperModeHasScope(const SfSniperOwner *owner)
{
    const SfSniperModeState *state = (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    uint32_t mode = state->mode_204;
    return mode == 2 || mode == 3 || mode == 6;
}
