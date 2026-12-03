#include "sf/recovered.h"

/* iEdgeListUpdateMovingEdgePositions: SYPHON.MAP name (retail 0x800B9AA8, 256 bytes, gcc-2.7.2-psx).
   For every edge owned by a moving game object, re-transforms its two local end points into world
   space, recomputes the direction and the XZ normal (-dz, 0, dx), and normalises it. Edge layout
   partial (authored field names). */

void iEdgeListUpdateMovingEdgePositions(uint8_t *edges)
{
    typedef struct SfMeEdge {
        int32_t p0[4];
        int32_t p1[4];
        int32_t dir[4];
        int32_t normal[4];
        uint8_t pad_40[8];
        int32_t local0[4];
        int32_t local1[4];
        uint8_t *owner_68;
    } SfMeEdge;
    SfMeEdge *edge;
    const SfFrame *frame;
    int32_t i;

    for (i = 0; i < *(int32_t *)(edges + 0x48); i++) {
        edge = ((SfMeEdge **)(edges + 0x4c))[i];
        if (edge->owner_68) {
            frame = *(const SfFrame **)(*(uint8_t **)(edge->owner_68 + 8) + 12);
            EGSFrameTransformPoint((uint32_t *)edge->local0, frame, 0, (uint32_t *)edge->p0);
            EGSFrameTransformPoint((uint32_t *)edge->local1, frame, 0, (uint32_t *)edge->p1);
            edge->normal[1] = 0;
            edge->dir[0] = edge->p1[0] - edge->p0[0];
            edge->dir[1] = edge->p1[1] - edge->p0[1];
            edge->normal[0] = -(edge->dir[2] = edge->p1[2] - edge->p0[2]);
            edge->normal[2] = edge->dir[0];
            GTEMath_VectorNormal((uint32_t *)edge->normal, (uint32_t *)edge->normal);
        }
    }
}


