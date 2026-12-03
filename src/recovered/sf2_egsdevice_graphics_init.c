#include "sf/recovered.h"

int EGSDeviceGraphicsInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern void GsInit3D(void);
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
        GsInit3D();
        gScreenWidth = width;
        gScreenHeight = height;
        mColorMode = mode;
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}
