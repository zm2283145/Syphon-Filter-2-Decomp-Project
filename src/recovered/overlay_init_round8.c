#include "sf/recovered.h"

/* Adapted from the SF3 project level_dat_overlay.c (MIT, Timur Gagiev, 2026).
 * Both complete bodies independently match the SF2 NTSC-U retail overlays. */

/* A small allocator/initializer wrapper before GameCameraInit. */
SfAddress InitFunction_0F1BC(void)
{
    extern void InitCallee_80167A6C(SfAddress object);
    SfAddress object = EGSMemMalloc(0x1CF8);
    InitCallee_80167A6C(object);
    return object;
}

void iLevelDatGetShort(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 2;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

void iLevelDatGetLong(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 4;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}
