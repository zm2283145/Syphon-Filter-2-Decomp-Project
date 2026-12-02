#include "sf/recovered.h"

void EGSDisplayTextOverMovies(uint8_t *display, uint8_t enabled)
{
    if (enabled)
        *(uint16_t *)(display + 6) |= 4u;
    else
        *(uint16_t *)(display + 6) &= ~4u;
}
