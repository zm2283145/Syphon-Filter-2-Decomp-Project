#include "sf/recovered.h"

void GameSysClearMoveRequests(void)
{
    extern short gMoveRequestCount;
    extern short gPrevMoveRequestCount;
    extern int gMoveRequests[];
    extern int gPrevMoveRequests[];
    short i;
    short count = gMoveRequestCount;
    for (i = 0; i < count; i++)
        gPrevMoveRequests[i] = gMoveRequests[i];
    gPrevMoveRequestCount = gMoveRequestCount;
    gMoveRequestCount = 0;
}
