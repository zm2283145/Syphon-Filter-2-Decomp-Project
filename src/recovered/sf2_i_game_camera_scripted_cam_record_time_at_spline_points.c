#include "sf/recovered.h"

int iGameCameraScriptedCamRecordTimeAtSplinePoints(struct SfPathPoint { int16_t x, y, z, w; } *points, struct SfPathPoint *out, int count, int total)
{
    extern void EGSMath_VectorModulus_l(int32_t *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    int32_t d[3];
    int32_t len[1];
    int i;
    int last;

    for (i = 0; i < count; i++) {
        out[i].w = points[i].w;
        if (i > 0) {
            d[0] = points[i].x - points[i - 1].x;
            d[1] = points[i].y - points[i - 1].y;
            d[2] = points[i].z - points[i - 1].z;
            EGSMath_VectorModulus_l(d, len);
            points[i].w = points[i - 1].w + len[0];
        } else {
            points[i].w = 0;
        }
    }
    last = points[count - 1].w;
    for (i = 0; i < count; i++) {
        if (last != 0) {
            points[i].w = total * points[i].w / last;
        } else {
            points[i].w = i * total / (count - 1);
        }
    }
    return last;
}
