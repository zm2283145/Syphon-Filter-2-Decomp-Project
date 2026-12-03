#include "sf/recovered.h"

/* InterfaceRadarAddGobj: SYPHON.MAP name (port of SF3 main-a's match; SF2 radar block at +740). Puts gGobjArray[id] in
 * the radar slot that already tracks it, else the first free one. */
void InterfaceRadarAddGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + 740;
    int32_t slot = -1;
    int32_t i;
    int32_t off;
    uint8_t **p;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    i = 0;
    off = 4;
loop:
        p = (uint8_t **)(radar + off);
        if (*p == 0) {
            if (slot < 0) {
                slot = i;
            }
        } else if (*p == gobj) {
            slot = i;
        }
    i++;
    off += 128;
    if (i < 12)
        goto loop;
    if (slot >= 0) {
        p = (uint8_t **)(radar + (slot * 128 + 4));
        i = slot;
    }
    if (i < 12) {
        *p = gobj;
    }
}
