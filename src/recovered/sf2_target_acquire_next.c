#include "sf/recovered.h"

int TargetAcquireNext(char *target)
{
    extern int FindTarget(char *);
    int found = FindTarget(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}
