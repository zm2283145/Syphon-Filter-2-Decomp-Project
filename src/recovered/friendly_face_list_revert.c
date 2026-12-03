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
