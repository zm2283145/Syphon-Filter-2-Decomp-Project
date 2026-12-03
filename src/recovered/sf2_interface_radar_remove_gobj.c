#include "sf/recovered.h"

/* InterfaceRadarRemoveGobj: SYPHON.MAP name (port of SF3 main-a's match; SF2 radar block at +740). With iface == 0 it
 * applies to both interfaces; otherwise clears the radar slot that tracks gGobjArray[id]. */
void InterfaceRadarRemoveGobj(uint8_t *iface, int32_t id)
{
    extern uint8_t *gInterface[];
    uint8_t *radar = iface + 740;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t **p;
    int32_t off;
    int32_t i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceRadarRemoveGobj(gInterface[i], id);
            }
        }
        return;
    }
    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == gobj) {
            break;
        }
    }
    if (i < 12) {
        p[0] = 0;
        p[1] = 0;
    }
}
