#include "sf/recovered.h"

void particleGroupDelete(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    extern unsigned char *particleGroupPool;
    groupUpdateListIndex--;
    numActiveGroups--;
    groupUpdateList[group[0x31]] = groupUpdateList[groupUpdateListIndex];
    particleGroupPool[groupUpdateList[groupUpdateListIndex] * 60 + 0x31] = group[0x31];
    groupUpdateList[groupUpdateListIndex] = 255;
}
