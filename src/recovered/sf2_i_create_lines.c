#include "sf/recovered.h"

uint8_t *iCreateLines(uint8_t *polys, int count, unsigned int color, int flag, uint8_t *display)
{
    uint8_t *p = polys;
    int i;
    color = (color & 0xffffff) | 0x40000000;
    for (i = 0; i < count; i++, p += 24) {
        EGSDisplayBuildLineF(p, color, 0x04000400, 0x04000400);
        if (flag)
            p[15] |= 2;
        else
            p[15] &= ~2;
        if (!*(int *)p && display)
            EGSDisplayAddPoly(display, p);
    }
    return polys;
}
