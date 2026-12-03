#include "sf/recovered.h"

void InitDamagePolys(void)
{
    extern char gDamagePolys[];
    extern int gDamagePolyPtr;
    int i;
    for (i = 59 * 56; i >= 0; i -= 56)
        *(int *)(gDamagePolys + i + 0x20) = 0;
    gDamagePolyPtr = 0;
}
