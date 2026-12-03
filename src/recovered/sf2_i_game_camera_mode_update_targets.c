#include "sf/recovered.h"

int iGameCameraModeUpdateTargets(uint8_t *cam)
{
    typedef struct { int32_t w[4]; } Vec4;
    typedef struct {
        int32_t value;
        int32_t *valuePtr;
        Vec4 vec;
        int32_t *vecPtr;
        Vec4 mask;
    } MoveInfo;
    typedef struct { Vec4 vec; Vec4 mask; } Target;
    Target t;
    extern void iGameCameraCut(uint8_t *cam);
    extern void iGameCameraNoCut(uint8_t *cam);
    extern void iGameCameraUpdateTargetCollisionOffset(uint8_t *cam);
    extern int32_t CameraSetMoveValue(void *value, void *aux, uint32_t word, MoveInfo *move);
    uint8_t *info;
    MoveInfo *move;
    /* authored helper name: the original reads the primary frame's target through an inline helper
     * that fills the caller's Target by pointer (that is what forces the reload of cam+164 below). */
    inline void iGetTarget(uint8_t *c, Target *p)
    {
        uint8_t *f = *(uint8_t **)(c + 164);
        if (*(int32_t *)(f + 1300) == 0) {
            p->vec.w[0] = *(int32_t *)(f + 1356);
        } else {
            p->vec = *(Vec4 *)(f + 1356);
        }
    }

    if (cam[4762] != 0) {
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraCut, cam);
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
        iGetTarget(cam, &t);
        t.mask.w[0] = 1;
        t.mask.w[1] = 1;
        t.mask.w[2] = 1;
        move = (MoveInfo *)(cam + 168);
        move->vec = t.vec;
        move->mask = t.mask;
        info = *(uint8_t **)(cam + 164);
        CameraSetMoveValue(info + 1308, 0, *(uint32_t *)(info + 1300), (MoveInfo *)(cam + 168));
        *(int32_t *)(info + 1324) = 0;
        *(int32_t *)(info + 1328) = 0;
        *(int32_t *)(info + 1332) = 0;
        *(int32_t *)(info + 1340) = 0;
        *(int32_t *)(info + 1344) = 0;
        *(int32_t *)(info + 1348) = 0;
    } else {
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraNoCut, cam);
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
    }
    if (*(int32_t *)(cam + 5276) != 0) {
        if (*(int32_t *)(cam + 5276) > 0)
            *(int32_t *)(cam + 5276) -= 1;
    }
    cam[4763] = cam[4762];
    cam[4762] = 0;
    cam[312] = 0;
    return 1;
}
