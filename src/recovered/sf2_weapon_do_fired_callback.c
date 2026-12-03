#include "sf/recovered.h"

void WeaponDoFiredCallback(int weapon, int shooter)
{
    extern short gSneakFailObjID;
    if (gSneakFailObjID != -1)
        SysPostMessage(6, 5, weapon, gSneakFailObjID, shooter, 0, 0, 0);
}
