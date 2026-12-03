#include "sf/recovered.h"

void npcInitGenerator(int index)
{
    extern char *generatorInfo[];
    unsigned int *p = (unsigned int *)(generatorInfo[0] + index * 16);
    *p = (*p & ~0x3800 | 0x2800) & ~0x4000;
}
