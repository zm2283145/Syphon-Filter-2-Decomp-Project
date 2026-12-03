#include "sf/recovered.h"

int npcGetGrenadeDestination(unsigned char *npc, int *pos)
{
    extern struct grenade_dest { int x, y, z; int time; } npcGrenadeDestinationPos[];
    struct grenade_dest *dest = &npcGrenadeDestinationPos[npc[0x25]];
    pos[0] = dest->x;
    pos[1] = dest->y;
    pos[2] = dest->z;
    return dest->time;
}
