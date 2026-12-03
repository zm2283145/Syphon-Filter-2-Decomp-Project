#include "sf/recovered.h"

/* iAnimateFrameRestoreLocalMatrix (SYPHON.MAP; EGSFrameSetRotationMatrixParent, EGSFrameSetPositionParent). Takes the
 * frame's local matrix (frame+0x20) mirrored through the Y axis; if its rotation still equals the saved one the
 * current rotation is re-applied to the frame, otherwise the mirrored rotation becomes the current one. Each
 * translation component that still equals the saved one is replaced by the current one (and the frame position
 * reset); the result becomes the current translation. Local names are authored. */

void iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfLosMatrix *saved, SfLosMatrix *current)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    extern void EGSFrameSetRotationMatrixParent(uint8_t *frame, SfLosMatrix *matrix);
    extern void EGSFrameSetPositionParent(uint8_t *frame, int32_t *position);
    SfLosMatrix m;
    VECTOR pos;
    VECTOR savedPos;
    VECTOR currentPos;

    m = **(SfLosMatrix **)(frame + 0x20);
    m.m[0][0] = m.m[0][0];
    m.m[0][1] = -m.m[0][1];
    m.m[0][2] = m.m[0][2];
    m.m[1][0] = -m.m[1][0];
    m.m[1][1] = m.m[1][1];
    m.m[1][2] = -m.m[1][2];
    m.m[2][0] = m.m[2][0];
    m.m[2][1] = -m.m[2][1];
    m.m[2][2] = m.m[2][2];
    m.t[0] = m.t[0];
    m.t[1] = -m.t[1];
    m.t[2] = m.t[2];
    if (*(int32_t *)&m.m[0][0] == *(int32_t *)&saved->m[0][0] && *(int32_t *)&m.m[0][2] == *(int32_t *)&saved->m[0][2] &&
        *(int32_t *)&m.m[1][1] == *(int32_t *)&saved->m[1][1] && *(int32_t *)&m.m[2][0] == *(int32_t *)&saved->m[2][0] &&
        m.m[2][2] == saved->m[2][2]) {
        EGSFrameSetRotationMatrixParent(frame, current);
    } else {
        current->m[0][0] = m.m[0][0];
        current->m[0][1] = m.m[0][1];
        current->m[0][2] = m.m[0][2];
        current->m[1][0] = m.m[1][0];
        current->m[1][1] = m.m[1][1];
        current->m[1][2] = m.m[1][2];
        current->m[2][0] = m.m[2][0];
        current->m[2][1] = m.m[2][1];
        current->m[2][2] = m.m[2][2];
    }
    pos.vx = m.t[0];
    pos.vy = m.t[1];
    pos.vz = m.t[2];
    savedPos.vx = saved->t[0];
    savedPos.vy = saved->t[1];
    savedPos.vz = saved->t[2];
    currentPos.vx = current->t[0];
    currentPos.vy = current->t[1];
    currentPos.vz = current->t[2];
    if (pos.vx == savedPos.vx || pos.vy == savedPos.vy || pos.vz == savedPos.vz) {
        if (pos.vx == savedPos.vx) pos.vx = currentPos.vx;
        if (pos.vy == savedPos.vy) pos.vy = currentPos.vy;
        if (pos.vz == savedPos.vz) pos.vz = currentPos.vz;
        EGSFrameSetPositionParent(frame, &pos.vx);
    }
    current->t[0] = pos.vx;
    current->t[1] = pos.vy;
    current->t[2] = pos.vz;
}