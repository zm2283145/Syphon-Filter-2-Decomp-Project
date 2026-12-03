#include "sf/recovered.h"

int EGSGeometry_VectorGetXZAngleFromZAxis(int *vector, int *angle)
{
    extern int ratan2(int, int);
    *angle = ratan2(vector[0], vector[2]);
    return 0;
}
