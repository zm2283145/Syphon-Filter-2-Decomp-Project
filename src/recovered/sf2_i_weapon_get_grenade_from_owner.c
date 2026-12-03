#include "sf/recovered.h"

int iWeaponGetGrenadeFromOwner(char *owner)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern int npcFindGrenade(char *);
    if (owner == gPlayerInfo[0].gobj || owner == gPlayerInfo[1].gobj)
        return *(int *)(*(char **)(owner + 0x20) + 0x18);
    return npcFindGrenade(owner);
}
