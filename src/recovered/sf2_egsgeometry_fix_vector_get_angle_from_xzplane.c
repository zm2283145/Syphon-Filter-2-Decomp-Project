#include "sf/recovered.h"

int EGSGeometryFIX_VectorGetAngleFromXZPlane(int *vector, int *angle)
{
    extern void EGSMathFIX_VectorGetXZComponent(int *, int *);
    extern int ratan2(int, int);
    int xz;
    EGSMathFIX_VectorGetXZComponent(vector, &xz);
    *angle = -ratan2(vector[1], xz);
    return 0;
}
