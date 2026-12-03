#include "sf/recovered.h"

void MovementGobjRequestTeleport(int gobj, int *request)
{
    struct request60 { int w[15]; };
    extern unsigned int mMovementTeleportRequestCount;
    extern struct request60 mMovementTeleportRequestList[];
    unsigned int count = mMovementTeleportRequestCount;
    if (count < 4) {
        request[0] = gobj;
        mMovementTeleportRequestList[count] = *(struct request60 *)request;
        mMovementTeleportRequestCount++;
    }
}
