#include "sf/recovered.h"

/* iShadowAddIfSlotAvailable (SYPHON.MAP name by position: the MAP routine between iShadowRemove and ShadowProcess;
 * ShadowProcess calls it once per player with a running slot count). Sets up the world-to-screen transform, offers
 * every gobj on mShadowRequestList to iShadowAdd while fewer than 6 of the mShadowPool slots are used, then runs the
 * build stage (retail 0x800AEEF8, authored name iShadowBuildSlot, mode 4) for each slot filled by this call. The
 * retail body (276 bytes) is larger than the prototype's (124). */

void iShadowAddIfSlotAvailable(SfAddress camera, int32_t *slot)
{
    typedef struct SfShadow60 {
        SfAddress gobj_00;
        uint8_t opaque_04[56];
    } SfShadow60;
    typedef struct SfShadowRequest {
        SfAddress gobj_00;
        SfAddress prev_04;
        struct SfShadowRequest *next_08;
    } SfShadowRequest;
    extern SfShadow60 mShadowPool[];
    extern SfShadowRequest *mShadowRequestList;
    extern void EGSDisplaySetupTransformWorldToScreen(void);
    extern uint8_t iShadowAdd(SfAddress camera, SfAddress gobj, SfShadow60 *shadow);
    extern void iShadowBuildSlot(SfAddress camera, SfAddress gobj, SfShadow60 *shadow, int32_t mode);
    SfShadowRequest *req;
    int32_t i;
    int32_t first = *slot;

    EGSDisplaySetupTransformWorldToScreen();
    for (req = mShadowRequestList; req; req = req->next_08) {
        if (*slot < 6 && iShadowAdd(camera, req->gobj_00, &mShadowPool[*slot]))
            (*slot)++;
    }
    for (i = first; i < *slot; i++) {
        SfShadow60 *sh = &mShadowPool[i];
        iShadowBuildSlot(camera, sh->gobj_00, sh, 4);
    }
}
