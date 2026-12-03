#include "sf/recovered.h"

void iCameraUpdateFrameInfoList(char *camera)
{
    extern void iCameraUpdateFrameInfo(char *);
    int i;
    for (i = 0; i < *(int *)(camera + 0x98); i++)
        iCameraUpdateFrameInfo(*(char **)(camera + 0x9c) + i * 140);
}
