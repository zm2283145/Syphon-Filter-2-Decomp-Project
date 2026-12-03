#include "sf/recovered.h"

void PlayerExitSniperMode(void)
{
    extern struct { short *gobj; char pad[0x200]; int sniper; char pad2[0x354]; } gPlayerInfo[];
    extern void CASRequestAction(int, int);
    if (gPlayerInfo[0].sniper)
        CASRequestAction(gPlayerInfo[0].gobj[1], 14);
    if (gMultiPlayerFlag && gPlayerInfo[1].sniper)
        CASRequestAction(gPlayerInfo[1].gobj[1], 14);
}
