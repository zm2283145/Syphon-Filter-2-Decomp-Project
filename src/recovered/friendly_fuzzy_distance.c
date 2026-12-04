#include "sf/recovered.h"

/* iFriendlyGetFuzzyDistancePoint2Point (SYPHON.MAP): cheap 3D distance estimate - sorts |dx|,|dy|,|dz| so the largest is
 * first (iFriendlySwap) and returns max + (other two) / 4. The first two sizes are stored through plain integer addresses
 * (not size[i]) so the scheduler may hoist the next point loads above them, as retail does; abs is the MIPS abssi2 builtin. */

int32_t iFriendlyGetFuzzyDistancePoint2Point(int32_t *first, int32_t *second)
{
    int32_t delta[3];
    int32_t size[3];
    int32_t x, y, z;

    delta[0] = first[0] - second[0];
    *(int32_t *)((uint32_t)size + 0) = x = __builtin_abs(delta[0]);
    delta[1] = first[1] - second[1];
    *(int32_t *)((uint32_t)size + 4) = y = __builtin_abs(delta[1]);
    delta[2] = first[2] - second[2];
    size[2] = z = __builtin_abs(delta[2]);
    if (x < y) {
        iFriendlySwap(&size[0], &size[1], 4);
    }
    if (size[0] < size[2]) {
        iFriendlySwap(&size[0], &size[2], 4);
    }
    return size[0] + ((size[1] + size[2]) >> 2);
}

