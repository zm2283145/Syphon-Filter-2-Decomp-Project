#include "sf/recovered.h"

char *ParticleFindGroup(int id)
{
    extern short numGroups;
    extern char *particleGroupPool;
    char *found = 0;
    int i;
    short count = numGroups;
    for (i = 0; i < count; i++) {
        char *group = particleGroupPool + i * 60;
        if (*(int *)group && *(short *)(group + 0x28) == id) {
            found = group;
            break;
        }
    }
    return found;
}
