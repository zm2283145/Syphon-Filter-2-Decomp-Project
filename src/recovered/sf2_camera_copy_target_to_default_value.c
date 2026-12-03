#include "sf/recovered.h"

unsigned char cameraCopyTargetToDefaultValue(int *camera, int *mask)
{
    unsigned char ok = 1;
    if (camera[1] == 0) {
        camera[19] = camera[15];
    } else if (mask) {
        if (mask[0] == 1)
            camera[19] = camera[15];
        if (mask[1] == 1)
            camera[20] = camera[16];
        if (mask[2] == 1)
            camera[21] = camera[17];
    } else {
        ok = 0;
    }
    return ok;
}
