#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t movementGobjIsStopMoving(uint8_t *object)
{
    uint8_t *movement = *(uint8_t **)(object + 0x0c);
    uint32_t flags = *(uint32_t *)(movement + 0x104);

    if ((flags & 0x400) != 0 &&
        (*(uint32_t *)(movement + 0x154) & 0x40000) != 0) {
        /* Keep checking the three movement axes. */
    } else if ((flags & 0x200) != 0) {
        return 0;
    }

    if ((uint32_t)(*(int32_t *)(movement + 0x20) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x24) + 0x1800) <= 0x3000) {
        register uint32_t test __asm__("$2");
        test = (uint32_t)(*(int32_t *)(movement + 0x28) + 0x1800) <= 0x3000;
        if (test)
            return 1;
    }
    return 0;
}
