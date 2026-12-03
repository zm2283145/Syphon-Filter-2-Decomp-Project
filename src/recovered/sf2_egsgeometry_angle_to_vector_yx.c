#include "sf/recovered.h"

int EGSGeometry_AngleToVectorYX(int *angles, int *vector)
{
    struct svector { short x, y, z, pad; };
    extern void RotMatrixYXZ(struct svector *, short *);
    short matrix[16];
    struct svector copy;
    struct svector rotation;
    memset(&rotation, 0, 8);
    rotation.x = angles[0];
    rotation.y = angles[1];
    rotation.z = angles[2];
    copy = rotation;
    RotMatrixYXZ(&copy, matrix);
    vector[0] = matrix[2];
    vector[1] = matrix[5];
    vector[2] = matrix[8];
    return 0;
}
