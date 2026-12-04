#include "sf/recovered.h"

/* iShadowRemove: SF3 counterpart of the SF2 prototype SYPHON.MAP iShadowRemove (called by ShadowProcess for each of the 6 mShadowPool entries; deletes the shadow's display poly with EGSDisplayDeletePoly). Formerly guessed as PolyOwnerDeletePolys. Compiled with gcc-2.7.2-psx. */

void iShadowRemove(void *shadow)
{
    typedef struct SfPolyRec48 {
        int32_t active_00;
        uint8_t opaque_04[44];
    } SfPolyRec48;

    typedef struct SfPolyOwner {
        uint8_t opaque_00[4];
        SfPolyRec48 recs_04[1];
        void *poly_34;
    } SfPolyOwner;
    SfPolyOwner *owner = shadow;
    int32_t i;
    for (i = 0; i < 1; i++) {
        if (owner->recs_04[i].active_00) {
            if (owner->poly_34)
                EGSDisplayDeletePoly(owner->poly_34, &owner->recs_04[i]);
            owner->poly_34 = 0;
        }
    }
}