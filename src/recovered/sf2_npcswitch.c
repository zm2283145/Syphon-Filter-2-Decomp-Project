#include "sf/recovered.h"

void NPCSwitch(uint8_t *npc)
{
    extern void MovementGobjSetOrientationXZ(uint8_t *, uint8_t *, int);
    extern void CASRequestAction(int, int);
    int target = *(int *)(gameObjectsInfo + *(short *)(npc + 2) * 76 + 48);
    uint8_t *gobj = (uint8_t *)gGobjArray[target];
    if (gobj && !(gobj[1] & 0x80)) {
        MovementGobjSetOrientationXZ(npc, *(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 16, 0);
        CASRequestAction(*(short *)(npc + 2), 47);
        SysPostMessage(18, 3, *(short *)(npc + 2), target, 0, 0, 0, 0);
    }
}
