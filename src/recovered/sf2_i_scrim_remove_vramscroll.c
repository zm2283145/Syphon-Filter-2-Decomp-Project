#include "sf/recovered.h"

void iScrimRemoveVRAMScroll(SfAddress *camera)
{
    extern uint8_t mPMI[];
    int i;
    SfAddress display = camera[0];
    for (i = 0; i < 13; i++)
        EGSDisplayDeletePoly(display, mPMI + i * 32);
}
