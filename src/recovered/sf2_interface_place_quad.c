#include "sf/recovered.h"

void InterfacePlaceQuad(uint8_t *poly, uint8_t *display, struct qpos { short x, y; } pos, int w, int h)
{
    struct qpos *p = &pos;
    if (display && !*(int *)poly)
        EGSDisplayAddPoly(display, poly);
    *(int *)(poly + 16) = ((p->x - w) & 0xffff) | ((p->y - h) << 16);
    *(int *)(poly + 20) = ((p->x + w) & 0xffff) | ((p->y - h) << 16);
    *(int *)(poly + 24) = ((p->x - w) & 0xffff) | ((p->y + h) << 16);
    *(int *)(poly + 28) = ((p->x + w) & 0xffff) | ((p->y + h) << 16);
}
