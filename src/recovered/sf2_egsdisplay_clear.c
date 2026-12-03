#include "sf/recovered.h"

void EGSDisplayClear(void)
{
    SfRectangleView rect;
    uint16_t width, height;
    EGSDeviceGraphicsGetResolution(&width, &height);
    rect.y = 0;
    rect.x = 0;
    rect.width = width;
    rect.height = height * 2;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}
