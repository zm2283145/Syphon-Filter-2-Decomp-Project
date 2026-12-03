#include "sf/recovered.h"

void NPCRadarRemove(int id)
{
    extern void ObjectRadarRemove(int);
    extern void ObjectTurnOffString(SfAddress);
    SfAddress gobj = gGobjArray[id];
    unsigned int *npc = *(unsigned int **)(gobj + 0x1c);
    if (npc && (npc[1] & 0x20000)) {
        npc[1] &= ~0x20000;
        ObjectRadarRemove(id);
        if (*(unsigned char *)(gobj + 0x27) & 0x40)
            ObjectTurnOffString(gobj);
    }
}
