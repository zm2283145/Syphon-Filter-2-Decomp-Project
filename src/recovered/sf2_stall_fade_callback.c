#include "sf/recovered.h"

void StallFadeCallback(void)
{
    extern uint16_t MenuGlobal_80120906;
    volatile uint16_t *flags = &MenuGlobal_80120906;

    *(volatile uint8_t *)&gStallFaded = 1;
    if (*flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        *flags |= 0x100;
    }
}
