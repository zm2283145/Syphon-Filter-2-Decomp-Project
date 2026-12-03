#include "sf/recovered.h"

void NPCShoot(char *npc)
{
    extern void doShootingLogic(char *, int);
    if (**(int **)(npc + 0x1c) & 0x40)
        doShootingLogic(npc, 0);
}
