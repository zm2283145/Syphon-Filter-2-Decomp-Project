#include "sf/recovered.h"

void objIDGetInitOrientation(int16_t id, int32_t *orientation)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    uint8_t *info = (uint8_t *)((uint32_t)offset + (uint32_t)base);
    orientation[0] = *(int16_t *)(info + 0x08);
    orientation[1] = *(int16_t *)(info + 0x0e);
    orientation[2] = *(int16_t *)(info + 0x14);
}
