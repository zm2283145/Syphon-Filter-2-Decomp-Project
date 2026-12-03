#include "sf/recovered.h"

void NPCInitHotBoxGenerator(int index)
{
    struct generator { unsigned int flags; int pad[3]; };
    extern struct generator *generatorInfo;
    extern void npcInitGenerator(int);
    npcInitGenerator(index);
    generatorInfo[index].flags &= ~0x8000;
}
