#include "sf/recovered.h"

int32_t EGSDisplayHMDSortOffset(const uint8_t *camera, const uint8_t *display)
{
    uint8_t selected = (SfAddress)(uintptr_t)display ==
        *(const SfAddress *)(camera + 0x9c);
    uint32_t flags = *(const uint32_t *)(display + 0x14);
    int32_t offset;

    if (flags & 0x01000000u)
        return (int32_t)flags >> 25;
    if (selected)
        offset = *(const int16_t *)(camera + 0x1a2);
    else
        offset = *(const int8_t *)(display + 0x16);
    if ((*(const uint16_t *)(gCameraArray + 6) & 0x40u) == 0)
        return offset;
    return (int16_t)(offset - 20);
}
