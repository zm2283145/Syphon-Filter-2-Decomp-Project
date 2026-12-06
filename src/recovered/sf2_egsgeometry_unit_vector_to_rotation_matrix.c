#include "sf/recovered.h"

/* EGSGeometry_UnitVectorToRotationMatrix: SYPHON.MAP name (ported from the SF3 main-a match; the compound literal zero-fills with memset). EGSFrameSetOrientation's matrix build for an
 * already-unit vector, written straight into the caller's matrix (third column the vector, first the horizontal
 * perpendicular (z, 0, -x) or +Z when vertical, second their cross product, optional roll about Z). SF3 returns
 * the identity rotation (gEGSIdentityMatrix) for a null or zero vector. Always returns 1.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfUnitVec; typedef struct { int16_t vx, vy, vz, pad; } SfUnitAngles; typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfUnitMatrix; extern void *RotMatrixYXZ(SfUnitAngles *r, SfUnitMatrix *m); static inline void sfUnitRotYXZ(SfUnitVec *a, SfUnitMatrix *m) { SfUnitAngles rot; rot = (SfUnitAngles){ a->vx, a->vy, a->vz }; RotMatrixYXZ(&rot, m); } int32_t EGSGeometry_UnitVectorToRotationMatrix(void *unit_, int32_t roll, void *matrix_)
{
    extern void OuterProduct12(void *a, void *b, void *c);
    extern void *MulMatrix0(void *a, void *b, void *c);
    extern SfUnitMatrix gEGSIdentityMatrix;
#define unit ((SfUnitVec *)unit_)
#define matrix ((SfUnitMatrix *)matrix_)
    SfUnitVec up;
    SfUnitVec side;
    SfUnitVec dir;
    SfUnitMatrix rotation;
    SfUnitVec angles;

    if (unit == 0 || (unit->vx == 0 && unit->vy == 0 && unit->vz == 0) == 1) {
        matrix->rotation[0] = gEGSIdentityMatrix.rotation[0];
        matrix->rotation[1] = gEGSIdentityMatrix.rotation[1];
        matrix->rotation[2] = gEGSIdentityMatrix.rotation[2];
        matrix->rotation[3] = gEGSIdentityMatrix.rotation[3];
        matrix->rotation[4] = gEGSIdentityMatrix.rotation[4];
        matrix->rotation[5] = gEGSIdentityMatrix.rotation[5];
        matrix->rotation[6] = gEGSIdentityMatrix.rotation[6];
        matrix->rotation[7] = gEGSIdentityMatrix.rotation[7];
        matrix->rotation[8] = gEGSIdentityMatrix.rotation[8];
        return 1;
    }
    dir = *unit;
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t *)&up, (uint32_t *)&up);
    OuterProduct12(&dir, &up, &side);
    matrix->rotation[0] = up.vx;
    matrix->rotation[3] = up.vy;
    matrix->rotation[6] = up.vz;
    matrix->rotation[1] = side.vx;
    matrix->rotation[4] = side.vy;
    matrix->rotation[7] = side.vz;
    matrix->rotation[2] = dir.vx;
    matrix->rotation[5] = dir.vy;
    matrix->rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfUnitRotYXZ(&angles, &rotation);
        MulMatrix0(matrix, &rotation, matrix);
    }
    return 1;
#undef unit
#undef matrix
}

