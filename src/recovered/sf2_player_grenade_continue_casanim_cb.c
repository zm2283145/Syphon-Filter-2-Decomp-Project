#include "sf/recovered.h"

void PlayerGrenadeContinueCASAnimCB(short id)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    char *gobj = (char *)gGobjArray[id];
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        *(unsigned int *)(*(char **)(gobj + 0x20) + 0x34) |= 0x10;
}
