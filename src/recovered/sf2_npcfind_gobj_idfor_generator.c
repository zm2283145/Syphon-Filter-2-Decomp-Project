#include "sf/recovered.h"

short NPCFindGobjIDForGenerator(void)
{
    extern short npcGenSlotInc;
    extern short generatorSlotID;
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray+0");
    int i;
    for (i = 0; i < 5; i++) {
        uint8_t *gobj;
        if (++npcGenSlotInc >= 5)
            npcGenSlotInc = 0;
        gobj = gGobjArrayFar[0][generatorSlotID + npcGenSlotInc];
        if (!(**(int **)(gobj + 28) & 0x80))
            return *(short *)(gobj + 2);
    }
    return -1;
}
