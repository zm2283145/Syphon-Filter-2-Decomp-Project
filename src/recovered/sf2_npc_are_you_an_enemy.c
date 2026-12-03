#include "sf/recovered.h"

int npcAreYouAnEnemy(char *npc, char *target)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern int npcAreYouACop(char *);
    int enemy = 0;
    if (target == gPlayerInfo[0].gobj || target == gPlayerInfo[1].gobj) {
        if (!npcAreYouACop(npc))
            enemy = 1;
    } else if (*(int *)(target + 28)) {
        if (npcAreYouACop(npc)) {
            if (!npcAreYouACop(target))
                enemy = 1;
        } else {
            if (npcAreYouACop(target))
                enemy = 1;
        }
    }
    return enemy;
}
