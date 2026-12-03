#include "sf/recovered.h"

/* iCollisionGobjGetCurrentMoveDir: SYPHON.MAP name; yaw difference between two collision vectors rotated by the object orientation. iCollisionZeroVector (0x8010B4BC, all-zero rodata vector) is an authored name. Ported from SF3 main-b. gcc-2.7.2-psx. */

void iCollisionGobjGetCurrentMoveDir(uint8_t *gobj, uint8_t *out)
{
    typedef struct SfMoveVector {
        int32_t vx, vy, vz, pad;
    } SfMoveVector;
    extern const SfMoveVector iCollisionZeroVector;
    extern int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles);
    extern void EGSGeometry_VectorRotateYXZ(SfMoveVector *angles, SfMoveVector *vector, uint8_t *out);
    SfMoveVector from;
    SfMoveVector to;
    SfMoveVector dir;
    SfMoveVector angles;
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x158);
    int16_t *rot;

    dir = iCollisionZeroVector;
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x18), &from.vx);
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x08), &to.vx);
    dir.vy = (-from.vy + to.vy) & 0xFFF;
    if (dir.vy > 2048)
        dir.vy -= 4096;
    rot = *(int16_t **)(*(uint8_t **)(gobj + 0x08) + 0x0c);
    angles.vx = rot[2];
    angles.vy = rot[5];
    angles.vz = rot[8];
    angles.vy = -angles.vy;
    EGSGeometry_VectorRotateYXZ(&angles, &dir, out);
}
