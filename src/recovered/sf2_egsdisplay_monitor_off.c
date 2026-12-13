#include "sf/recovered.h"

/* EGSDisplayMonitorOff: SYPHON.MAP name (port of SF3's match). Clears the monitor camera's active word and animation and
 * its +6 bit 0. */
void EGSDisplayMonitorOff(uint8_t *unusedAnim)
{
    typedef struct {
        int32_t active;
        uint16_t pad4;
        uint16_t flags;
        uint8_t pad8[152];
        int32_t anim;
    } EGSMonitor;
    extern EGSMonitor *gMonitorCam;
    EGSMonitor *m = gMonitorCam;
    (void)unusedAnim;
    m->anim = 0;
    m->active = 0;
    m->flags &= ~1;
}
