#include "sf/recovered.h"

void GameCameraSetScrimScrollRate(char *camera, int rate)
{
    extern void iScrimRemoveVRAMScroll(char *);
    if (*(int *)(camera + 0x1328) > 0 || rate == 0)
        iScrimRemoveVRAMScroll(camera);
    *(int *)(camera + 0x1328) = -rate;
}
