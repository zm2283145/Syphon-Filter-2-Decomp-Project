#include "sf/recovered.h"

/* InterfaceSetDoneCallback: SYPHON.MAP name (port of SF3 main-a's match). With first == 0 it applies the callback to
 * both interfaces; otherwise it installs the done callback when the interface is busy (returning the previous one)
 * or calls it at once. */
SfAddress InterfaceSetDoneCallback(uint32_t first, SfAddress callback)
{
    typedef void (*SfCallback)(void);
    extern uint8_t *gInterface[];
    uint8_t *iface = (uint8_t *)first;
    SfAddress old = 0;
    uint8_t **p;
    int i;

    if (iface == 0) {
        for (i = 0, p = gInterface; i < 2; i++, p++) {
            if (*p != 0) {
                InterfaceSetDoneCallback((uint32_t)*p, callback);
            }
        }
        return old;
    }
    if (*(int32_t *)(iface + 104) != 0) {
        old = *(SfAddress *)(iface + 108);
        *(SfAddress *)(iface + 108) = callback;
    } else {
        ((SfCallback)callback)();
    }
    return old;
}