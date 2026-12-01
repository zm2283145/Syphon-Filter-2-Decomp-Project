#include "sf/recovered.h"

uint32_t EGSDeviceGraphicsGetDrawingEnvironment(SfAddress *output)
{
    *output = (SfAddress)(uintptr_t)GsDRAWENV;
    return 0;
}

uint32_t EGSDeviceCdInit(void)
{
    CdInit();
    CdControl(14, (const SfCdLocation *)(uintptr_t)0x80, 0);
    return 0;
}
