#include "sf/recovered.h"

/* The array is observed as ten 4-byte heads at a 20-byte stride. */
int32_t EGSDisplayInit(void)
{
    int32_t offset;
    EGSListInit();
    EGSHAnimationInit();
    gCameraID = 0;
    for (offset = 0xB4; offset >= 0; offset -= 0x14)
        *(uint32_t *)(gOtbl + offset) = 0;
    EGSDisplayClear();
    EGSDeviceRender();
    EGSDeviceRender();
    gHMDVertTriplets = 0;
    return 0;
}
