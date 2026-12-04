#include "sf/recovered.h"

/* ShadowProcess: SF2 port of the SF3 main-b source; SYPHON.MAP SYPHON.MAP ShadowProcess (same call shape: remove all 6 mShadowPool shadows, add the player shadows through iShadowAddIfSlotAvailable, second player when gMultiPlayerFlag, then EGSListFlush(&mShadowRequestList)); SF3 body is shorter (180 vs 220 bytes), callee names from the SF2 MAP by the same correspondence. */

void ShadowProcess(void)
{
    typedef struct SfShadow60 {
        uint8_t opaque_00[60];
    } SfShadow60;

    extern SfShadow60 mShadowPool[];

    extern uint8_t gPlayerInfo[];

    extern uint8_t gMultiPlayerFlag_far[];

    extern SfAddress mShadowRequestList;

    extern void iShadowRemove(SfShadow60 *shadow);

    extern void iShadowAddIfSlotAvailable(SfAddress gobj, int32_t *slot);
    int32_t i;
    SfAddress gobj;

    for (i = 0; i < 6; i++)
        iShadowRemove(&mShadowPool[i]);
    gobj = **(SfAddress **)(gPlayerInfo + 0xE0);
    i = 0;
    iShadowAddIfSlotAvailable(gobj, &i);
    if (gMultiPlayerFlag_far[0])
        iShadowAddIfSlotAvailable(**(SfAddress **)(gPlayerInfo + 0x55C + 0xE0), &i);
    EGSListFlush(&mShadowRequestList);
}