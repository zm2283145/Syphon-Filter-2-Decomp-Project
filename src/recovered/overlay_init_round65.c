#include "sf/recovered.h"

void ObjectMakeMaximumBox(int32_t *object, int32_t maxX, int32_t maxY, int32_t maxZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (maxX < diff) {
        diff = (diff - maxX) >> 1;
        object[0] += diff;
        object[4] -= diff;
    }
    if (maxY < object[5] - object[1]) {
        half = ((object[5] - object[1]) - maxY) >> 1;
        object[1] += half;
        object[5] -= half;
    }
    if (maxZ < object[6] - object[2]) {
        half = ((object[6] - object[2]) - maxZ) >> 1;
        object[2] += half;
        object[6] -= half;
    }
}
