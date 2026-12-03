#include "sf/recovered.h"

void iInterfaceRadarActivate(uint8_t *radar)
{
    struct radar_polys { char pad[1676]; char poly[5][24]; };
    uint8_t *display = *(uint8_t **)(radar + 28);
    struct radar_polys *polys = (struct radar_polys *)(radar + 740);
    int i;
    EGSDisplayAddPoly(display, radar + 2280);
    EGSDisplayAddPoly(display, radar + 2316);
    EGSDisplayAddPoly(display, radar + 2348);
    EGSDisplayAddPoly(display, radar + 2564);
    EGSDisplayAddPoly(display, radar + 2536);
    EGSDisplayAddPoly(display, radar + 2380);
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly(display, (uint8_t *)polys->poly[i]);
}
