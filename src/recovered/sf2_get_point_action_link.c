#include "sf/recovered.h"

void getPointActionLink(int npc, char *action)
{
    extern void npcFindPathPointLink(int, int, int, int);
    npcFindPathPointLink(npc, *(unsigned char *)(*(char **)(action + 0x1c) + 0x12), 2, 2);
}
