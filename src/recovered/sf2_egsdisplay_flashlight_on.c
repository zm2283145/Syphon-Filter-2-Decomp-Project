#include "sf/recovered.h"

int EGSDisplayFlashlightOn(SfAddress *light)
{
    extern SfAddress gFlashlightList;
    if (light[0] != 0 || light[2] == 0)
        return 0;
    light[0] = EGSListAdd(&gFlashlightList, (uint32_t)light);
    return 1;
}
