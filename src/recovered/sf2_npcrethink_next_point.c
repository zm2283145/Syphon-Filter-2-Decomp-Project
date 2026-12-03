#include "sf/recovered.h"

void NPCRethinkNextPoint(char *npc)
{
    extern int NPCPointIQ(char *);
    unsigned char *info = *(unsigned char **)(npc + 0x1c);
    unsigned int flags = *(unsigned int *)info;
    unsigned char *state = *(unsigned char **)(info + 8);
    unsigned char point;
    if (flags & 0x100)
        return;
    if (!(flags & 0x200)) {
        if (NPCPointIQ(npc) == state[0x3c]) {
            point = info[0x12];
            info[0x12] = state[0x3c];
            state[0x3c] = point;
            info[0x14] = 255;
            *(int *)(state + 0x10) = -*(int *)(state + 0x10);
            *(int *)(state + 0x18) = -*(int *)(state + 0x18);
        }
    } else {
        *(unsigned int *)(state + 0x24) &= ~0x1f00;
    }
}
