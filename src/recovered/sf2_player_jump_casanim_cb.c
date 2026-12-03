#include "sf/recovered.h"

void PlayerJumpCASAnimCB(short id, int a, int b)
{
    extern void FriendlyGobjEdgeProcess(SfAddress, int, int);
    extern void iPlayerRegisterPushForce(SfAddress, int, int);
    SfAddress gobj = gGobjArray[id];
    FriendlyGobjEdgeProcess(gobj, 6, 1);
    iPlayerRegisterPushForce(gobj, a, b);
}
