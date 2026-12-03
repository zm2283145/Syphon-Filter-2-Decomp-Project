#include "sf/recovered.h"

/* iCollisionTallyUpPositionAdjustments: SYPHON.MAP name (retail 0x800B8CB0, 464 bytes). Averages the per-object position adjustments: (max+min)/3 on X/Z and /4 on Y, starting from the 16-byte zero vector iCollisionZeroVector (AUTHORED name; rodata 0x8010B4BC has no MAP symbol). */

void iCollisionTallyUpPositionAdjustments(uint8_t **objects, int32_t *count, SfTallyVector *out)
{
    extern const SfTallyVector iCollisionZeroVector;
    SfTallyVector high = iCollisionZeroVector;
    SfTallyVector low = iCollisionZeroVector;
    SfTallyVector adjust;
    int32_t i;

    for (i = 0; i < *count; i++) {
        adjust = *(SfTallyVector *)(objects[i] + 0x94);
        if (adjust.x > high.x)
            high.x = adjust.x;
        if (adjust.x < low.x)
            low.x = adjust.x;
        if (adjust.y > high.y)
            high.y = adjust.y;
        if (adjust.y < low.y)
            low.y = adjust.y;
        if (adjust.z > high.z)
            high.z = adjust.z;
        if (adjust.z < low.z)
            low.z = adjust.z;
    }
    out->x = high.x + low.x;
    out->y = high.y + low.y;
    out->z = high.z + low.z;
    out->x /= 3;
    out->y /= 4;
    out->z /= 3;
}
