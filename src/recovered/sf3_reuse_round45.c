#include "sf/recovered.h"

int32_t iSniperGetHighestSetMode(const uint8_t *state)
{
    uint32_t modes = *(const uint32_t *)(state + 8);
    int32_t mode = 9;

    while (mode && !(modes & (1u << mode)))
        --mode;
    return mode;
}
