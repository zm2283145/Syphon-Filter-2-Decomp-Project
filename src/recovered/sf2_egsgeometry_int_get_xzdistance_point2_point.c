#include "sf/recovered.h"

int EGSGeometryINT_GetXZDistancePoint2Point(int *a, int *b, int *distance)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int delta[4];
    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    delta[1] = 0;
    EGSMath_VectorModulus(delta, distance);
    return 0;
}
