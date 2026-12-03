#include "sf/recovered.h"

int CameraDisplay(unsigned short **camera, unsigned char enabled)
{
    int result = 1;
    unsigned short *display;
    if (camera == 0 || (display = *camera) == 0)
        result = 0;
    else {
        unsigned short flags;
        if (enabled == 1)
            flags = display[3] | 1;
        else
            flags = display[3] & 0xfffe;
        display[3] = flags;
    }
    return result;
}
