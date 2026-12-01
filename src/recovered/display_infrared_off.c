#include "sf/recovered.h"

void EGSDisplayInfraredOff(uint8_t *display)
{
    if (sf2_infrared_active) {
        uint16_t flags = *(const uint16_t *)(display + 6);

        sf2_infrared_active = 0;
        *(uint16_t *)(display + 6) = flags & 0xffefu;
        EGSDisplayPacketAreaFree();
    }
}
