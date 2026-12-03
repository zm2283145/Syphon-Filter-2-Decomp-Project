#include "sf/recovered.h"

/* iFriendlyGobjEdgeObjectIsMoving (retail 0x800BDCCC, 140 bytes): AUTHORED name (as in SF3 main-b).
   The prototype SYPHON.MAP has no symbol for this helper; it lies inside the prototype's
   FriendlyGobjEdgeProcess range, and the real FriendlyGobjEdgeProcess (retail 0x800BDD58) calls it.
   Returns 1 when the gobj's type-7 edge object moves faster than 0x8000. */
int32_t iFriendlyGobjEdgeObjectIsMoving(uint8_t *gobj)
{
    typedef struct { int32_t v[4]; } SfVec4;
    extern void EGSMath_VectorModulus(SfVec4 *, int32_t *);
    uint8_t *edge = *(uint8_t **)(gobj + 0x68);
    uint8_t *p;
    SfVec4 v;
    int32_t len;
    if (edge != 0 && edge[0x26] == 7) {
        p = *(uint8_t **)(edge + 0xC);
        if (p == 0)
            return 0;
        v = *(SfVec4 *)(p + 0x20);
        EGSMath_VectorModulus(&v, &len);
        if (len > 0x8000)
            return 1;
    }
    return 0;
}
