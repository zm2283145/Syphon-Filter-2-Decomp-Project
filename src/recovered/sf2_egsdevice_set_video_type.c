#include "sf/recovered.h"

void EGSDeviceSetVideoType(short mode)
{
    extern SfRectangleView sf_video_clear_rect_8011ede8;
    extern void ResetGraph(int);
    extern void SetVideoMode(int);
    SfRectangleView rect = sf_video_clear_rect_8011ede8;
    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetVideoMode(mode);
}
