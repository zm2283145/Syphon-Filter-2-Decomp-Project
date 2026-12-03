#include "sf/recovered.h"

void npcFreeGrenade(int npc)
{
    extern unsigned char *npcFindGrenade(int);
    extern short npcGrenadeThrowerID[];
    unsigned char *grenade = npcFindGrenade(npc);
    if (grenade)
        npcGrenadeThrowerID[grenade[0x25]] = -1;
}
