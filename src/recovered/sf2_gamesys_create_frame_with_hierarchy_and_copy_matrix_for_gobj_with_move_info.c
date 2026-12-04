#include "sf/recovered.h"

/* GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX and ..._FOR_GOBJ_WITH_MOVE_INFO: SYPHON.MAP names (SF2
 * 0x8002CB5C / 0x8002CC94; SF3 drops SF2's EGSDebugAssert calls). Re-create a frame linked under 'parent' while keeping
 * the old frame's matrix with the Y axis flipped (odd matrix elements and translation Y negated), then update the
 * hierarchy. The gobj variant works on the move info's frame (+12) and re-attaches the gobj to its parent frame. */
void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress parent)
{
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfFrameMatrix;
    extern void EGSFrameCreateWithNode(SfAddress *frame, SfAddress parent);
    extern void EGSFrameSetMatrix(SfAddress frame, int32_t mode, SfFrameMatrix *matrix);
    extern void EGSFrameUpdateHierarchy(SfAddress frame);
    extern void MovementGobjAttachToParentFrame(uint8_t *gobj, SfAddress parent);
    SfFrameMatrix m;
    SfFrameMatrix *src;
    uint8_t *move = *(uint8_t **)(gobj + 8);
    SfAddress *frame = (SfAddress *)(move + 12);

    if ((src = (SfFrameMatrix *)*frame) != 0) {
        m.m[0] = src->m[0];
        m.m[1] = -src->m[1];
        m.m[2] = src->m[2];
        m.m[3] = -src->m[3];
        m.m[4] = src->m[4];
        m.m[5] = -src->m[5];
        m.m[6] = src->m[6];
        m.m[7] = -src->m[7];
        m.m[8] = src->m[8];
        m.t[0] = src->t[0];
        m.t[1] = -src->t[1];
        m.t[2] = src->t[2];
        EGSFrameCreateWithNode(frame, 0);
        EGSFrameSetMatrix(*frame, 0, &m);
        MovementGobjAttachToParentFrame(gobj, parent);
        EGSFrameUpdateHierarchy(*frame);
    }
}