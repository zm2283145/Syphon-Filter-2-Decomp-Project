#include "sf/recovered.h"

void iInterfaceRadarDeactivate(uint8_t *iface)
{
    uint8_t *radar = iface + 740;
    int display = *(int *)(iface + 28);
    int i;

    for (i = 0; i < 12; i++) {
        uint8_t *t = radar + (i * 128 + 4);
        if (*(int *)(t + 8)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 8);
        }
        if (*(int *)(t + 40)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 40);
        }
        if (*(int *)(t + 84)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 84);
        }
    }
    EGSDisplayDeletePoly(display, radar + 1540);
    EGSDisplayDeletePoly(display, radar + 1576);
    EGSDisplayDeletePoly(display, radar + 1608);
    EGSDisplayDeletePoly(display, radar + 1796);
    EGSDisplayDeletePoly(display, radar + 1824);
    EGSDisplayDeletePoly(display, radar + 1640);
    for (i = 0; i < 5; i++) {
        EGSDisplayDeletePoly(display, radar + 1676 + i * 24);
    }
}
