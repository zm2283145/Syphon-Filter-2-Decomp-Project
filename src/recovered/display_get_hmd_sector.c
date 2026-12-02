#include "sf/recovered.h"

SfAddress EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd)
{
    int32_t point[3];
    const int32_t *frame = (const int32_t *)(uintptr_t)
        *(const SfAddress *)(hmd + 12);

    point[0] = frame[5];
    point[1] = frame[6];
    point[2] = frame[7];
    point[1] = (int32_t)(0u - (uint32_t)point[1]);
    return EGSDisplayGetPointSector(display, point);
}
