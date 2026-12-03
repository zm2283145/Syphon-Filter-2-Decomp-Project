#include "sf/recovered.h"

void iEGSDisplaySortScreenWashOut(unsigned char *camera, int arg)
{
    extern void *memset(void *, int, int);
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int, int);
    unsigned char level = camera[0x13c];
    unsigned char color[4];
    if (level) {
        memset(color, 0, 4);
        color[0] = level;
        color[1] = level;
        color[2] = level;
        EGSDisplaySortScreenOverlay(color, 1, arg);
        camera[0x13c] = 0;
    }
}
