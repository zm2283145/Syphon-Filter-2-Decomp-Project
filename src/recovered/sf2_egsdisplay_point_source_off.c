#include "sf/recovered.h"

/* EGSDisplayPointSourceOff: SYPHON.MAP name (prototype 0x8001754C; first of two identical masked retail copies, the second is
 * EGSDisplayFlashlightOff). Switches a point source off: removes its node (first word) from the gp-relative point-source
 * list gPointSourceList and clears it; returns 1, or 0 when already off. Same body as the SF3 main-a EGSDisplayFlashlightOff match. */
uint32_t EGSDisplayPointSourceOff(uint32_t *light)
{
    extern SfAddress gPointSourceList;

    if (!light[0])
        return 0;
    EGSListRemove(&gPointSourceList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}
