#include "sf/recovered.h"

void doPointAction(short *npc, int index)
{
    extern struct { short action; short pad; void (*callback)(short *); int unused; } NPCActionData[];
    extern void CASRequestAction(int, int);
    if (NPCActionData[index].action)
        CASRequestAction(npc[1], NPCActionData[index].action);
    if (NPCActionData[index].callback)
        NPCActionData[index].callback(npc);
}
