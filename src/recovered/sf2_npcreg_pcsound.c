#include "sf/recovered.h"

void NPCRegPCSound(short id)
{
    extern struct { short *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void NPCSound(int, int, int, int);
    if (gExeTick & 7)
        return;
    if (id == gPlayerInfo[0].gobj[1] || (gMultiPlayerFlag && id == gPlayerInfo[1].gobj[1])) {
        if (*(unsigned char *)(*(char **)(gGobjArray[id] + 0x10) + 12) != 2)
            NPCSound(4, 0, 480, id);
    }
}
