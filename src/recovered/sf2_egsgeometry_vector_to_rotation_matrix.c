#include "sf/recovered.h"

int EGSGeometry_VectorToRotationMatrix(const uint32_t *vector, int *matrix, int flags)
{
    extern void EGSGeometry_UnitVectorToRotationMatrix(uint32_t *, int *, int);
    uint32_t unit[4];
    GTEMath_VectorNormal(vector, unit);
    EGSGeometry_UnitVectorToRotationMatrix(unit, matrix, flags);
    return 1;
}
