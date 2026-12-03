#include "sf/recovered.h"

void FogFlashlightOff(void)
{
    extern char gFogFlashlight[];
    extern void EGSDisplayFlashlightOff(void *light);
    EGSDisplayFlashlightOff(gFogFlashlight);
}
