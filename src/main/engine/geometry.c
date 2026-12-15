#include "sf/recovered.h"

int EGSGeometryINT_GetDistancePointToPoint(int *a, int *b, int *distance)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int delta[4];
    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    EGSMath_VectorModulus(delta, distance);
    return 0;
}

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

int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    *distance = sum;
    return 0;
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *left,
                                                const int32_t *right,
                                                int32_t *output)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    *output = x + ((y + z) >> 2);
    return 0;
}

uint32_t EGSGeometry_GetDistancePoint2Plane(const uint32_t *point,
                                           const uint32_t *plane,
                                           uint32_t *output)
{
    uint32_t delta[3];
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    delta[0] = point[0] - plane[0];
    delta[1] = point[1] - plane[1];
    delta[2] = point[2] - plane[2];
    first = (uint32_t)EGSMathFIXMul((int32_t)delta[0], (int32_t)plane[4]);
    second = (uint32_t)EGSMathFIXMul((int32_t)delta[1], (int32_t)plane[5]);
    third = (uint32_t)EGSMathFIXMul((int32_t)delta[2], (int32_t)plane[6]);
    /* Keep both earlier products live through the third call. */
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    *output = first;
    return 0;
}

uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector,
                                                 const uint32_t *normal,
                                                 uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first << 1;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = first;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)(dot << 1));
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)(dot << 1));
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

int32_t EGSGeometry_VectorRotateYXZ(struct SfRotVector { int32_t vx, vy, vz, pad; } *v, struct SfRotVector *angles, struct SfRotVector *out)
{
    typedef struct SfRotVector SfVector;
    typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfMatrix;
    extern void *memset_l(void *dst, int c, unsigned int n) __asm__("memset");
    extern SfMatrix *RotMatrixYXZ_l(SfSVector *r, SfMatrix *m) __asm__("RotMatrixYXZ");
    extern SfVector *ApplyMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyMatrixLV");
    extern SfVector *ApplyTransposeMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyTransposeMatrixLV");
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset_l(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ_l(&rot2, mp);
        ApplyMatrixLV_l(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}

int32_t EGSGeometry_VectorReverseRotateYXZ(struct SfRotVector { int32_t vx, vy, vz, pad; } *v, struct SfRotVector *angles, struct SfRotVector *out)
{
    typedef struct SfRotVector SfVector;
    typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfMatrix;
    extern void *memset_l(void *dst, int c, unsigned int n) __asm__("memset");
    extern SfMatrix *RotMatrixYXZ_l(SfSVector *r, SfMatrix *m) __asm__("RotMatrixYXZ");
    extern SfVector *ApplyMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyMatrixLV");
    extern SfVector *ApplyTransposeMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyTransposeMatrixLV");
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset_l(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ_l(&rot2, mp);
        ApplyTransposeMatrixLV_l(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}

int EGSGeometryINT_VectorGetAngleFromXZPlane(int *vector, int *angle)
{
    extern int SquareRoot0(int value);
    extern int ratan2(int y, int x);
    int length[2];
    int *p = length;

    p[0] = SquareRoot0(vector[0] * vector[0] + vector[2] * vector[2]);
    *angle = -ratan2(vector[1], length[0]);
    return 0;
}

int EGSGeometryFIX_VectorGetAngleFromXZPlane(int *vector, int *angle)
{
    extern void EGSMathFIX_VectorGetXZComponent(int *, int *);
    extern int ratan2(int, int);
    int xz;
    EGSMathFIX_VectorGetXZComponent(vector, &xz);
    *angle = -ratan2(vector[1], xz);
    return 0;
}

int EGSGeometry_VectorGetXZAngleFromZAxis(int *vector, int *angle)
{
    extern int ratan2(int, int);
    *angle = ratan2(vector[0], vector[2]);
    return 0;
}

int EGSGeometry_RotationMatrixToAngleYXZ(short *m, int *angles)
{
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(int *, int *);
    extern void EGSGeometry_VectorReverseRotateYXZ(int *, int *, int *);
    int x[4];
    int y[4];
    int z[4];
    int r[4];
    x[0] = m[0];
    x[1] = m[3];
    x[2] = m[6];
    y[0] = m[1];
    y[1] = m[4];
    y[2] = m[7];
    z[0] = m[2];
    z[1] = m[5];
    z[2] = m[8];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(z, angles);
    if (!z[0] && !z[2])
        angles[1] = 0;
    else
        angles[1] = ratan2(z[0], z[2]);
    r[0] = angles[0];
    r[1] = angles[1];
    r[2] = 0;
    EGSGeometry_VectorReverseRotateYXZ(x, r, x);
    angles[2] = ratan2(x[1], x[0]);
    return 0;
}

int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles)
{
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    angles[1] = ratan2(vector[0], vector[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(vector, angles);
    angles[2] = 0;
    return 0;
}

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

int EGSGeometry_VectorToRotationMatrix(const uint32_t *vector, int *matrix, int flags)
{
    extern void EGSGeometry_UnitVectorToRotationMatrix(uint32_t *, int *, int);
    uint32_t unit[4];
    GTEMath_VectorNormal(vector, unit);
    EGSGeometry_UnitVectorToRotationMatrix(unit, matrix, flags);
    return 1;
}

int EGSGeometry_PointProjectOnPlane(uint32_t *point, uint32_t *plane, int *out)
{
    int v[3];
    int dist;
    int *p = v;
    EGSGeometry_GetDistancePoint2Plane(point, plane, (void *)&dist);
    p[0] = EGSMathFIXMul(plane[4], dist);
    p[1] = EGSMathFIXMul(plane[5], dist);
    p[2] = EGSMathFIXMul(plane[6], dist);
    out[0] = point[0] - v[0];
    out[1] = point[1] - v[1];
    out[2] = point[2] - v[2];
    return 0;
}

uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

/* Bulk sweep round 12: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSGeometry_VectorAlignAlongPlane: Projects a vector onto a plane by removing its component along the plane normal. */
int32_t EGSGeometry_VectorAlignAlongPlane(int32_t *vector, const int32_t *normal,
                                         int32_t *output)
{
    auto inline void scalePlaneNormal(int32_t factor, int32_t *dot,
                                        const int32_t *normal, int32_t *scaled)
    {
        extern int32_t EGSMath_VectorModulus(int32_t *vector, int32_t *length);
        int32_t x = normal[0];
        *dot = factor;
        scaled[0] = EGSMathFIXMul(x, factor);
        scaled[1] = EGSMathFIXMul(normal[1], *dot);
        scaled[2] = EGSMathFIXMul(normal[2], *dot);
    }
    int32_t direction[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t length;
    int32_t factor = EGSMathFIXMul(vector[0], normal[0])
                   + EGSMathFIXMul(vector[1], normal[1])
                   + EGSMathFIXMul(vector[2], normal[2]);

    scalePlaneNormal(factor, &dot, normal, scaled);
    direction[0] = vector[0] - scaled[0];
    direction[1] = vector[1] - scaled[1];
    direction[2] = vector[2] - scaled[2];

    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }

    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
    EGSMath_VectorModulus(vector, &length);
    output[0] = EGSMathFIXMul(direction[0], length);
    output[1] = EGSMathFIXMul(direction[1], length);
    output[2] = EGSMathFIXMul(direction[2], length);
    return 0;
}

int32_t iEGSGeometryINT_PointProjectOnPlaneAlongY(int32_t *point, int32_t *origin, int32_t *e1, int32_t *e2, int32_t *y)
{
    int32_t v[3];
    int32_t e2x = e2[0];
    int32_t e1z = e1[2];
    int32_t dx = point[0] - origin[0];
    int32_t dz = point[2] - origin[2];
    int32_t e1x = e1[0];
    int32_t e2z = e2[2];

    v[2] = e2x * e1z - e2z * e1x;
    v[0] = dz * e2x - dx * e2z;
    v[1] = dx * e1z - dz * e1x;
    if (v[2] != 0) {
        *y = origin[1] + (v[0] * e1[1] + v[1] * e2[1]) / v[2];
        return 1;
    }
    return 0;
}

int32_t iEGSGeometryFIX_PointProjectOnPlaneAlongY(int32_t *point, int32_t *origin, int32_t *e1, int32_t *e2, int32_t *y)
{
    int32_t v[3];
    int32_t e2x = e2[0];
    int32_t e1z = e1[2];
    int32_t dx = point[0] - origin[0];
    int32_t dz = point[2] - origin[2];
    int32_t e1x = e1[0];
    int32_t e2z = e2[2];

    v[2] = EGSMathFIXMul(e2x, e1z) - EGSMathFIXMul(e2z, e1x);
    v[0] = EGSMathFIXMul(dz, e2x) - EGSMathFIXMul(dx, e2z);
    v[1] = EGSMathFIXMul(dx, e1z) - EGSMathFIXMul(dz, e1x);
    if (v[2] != 0) {
        *y = origin[1] + EGSMathFIXDiv(EGSMathFIXMul(v[0], e1[1]) + EGSMathFIXMul(v[1], e2[1]), v[2]);
        return 1;
    }
    return 0;
}

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(void *point_arg, void *face_arg, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { int32_t flags; VECTOR v[3]; } EGSFace;
    extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR *point = point_arg;
    EGSFace *face = face_arg;
    VECTOR *out = out_arg;
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(point, &origin, &e1, &e2, out);
}

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(void *point_arg, void *face_arg, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { int32_t flags; VECTOR v[3]; } EGSFace;
    extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR *point = point_arg;
    EGSFace *face = face_arg;
    VECTOR *out = out_arg;
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR p;
    int32_t t;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    p.vx = point->vy;
    p.vy = point->vz;
    p.vz = point->vx;
    t = origin.vx; origin.vx = origin.vy; origin.vy = origin.vz; origin.vz = t;
    t = e1.vx; e1.vx = e1.vy; e1.vy = e1.vz; e1.vz = t;
    t = e2.vx; e2.vx = e2.vy; e2.vy = e2.vz; e2.vz = t;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(&p, &origin, &e1, &e2, out);
}

/* EGSGeometryINT_PointProjectOnPlaneAlongY: SYPHON.MAP name (ported from the SF3 main-a match) (follows
 * EGSGeometryINT_PointProjectOnFacePlaneAlongZ; 320 bytes in both games). Builds two in-plane edge vectors from the
 * plane normal's dominant axis and projects point onto the plane (origin, normal) with
 * iEGSGeometryINT_PointProjectOnPlaneAlongY (abs via __builtin_abs reproduces the in-place negate). EGSPlane layout and parameter names are guesses. */
uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY(void *point, void *plane, void *out)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { VECTOR origin; VECTOR normal; } EGSPlane; /* layout guess */
    extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR normal;
    int32_t vx, vy, vz;
    int32_t ax, ay, az, m, t;

    origin = ((EGSPlane *)plane)->origin;
    normal = ((EGSPlane *)plane)->normal;
    vy = normal.vy;
    vx = normal.vx;
    vz = normal.vz;
    ay = __builtin_abs(vy);
    ax = __builtin_abs(vx);
    az = __builtin_abs(vz);
    t = ay;
    if (ay < az)
        t = az;
    m = ax;
    if (m < t)
        m = t;
    if (m == ax) {
        e1.vx = -vy;
        e1.vy = vx;
        e1.vz = 0;
        e2.vx = -vz;
        e2.vy = 0;
        e2.vz = vx;
    } else if (m == ay) {
        e1.vx = 0;
        e1.vy = -vz;
        e1.vz = vy;
        e2.vx = vy;
        e2.vy = -vx;
        e2.vz = 0;
    } else {
        e1.vx = vz;
        e1.vy = 0;
        e1.vz = -vx;
        e2.vx = 0;
        e2.vy = vz;
        e2.vz = -vy;
    }
    return iEGSGeometryINT_PointProjectOnPlaneAlongY((VECTOR *)point, &origin, &e1, &e2, (VECTOR *)out);
}

/* EGSGeometryFIX_PointProjectOnPlaneAlongY: SYPHON.MAP name (ported from the SF3 main-a match) (follows the INT version; same 320-byte
 * body calling the fixed-point projection iEGSGeometryFIX_PointProjectOnPlaneAlongY). */
uint8_t EGSGeometryFIX_PointProjectOnPlaneAlongY(void *point, void *plane, void *out)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { VECTOR origin; VECTOR normal; } EGSPlane; /* layout guess */
    extern uint8_t iEGSGeometryFIX_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR normal;
    int32_t vx, vy, vz;
    int32_t ax, ay, az, m, t;

    origin = ((EGSPlane *)plane)->origin;
    normal = ((EGSPlane *)plane)->normal;
    vy = normal.vy;
    vx = normal.vx;
    vz = normal.vz;
    ay = __builtin_abs(vy);
    ax = __builtin_abs(vx);
    az = __builtin_abs(vz);
    t = ay;
    if (ay < az)
        t = az;
    m = ax;
    if (m < t)
        m = t;
    if (m == ax) {
        e1.vx = -vy;
        e1.vy = vx;
        e1.vz = 0;
        e2.vx = -vz;
        e2.vy = 0;
        e2.vz = vx;
    } else if (m == ay) {
        e1.vx = 0;
        e1.vy = -vz;
        e1.vz = vy;
        e2.vx = vy;
        e2.vy = -vx;
        e2.vz = 0;
    } else {
        e1.vx = vz;
        e1.vy = 0;
        e1.vz = -vx;
        e2.vx = 0;
        e2.vy = vz;
        e2.vz = -vy;
    }
    return iEGSGeometryFIX_PointProjectOnPlaneAlongY((VECTOR *)point, &origin, &e1, &e2, (VECTOR *)out);
}

int EGSGeometry_TransformPoint(const uint32_t *point, const uint8_t *matrix, uint32_t *output)
{
    ApplyMatrixLV(matrix, point, output);
    output[0] += *(uint32_t *)(matrix + 20);
    output[1] += *(uint32_t *)(matrix + 24);
    output[2] += *(uint32_t *)(matrix + 28);
    return 0;
}

int EGSGeometry_ReverseTransformPoint(void *point)
{
    extern void sf_reverse_transform_point_80023220(void *point);
    sf_reverse_transform_point_80023220(point);
    return 0;
}

int EGSGeometry_ReverseTransformVector(void *source, void *dest)
{
    extern void sf_reverse_transform_vector_800f6644(void *dest, void *source);
    sf_reverse_transform_vector_800f6644(dest, source);
    return 0;
}

int EGSGeometry_GetBoundingBox(int32_t *points, int count, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    Vec mn;
    Vec mx;
    Vec *p;
    int i;
    int t;

    if (points == 0 || count <= 0 || box == 0) {
        return 1;
    }
    mn = *(Vec *)points;
    mx = *(Vec *)points;
    for (i = 1; i < count; i++) {
        p = (Vec *)points + i;
        t = p->x; if (mn.x < t) t = mn.x; mn.x = t;
        t = p->y; if (mn.y < t) t = mn.y; mn.y = t;
        t = p->z; if (mn.z < t) t = mn.z; mn.z = t;
        t = p->x; if (t < mx.x) t = mx.x; mx.x = t;
        t = p->y; if (t < mx.y) t = mx.y; mx.y = t;
        t = p->z; if (t < mx.z) t = mx.z; mx.z = t;
    }
    ((Vec *)box)[0] = mn;
    ((Vec *)box)[1] = mx;
    return 0;
}

/* EGSGeometry_GetBoxPoints: SYPHON.MAP name. Expands an axis-aligned box (min at +0, max at +16, 4-word vectors)
 * into its 8 corner points (SVECTORs): corner 0 is the min point (transformed by 'matrix' when given), the edge
 * vectors are the columns of the matrix scaled by the box extent (ScaleMatrix) or of a diagonal identity copy, and
 * corner i adds column 0/1/2 to corner i-1 for bits 0/1/2 of i. Returns 1 for a null box or output, else 0. */
int32_t EGSGeometry_GetBoxPoints(int32_t *box, void *points_, void *matrix_)
{
    typedef struct { int16_t vx, vy, vz, pad; } SfBoxPoint;
    typedef struct { int32_t vx, vy, vz, pad; } SfBoxVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfBoxMatrix;
    extern void *ApplyMatrixSV(SfBoxMatrix *m, SfBoxPoint *in, SfBoxPoint *out);
    extern void *ScaleMatrix(SfBoxMatrix *m, SfBoxVec *v);
#define points ((SfBoxPoint *)points_)
#define matrix ((SfBoxMatrix *)matrix_)
    extern SfBoxMatrix gEGSIdentityMatrix;
    SfBoxVec size;
    SfBoxMatrix m;
    SfBoxVec col;
    SfBoxPoint *p;
    int i;

    if (box == 0 || points == 0)
        return 1;
    points[0].vx = box[0];
    points[0].vy = box[1];
    points[0].vz = box[2];
    if (matrix != 0) {
        ApplyMatrixSV(matrix, points, points);
        points[0].vx += matrix->t[0];
        points[0].vy += matrix->t[1];
        points[0].vz += matrix->t[2];
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m = *matrix;
        ScaleMatrix(&m, &size);
    } else {
        m = gEGSIdentityMatrix;
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m.m[0][0] = size.vx;
        m.m[1][1] = size.vy;
        m.m[2][2] = size.vz;
    }
    for (i = 1; i < 8; i++) {
        p = &points[i];
        *p = *points;
        if (i & 1) {
            col.vx = m.m[0][0];
            col.vy = m.m[1][0];
            col.vz = m.m[2][0];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 2) {
            col.vx = m.m[0][1];
            col.vy = m.m[1][1];
            col.vz = m.m[2][1];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 4) {
            col.vx = m.m[0][2];
            col.vy = m.m[1][2];
            col.vz = m.m[2][2];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
    }
    return 0;
#undef points
#undef matrix
}

/* EGSQuatFromYXZ: SYPHON.MAP name (ported from the SF3 main-a match) (544 bytes in both games). Builds a quaternion (12-bit fixed
 * point, q[0..3]) from Y/X/Z Euler angles (ang[0..2], 4096 = full turn) using the half-angle sines and cosines. */
void EGSQuatFromYXZ(int32_t *ang, int32_t *q)
{
    int32_t h0, h1, h2;
    int32_t c0, c1, c2;
    int32_t s0, s1, s2;
    int32_t t1, t2, t3, t4;

    h0 = ang[0] / 2;
    h1 = ang[1] / 2;
    h2 = ang[2] / 2;
    c0 = rcos(h0);
    c1 = rcos(h1);
    c2 = rcos(h2);
    s0 = rsin(h0);
    s1 = rsin(h1);
    s2 = rsin(h2);
    t1 = c1 * c2;
    t2 = s1 * s2;
    t3 = s1 * c2;
    t4 = c1 * s2;
    t1 /= 4096;
    t2 /= 4096;
    t3 /= 4096;
    t4 /= 4096;
    q[0] = c0 * t1 + s0 * t2;
    q[1] = s0 * t1 + c0 * t2;
    q[2] = c0 * t3 - s0 * t4;
    q[3] = c0 * t4 - s0 * t3;
    q[0] /= 4096;
    q[1] /= 4096;
    q[2] /= 4096;
    q[3] /= 4096;
}

void EGSQuatFromAngleAxis(int *angle_axis, int *quat)
{
    int half = angle_axis[0] / 2;
    int c = rcos(half);
    int s = rsin(half);
    quat[0] = c;
    quat[1] = s * angle_axis[1] / 4096;
    quat[2] = s * angle_axis[2] / 4096;
    quat[3] = s * angle_axis[3] / 4096;
}

void EGSQuatToMatrixRot(int32_t *q, int16_t *m)
{
    int32_t x2 = q[1] * 2;
    int32_t y2 = q[2] * 2;
    int32_t z2 = q[3] * 2;
    int32_t xx = q[1] * x2;
    int32_t xy = q[1] * y2;
    int32_t xz = q[1] * z2;
    int32_t yy = q[2] * y2;
    int32_t yz = q[2] * z2;
    int32_t zz = q[3] * z2;
    int32_t wx = q[0] * x2;
    int32_t wy = q[0] * y2;
    int32_t wz = q[0] * z2;

    m[0] = 4096 - (yy + zz) / 4096;
    m[1] = (xy - wz) / 4096;
    m[2] = (xz + wy) / 4096;
    m[3] = (xy + wz) / 4096;
    m[4] = 4096 - (xx + zz) / 4096;
    m[5] = (yz - wx) / 4096;
    m[6] = (xz - wy) / 4096;
    m[7] = (yz + wx) / 4096;
    m[8] = 4096 - (xx + yy) / 4096;
}

void sf_func_80029194(uint8_t *s, int32_t *a, int32_t *b) {
    typedef struct { int32_t x, y, z, w; } Quat;
    typedef struct { Quat q0; Quat q1; int32_t angle; int32_t sn; int32_t flags; Quat ref; } Slerp;
    extern int32_t EGSMathArccos(int32_t);
    extern int rsin(int);
    Slerp *sl = (Slerp *)s;
    int32_t dot;
    int32_t d0;
    int32_t d1;
    uint8_t neg;

    sl->q0 = *(Quat *)a;
    sl->q1 = *(Quat *)b;
    neg = 0;
    dot = (a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]) / 4096;
    if (sl->flags & 2) {
        d0 = (a[0] * sl->ref.x + a[1] * sl->ref.y + a[2] * sl->ref.z + a[3] * sl->ref.w) / 4096;
        d1 = (b[0] * sl->ref.x + b[1] * sl->ref.y + b[2] * sl->ref.z + b[3] * sl->ref.w) / 4096;
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0)) {
            neg = 1;
        }
    } else if (dot < 0) {
        neg = 1;
    }
    if (neg) {
        dot = -dot;
        sl->q1.x = -sl->q1.x;
        sl->q1.y = -sl->q1.y;
        sl->q1.z = -sl->q1.z;
        sl->q1.w = -sl->q1.w;
    }
    if (dot < 0xFD8 && (sl->sn = rsin(sl->angle = EGSMathArccos(dot))) != 0) {
        sl->flags |= 1;
    } else {
        sl->flags &= ~1;
    }
}

/* EGSQuatSlerp: SYPHON.MAP name (ported from the SF3 main-a match) (516 bytes in both games). Interpolates between the two quaternions
 * of a slerp record (q0 at +0, q1 at +16, angle +32, sin(angle) +36, flags +40, t +60; 12-bit fixed point): a true
 * slerp when flag bit 0 is set, otherwise a linear blend. Writes the result to 'out'. */
void EGSQuatSlerp(void *r_, int32_t *out)
{
    typedef struct { int32_t q0[4]; int32_t q1[4]; int32_t ang; int32_t sn; int32_t flags; int32_t pad[4]; int32_t t; } SlerpRec;
    SlerpRec *r = r_;
    int32_t *s = r->q0;
    int32_t *q1 = r->q1;
    int32_t ang = r->ang;
    int32_t sn = r->sn;
    int32_t t = r->t;
    int32_t a;
    int32_t b;

    if (r->flags & 1) {
        a = (rsin((4096 - t) * ang / 4096) << 12) / sn;
        b = (rsin(t * ang / 4096) << 12) / sn;
    } else {
        a = 4096 - t;
        b = t;
    }
    out[0] = (a * s[0] + b * q1[0]) / 4096;
    out[1] = (a * s[1] + b * q1[1]) / 4096;
    out[2] = (a * s[2] + b * q1[2]) / 4096;
    out[3] = (a * s[3] + b * q1[3]) / 4096;
}

extern int32_t SquareRoot12(int32_t value);
extern int32_t ratan2(int32_t first, int32_t second);
int32_t EGSMathArccos(int32_t value)
{
    int32_t square = (int32_t)SF_LINEAR_PRODUCT(value, value);
    return ratan2(SquareRoot12(0x1000 - square / 0x1000), value);
}
