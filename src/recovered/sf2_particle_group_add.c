#include "sf/recovered.h"

void particleGroupAdd(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    groupUpdateList[groupUpdateListIndex] = group[0x30];
    group[0x31] = groupUpdateListIndex;
    groupUpdateListIndex++;
    numActiveGroups++;
}
