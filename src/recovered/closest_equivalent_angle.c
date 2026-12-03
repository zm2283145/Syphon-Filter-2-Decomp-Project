#include "sf/recovered.h"

void getClosestEquivalentAngle(int32_t angle, int32_t reference, int32_t *output)
{
    int32_t difference = (int32_t)((uint32_t)angle - (uint32_t)reference);

    if (difference > 0x800) {
        *output = (int32_t)((uint32_t)angle - 0x1000U);
    } else if (difference < -0x800) {
        *output = (int32_t)((uint32_t)angle + 0x1000U);
    } else {
        *output = angle;
    }
}
