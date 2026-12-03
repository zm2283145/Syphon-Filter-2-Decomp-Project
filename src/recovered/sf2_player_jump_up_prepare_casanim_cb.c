#include "sf/recovered.h"

void PlayerJumpUpPrepareCASAnimCB(short id, int a, int b)
{
    extern void FriendlyGobjEdgeProcess(SfAddress, int, int);
    extern void PlayerFootCASAnimCB(int, int, int);
    SfAddress gobj;
    if (id >= 0 && (gobj = gGobjArray[id]) != 0) {
        FriendlyGobjEdgeProcess(gobj, 6, 1);
        PlayerFootCASAnimCB(id, a, b);
    }
}
