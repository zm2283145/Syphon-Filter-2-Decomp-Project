#include "sf/recovered.h"

void iInterfaceThreatRemove(uint8_t *iface, int index)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *t = iface + (index * 128 + 744);
    uint32_t *poly2 = (uint32_t *)(t + 8);
    uint32_t *poly = (uint32_t *)(t + 84);

    if (poly[0]) {
        if (poly[3] != 0x38503028) {
            poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
            poly[5] = iFadeColor(poly[5], 0x503028);
            poly[7] = iFadeColor(poly[7], 0x503028);
            poly[9] = iFadeColor(poly[9], 0x503028);
        } else {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly);
        }
    }
    if (poly2[0]) {
        if (poly2[3] != 0x28503028) {
            poly2[3] = iFadeColor(poly2[3], 0x503028) | 0x28000000;
        } else if (*(int *)(t + 40) == 0 && *(int *)(t + 84) == 0) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly2);
        }
    }
}
