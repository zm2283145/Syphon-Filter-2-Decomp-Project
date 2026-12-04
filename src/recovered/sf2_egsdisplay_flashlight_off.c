#include "sf/recovered.h"

/* EGSDisplayFlashlightOff: SYPHON.MAP name (prototype 0x80017664; second of two identical masked retail copies, the first is
 * EGSDisplayPointSourceOff). Switches a flashlight off: removes its node (first word) from the gp-relative flashlight list
 * gFlashlightList and clears it; returns 1, or 0 when already off. Same body as the SF3 main-a match of this name. */
uint32_t EGSDisplayFlashlightOff(uint32_t *light)
{
    extern SfAddress gFlashlightList;

    if (!light[0])
        return 0;
    EGSListRemove(&gFlashlightList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}
