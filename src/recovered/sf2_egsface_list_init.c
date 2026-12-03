#include "sf/recovered.h"

void EGSFaceListInit(char *list, short count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (i < count - 1)
            *(char **)(list + i * 48 + 4) = list + (i + 1) * 48;
        else
            *(char **)(list + i * 48 + 4) = 0;
    }
}
