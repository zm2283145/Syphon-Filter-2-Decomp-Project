#include "sf/recovered.h"

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    extern int32_t gFaceListPreparedCount;
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void iFaceListRevert(SfAddress);
    if (gFaceListPreparedCount != 0) {
        if (--gFaceListPreparedCount <= 0) {
            iFaceListRevert(gPlayerInfo[0]);
            if (gMultiPlayerFlag_far[0] != 0)
                iFaceListRevert(gPlayerInfo[0x157]);
        }
    }
}

void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    extern int32_t gFaceListPreparedCount;
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void iFaceListCollectGameObjectPolys(SfAddress);
    extern void iFaceListPrepare(SfAddress);
    if (gFaceListPreparedCount++ <= 0) {
        if (collect) {
            iFaceListCollectGameObjectPolys(gPlayerInfo[0]);
            if (gMultiPlayerFlag_far[0] != 0)
                iFaceListCollectGameObjectPolys(gPlayerInfo[0x157]);
        }
        iFaceListPrepare(gPlayerInfo[0]);
        if (gMultiPlayerFlag_far[0] != 0)
            iFaceListPrepare(gPlayerInfo[0x157]);
    }
}
