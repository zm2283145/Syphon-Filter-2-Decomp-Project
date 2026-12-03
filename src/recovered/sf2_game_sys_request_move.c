#include "sf/recovered.h"

void GameSysRequestMove(int request)
{
    extern short gMoveRequestCount;
    extern int gMoveRequests[];
    short count = gMoveRequestCount;
    if (count < 30) {
        gMoveRequestCount = count + 1;
        gMoveRequests[count] = request;
    }
}
