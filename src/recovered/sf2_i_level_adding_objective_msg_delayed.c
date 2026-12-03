#include "sf/recovered.h"

void iLevelAddingObjectiveMsgDelayed(void)
{
    extern int gStringTable[];
    extern int InterfaceMessage(int, int, int);
    extern void TextStringMakeNoise(int, int);
    extern unsigned char gAddingObjectiveViaQuip;
    int id = InterfaceMessage(0, gStringTable[3], 0);
    if (id != -1)
        TextStringMakeNoise(id, 1);
    gAddingObjectiveViaQuip = 0;
}
