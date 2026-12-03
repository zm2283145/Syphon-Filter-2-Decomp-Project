#include "sf/recovered.h"

uint32_t TextSetStringSpeed(uint32_t ticket, uint32_t speed)
{
    uint8_t *string = iGetString(ticket);
    uint32_t old = 0;

    if (string) {
        old = *(uint16_t *)(string + 22);
        *(uint16_t *)(string + 22) = speed;
    }
    return old;
}
