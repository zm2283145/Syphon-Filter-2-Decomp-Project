#include "sf/recovered.h"

int EGSDeviceGraphicsClearScreen(unsigned char *color)
{
    extern unsigned int mColorMode;
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern void VSync(int);
    extern void ResetGraph(int);
    struct { short x, y, w, h; } rect;
    rect.x = 0;
    rect.y = 0;
    if (mColorMode == 0)
        rect.w = gScreenWidth;
    else if (mColorMode == 1)
        rect.w = gScreenWidth * 3 / 2;
    else
        return 1;
    rect.h = gScreenHeight * 2;
    VSync(0);
    ResetGraph(1);
    if (!color)
        ClearImage((const SfRectangleView *)&rect, 0, 0, 0);
    else
        ClearImage((const SfRectangleView *)&rect, color[0], color[1], color[2]);
    return 0;
}
