#include "sf/recovered.h"

void NPCOpenDoor(short *npc)
{
    extern void MovementGobjSetOrientationXZ(short *, char *, int);
    extern void CASRequestAction(int, int);
    int door = *(int *)(gameObjectsInfo + npc[1] * 76 + 0x30);
    unsigned char *gobj = (unsigned char *)gGobjArray[door];
    if (gobj && !(gobj[0] & 0x20)) {
        MovementGobjSetOrientationXZ(npc, *(char **)(*(char **)(npc + 14) + 8) + 16, 0);
        CASRequestAction(npc[1], 48);
    }
}
