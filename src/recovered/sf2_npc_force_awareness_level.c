#include "sf/recovered.h"

void npcForceAwarenessLevel(char *npc, int level)
{
    extern void NPCSetAwarenessLevel(char *, int, int);
    unsigned int *info = *(unsigned int **)(npc + 0x1c);
    unsigned int flags = info[1] & ~0x4000;
    info[1] = flags;
    if (level != 3) {
        if (info[0] & 0x80) {
            info[1] = flags & ~0x4000;
            NPCSetAwarenessLevel(npc, level, 4);
        } else {
            info[3] = (info[3] & ~0x30) | ((level & 3) << 4);
        }
        info[1] |= 0x4000;
    }
}
