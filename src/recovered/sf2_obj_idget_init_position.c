#include "sf/recovered.h"

void objIDGetInitPosition(int16_t id, int32_t *position)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    int32_t *start = (int32_t *)((uint32_t)offset + (uint32_t)base + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
}
