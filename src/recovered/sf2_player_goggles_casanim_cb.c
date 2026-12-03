#include "sf/recovered.h"

/* PlayerGogglesCASAnimCB: SYPHON.MAP name (port of SF3's match). Goggles animation callback: event 127 queues the
 * infrared mode on (unless already in mode 3), any other event queues it off when it is on. */
void PlayerGogglesCASAnimCB(int id, int event)
{
    extern int gInfraredMode;
    extern void IRModeCB();
    if (event == 127) {
        if (gInfraredMode != 3)
            EGSDisplayQueueInterrupt((SfAddress)IRModeCB, 1, 1);
    } else {
        if (gInfraredMode == 3)
            EGSDisplayQueueInterrupt((SfAddress)IRModeCB, 1, 0);
    }
}