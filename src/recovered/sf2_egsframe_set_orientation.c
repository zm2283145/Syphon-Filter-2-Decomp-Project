#include "sf/recovered.h"

/* EGSFrameSetOrientation: SYPHON.MAP name (ported from the SF3 main-a match). Builds a rotation matrix whose third column is the unit direction, first
 * column the horizontal perpendicular (z, 0, -x) (or +Z when vertical) and second their cross product, applies an
 * optional roll about Z (RotMatrixYXZ through a by-value SVECTOR helper) and sets it as the frame's rotation
 * (EGSFrameSetRotationMatrix). Returns 1 for a null frame/direction or a zero vector.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. The compound literal zero-fills its
 * temporary with memset. */
typedef struct { int32_t vx, vy, vz, pad; } SfOrientVec; typedef struct { int16_t vx, vy, vz, pad; } SfOrientAngles; typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfOrientMatrix; extern void *RotMatrixYXZ(SfOrientAngles *r, SfOrientMatrix *m); extern void OuterProduct12(void *a, void *b, void *c); extern void *MulMatrix0(void *a, void *b, void *c); extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, SfOrientMatrix *m); static inline void sfOrientRotYXZ(SfOrientVec *a, SfOrientMatrix *m) { SfOrientAngles rot; rot = (SfOrientAngles){ a->vx, a->vy, a->vz }; RotMatrixYXZ(&rot, m); } int32_t EGSFrameSetOrientation(void *frame, void *relative, SfOrientVec *direction, int32_t roll)
{
    SfOrientVec up;
    SfOrientVec side;
    SfOrientVec dir;
    SfOrientMatrix m;
    SfOrientMatrix rotation;
    SfOrientVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)&dir);
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t *)&up, (uint32_t *)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfOrientRotYXZ(&angles, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}
