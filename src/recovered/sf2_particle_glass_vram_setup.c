#include "sf/recovered.h"

void particleGlassVRamSetup(int x, int y, int w, int h, int clutX, int clutY, int mode)
{
    extern short gtVRamW, gtVRamX, gtVRamY, gtVRamH, gtVRamTP, gtCLUT;
    gtVRamW = w;
    gtVRamX = x;
    gtVRamY = y;
    gtVRamH = h;
    gtVRamTP = GetTPage(1, mode, x, y);
    gtCLUT = (clutY << 6) | ((clutX >> 4) & 0x3f);
}
