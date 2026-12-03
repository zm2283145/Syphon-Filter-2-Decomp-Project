#include "sf/recovered.h"

void npcSetLevelAlert(void)
{
    extern int npcGetActive(int, int);
    extern void NPCSetAwarenessLevel(SfAddress, int, int);
    extern char *gLevData2;
    int i;
    for (i = npcGetActive(0, 5); i >= 0; i = npcGetActive(-1, 5)) {
        SfAddress gobj = gGobjArray[i];
        char *npc = *(char **)(gobj + 0x1c);
        if (npc && !(*(int *)(npc + 12) & 0x30))
            NPCSetAwarenessLevel(gobj, 2, 4);
    }
    gLevData2[0x2c] = 1;
}
