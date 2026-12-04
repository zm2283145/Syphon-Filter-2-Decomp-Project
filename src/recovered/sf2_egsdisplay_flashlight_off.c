#include "sf/recovered.h"

/* EGSDisplayFlashlightOff: SYPHON.MAP name (ported from the SF3 main-a match). Switches a flashlight off: removes its
 * node (first word) from the gp-relative flashlight list gFlashlightList and clears it; returns 1, or 0 when already off. */
uint32_t EGSDisplayFlashlightOff(uint32_t *light)
{
    extern SfAddress gFlashlightList;

    if (!light[0])
        return 0;
    EGSListRemove(&gFlashlightList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}
