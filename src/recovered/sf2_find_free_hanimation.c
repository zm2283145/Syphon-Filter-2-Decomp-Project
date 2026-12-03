#include "sf/recovered.h"

void *FindFreeHAnimation(void)
{
    extern struct { int used; char pad[168]; } gHAnimationArray[];
    int i;
    for (i = 0; i < 14; i++) {
        if (gHAnimationArray[i].used == 0)
            return &gHAnimationArray[i];
    }
    return 0;
}
