#include "sf/recovered.h"

/* Adapted from the SF1 project's MIT-licensed upstream_named_reuse.c. */
int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    return 0;
}

int32_t EGSDisplayFogOn(uint8_t *display)
{
    display[240] = 1;
    return 0;
}

void EGSDisplayPointSourceInit(uint8_t *light)
{
    *(uint32_t *)(light + 0) = 0;
    *(uint32_t *)(light + 8) = 0;
    *(uint32_t *)(light + 12) = 0;
    *(uint16_t *)(light + 22) = 0;
}

void EGSDisplayPointSourceParams(uint8_t *light, int16_t parameter,
                                  uint32_t value)
{
    *(uint16_t *)(light + 22) = parameter;
    *(uint32_t *)(light + 12) = value;
}

void EGSDisplayFlashlightParams(uint32_t *light, uint32_t x, uint32_t y,
                                 uint32_t z)
{
    light[3] = x;
    light[4] = y;
    light[5] = z;
}
