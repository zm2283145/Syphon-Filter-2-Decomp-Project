#include "sf/recovered.h"

void InitImages(void)
{
    extern char gImages[];
    extern int gImagePtr;
    int i;
    for (i = 4 * 68; i >= 0; i -= 68)
        *(int *)(gImages + i + 4) = 0;
    gImagePtr = 0;
}
