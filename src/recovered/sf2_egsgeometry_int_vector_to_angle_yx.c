#include "sf/recovered.h"

int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles)
{
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    angles[1] = ratan2(vector[0], vector[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(vector, angles);
    angles[2] = 0;
    return 0;
}
