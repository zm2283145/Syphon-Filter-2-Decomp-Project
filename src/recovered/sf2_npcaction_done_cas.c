#include "sf/recovered.h"

void NPCActionDoneCAS(short id, int action)
{
    char *npc = *(char **)(gGobjArray[id] + 0x1c);
    if (npc && (*(int *)npc & 0x80)) {
        char *info = *(char **)(npc + 8);
        if (*(int *)(info + 0x30) == action || action == 51)
            *(int *)(info + 0x30) = 0;
    }
}
