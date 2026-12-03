#include "sf/recovered.h"

void npcTeleportToPoint(char *npc, int point)
{
    extern void npcMovementGobjSetPathEndPoints(char *, int, int, int);
    unsigned char *info = *(unsigned char **)(npc + 0x1c);
    info[0x12] = point;
    if (*(unsigned int *)info & 0x80) {
        npcMovementGobjSetPathEndPoints(npc, point, point, 1);
        if (*(unsigned int *)info & 0x100)
            *(unsigned int *)(info + 4) |= 0x2000;
        *(int *)(*(char **)(*(char **)(npc + 0x1c) + 8) + 0x10) = 0;
        *(int *)(*(char **)(*(char **)(npc + 0x1c) + 8) + 0x18) = 0;
    }
}
