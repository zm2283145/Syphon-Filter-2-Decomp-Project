#include "sf/recovered.h"

void NPCEnableGenerator(int index)
{
    extern char *generatorInfo[];
    unsigned int *p = (unsigned int *)(generatorInfo[0] + index * 16);
    unsigned int v = *p;
    if (v & 0x7ff)
        *p = v | 0x8000;
}
