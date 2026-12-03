#include "sf/recovered.h"

int npcGetThreatFromPC(short *npc)
{
    extern struct { char *gobj; char pad[0x200]; int stealth; } gPlayerInfo[];
    int flags = *(int *)(*(char **)(npc + 10) + 232);
    int threat = 0;
    short *pc;
    if (flags & 0x8000)
        threat = 4096;
    else if (flags & 0x4000)
        threat = 2744;
    else if (gPlayerInfo[0].stealth && (*(unsigned char *)(*(char **)(npc + 4) + 8) & 0x40))
        threat = 1;
    pc = *(short **)(gPlayerInfo[0].gobj + 20);
    if (pc[0] == npc[1]) {
        int t = *(int *)(pc + 116) & 0xffff3fff;
        if (threat < t)
            threat = t;
    }
    return threat;
}
