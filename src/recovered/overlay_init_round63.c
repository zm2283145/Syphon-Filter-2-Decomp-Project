#include "sf/recovered.h"

void ObjectMakeMinimumBox(int32_t *object, int32_t minX, int32_t minY, int32_t minZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (diff < minX) {
        diff = (minX - diff) >> 1;
        object[0] -= diff;
        object[4] += diff;
    }
    if (object[5] - object[1] < minY) {
        half = (minY - (object[5] - object[1])) >> 1;
        object[1] -= half;
        object[5] += half;
    }
    if (object[6] - object[2] < minZ) {
        half = (minZ - (object[6] - object[2])) >> 1;
        object[2] -= half;
        object[6] += half;
    }
}
