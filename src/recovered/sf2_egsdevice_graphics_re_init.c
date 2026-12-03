#include "sf/recovered.h"

int EGSDeviceGraphicsReInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph2(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern struct { unsigned short x, y; } gScreenOffset;
    extern struct { short x, y; char pad[8]; } POSITION;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width <= 0)
        width = gScreenWidth;
    if (height <= 0)
        height = gScreenHeight;
    if (mode >= 2)
        mode = mColorMode;
    GsInitGraph2(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, height & 0xffff);
    gScreenWidth = width;
    gScreenHeight = height;
    mColorMode = mode;
    POSITION.x = gScreenOffset.x + (width >> 1);
    POSITION.y = gScreenOffset.y + (height >> 1);
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}
