#include "sf/recovered.h"

void npcForceReload(short *npc)
{
    extern void CASRequestAction(int, int);
    if (*(int *)(*(char **)(*(char **)(npc + 6) + 0x158) + 0x38) == 6) {
        *(int *)(*(char **)(*(char **)(npc + 14) + 8) + 0x30) = 62;
        *(*(char **)(*(char **)(npc + 14) + 8) + 0x34) = 20;
        CASRequestAction(npc[1], 62);
    }
}
