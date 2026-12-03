#include "sf/recovered.h"

/* iCollisionGobjUpdateDetectorsInfo: SYPHON.MAP name by position (SF2 0x8008A940, same size and callees
 * EGSFrameTransformPoint, MovementBasicInfoUpdateCurrent, MovementBasicInfoUpdate, EGSMath_VectorModulus,
 * EGSMathINT_VectorScaleToLength). Moves the collision detectors (collision work +0x120 main, +0x130 root,
 * +0x134 list linked through +0x16C) to their skeleton frame points relative to the object position; for
 * detector kind 3 the main detector's movement is clamped to 16 units. mCollisionDetectorOffset (SF2 rdata 0x8010AA60,
 * the zero offset added to frame points) is an authored name (port of SF3 main-b). Always returns 1. */

int32_t iCollisionGobjUpdateDetectorsInfo(uint8_t *gobj)
{
    extern const SfDetVec mCollisionDetectorOffset;
    extern void EGSMath_VectorModulus(SfDetVec *vector, int32_t *modulus);
    extern void EGSMathINT_VectorScaleToLength(int32_t *vector, int32_t length, SfDetVec *output);
    SfDetVec position;
    SfDetVec offset;
    SfDetVec point;
    SfDetVec target;
    SfDetVec move;
    int32_t length;
    uint8_t *info;
    uint8_t *det;

    offset = mCollisionDetectorOffset;
    info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);
    position = **(SfDetVec **)(gobj + 12);
    det = *(uint8_t **)(info + 288);
    if (det != 0) {
        EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)det, 0, (uint32_t *)&point);
        target.x = point.x - position.x;
        target.y = point.y - position.y;
        target.z = point.z - position.z;
        target.x += offset.x;
        target.y += offset.y;
        target.z += offset.z;
        MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
        MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        if (**(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) == 3) {
            move.x = *(int32_t *)(det + 112) - *(int32_t *)(det + 48);
            move.y = *(int32_t *)(det + 116) - *(int32_t *)(det + 52);
            move.z = *(int32_t *)(det + 120) - *(int32_t *)(det + 56);
            EGSMath_VectorModulus(&move, &length);
            if (length >= 17) {
                EGSMathINT_VectorScaleToLength((int32_t *)(det + 128), 16, &move);
            }
            target.x = *(int32_t *)(det + 48) + move.x;
            target.y = *(int32_t *)(det + 52) + move.y;
            target.z = *(int32_t *)(det + 56) + move.z;
            MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        }
    }
    det = *(uint8_t **)(info + 304);
    if (det != 0) {
        EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, (uint32_t *)&point);
        target.x = point.x - position.x;
        target.y = point.y - position.y;
        target.z = point.z - position.z;
        MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
        MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
    }
    for (det = *(uint8_t **)(info + 308); det != 0; det = *(uint8_t **)(det + 364)) {
        if (det != *(uint8_t **)(info + 288)) {
            EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)det, 0, (uint32_t *)&point);
            target.x = point.x - position.x;
            target.y = point.y - position.y;
            target.z = point.z - position.z;
            target.x += offset.x;
            target.y += offset.y;
            target.z += offset.z;
            MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
            MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        }
    }
    return 1;
}