#include "sf/recovered.h"

void OBJ_CAT_0448(uint8_t *obj)
{
    typedef struct {
        int32_t x, y, z, pad;
    } CatVector;
#define MOTION(obj) (*(uint8_t * volatile *)((obj) + 12))
/* Retail reads and stores the first component even when adding zero. */
#define ACCEL(obj, axis) (*(volatile int32_t *)(MOTION(obj) + 0xf0 + (axis) * 4))
#define ACCEL_Z(obj) (*(int32_t *)(MOTION(obj) + 0xf8))
    extern int32_t PathGetVelocity(uint8_t *);
    extern void PathGetPoint(uint8_t *, int32_t, CatVector *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void MatrixNormal_0(uint8_t *, uint8_t *);
    extern void MovementRemoveGobj(uint8_t *);
    uint8_t *motion = MOTION(obj);
    uint8_t finished;
    CatVector pathPoint;
    CatVector spin;
    CatVector acceleration;
    int32_t phase;

    if (!motion)
        return;

    phase = obj[1] & 7;
    finished = 0;
    if (phase == 1) {
        int32_t peak;
        obj[0]++;
        peak = (obj[1] & 0x80) ? PathGetVelocity(obj) : 13;
        if (obj[0] >= peak) {
            register int32_t height __asm__("$2");
            ObjectRemoveAndIgnoreBulletHoles(obj);
            obj[1] = (obj[1] & ~7) | 2;
            pathPoint.y = 0;
            pathPoint.x = 0;
            pathPoint.z = 0x16c16;
            __asm__ volatile ("" : : "m"(pathPoint) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += pathPoint.y;
            ACCEL_Z(obj) += pathPoint.z;
            PathGetPoint(obj, 1, &pathPoint);
            height = pathPoint.y;
            __asm__ ("" : "=r"(height) : "0"(height));
            *(int32_t *)(obj + 4) = height;
            *(int16_t *)(MOTION(obj) + 0x106) = height;
        } else if (obj[0] & 1) {
            spin.z = (obj[0] & 2) ? -326223 : 326223;
            spin.y = 0;
            spin.x = 0;
            __asm__ volatile ("" : : "m"(spin) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += spin.y;
            ACCEL_Z(obj) += spin.z;
        }
    } else if (phase == 2 && *(int32_t *)(motion + 4) < *(int16_t *)(motion + 0x106) + 75) {
        pathPoint = *(CatVector *)(motion + 0x30);
        spin = *(CatVector *)(MOTION(obj) + 0xb0);
        __asm__ volatile ("" : : "m"(pathPoint), "m"(spin) : "memory");
        if ((uint32_t)pathPoint.y <= 10000 && spin.z == 0) {
            obj[1] = (obj[1] & ~7) | 3;
            acceleration.y = 0;
            acceleration.x = 0;
            acceleration.z = -932067;
            __asm__ volatile ("" : : "m"(acceleration) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += acceleration.y;
            ACCEL_Z(obj) += acceleration.z;
            SysPlaySong(0, 16, obj, 0);
        }
    } else if ((obj[1] & 7) == 3 && (uint8_t)movementGobjIsStopMoving(obj)) {
        uint8_t *frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 12);
        finished = 1;
        *(int16_t *)(frame + 2) = 0;
        *(int16_t *)(frame + 14) = 0;
        *(int16_t *)(frame + 6) = 0;
        *(int16_t *)(frame + 10) = 0;
        MatrixNormal_0(frame, frame);
        obj[0x24] |= 0x80;
        MovementRemoveGobj(obj);
        obj[1] = (obj[1] & ~7) | 4;
        *(int16_t *)(*(uint8_t **)(obj + 24) + 8) = -1;
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(obj + 2) | 0x150000, 0, 0, 0);
    }

    if (!finished) {
        int16_t id = *(int16_t *)(obj + 2);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
#undef ACCEL
#undef ACCEL_Z
#undef MOTION
}
