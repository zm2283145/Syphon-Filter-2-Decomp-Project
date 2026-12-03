#include "sf/recovered.h"

void EGSHAnimationInit(void)
{
    extern char gHAnimationArray[];
    int i;
    for (i = 13 * 172; i >= 0; i -= 172)
        *(int *)(gHAnimationArray + i) = 0;
}
