#include "sf/recovered.h"

int EGSFrameLookAtPoint(int frame, int relative, int *point, int up)
{
    extern int EGSFrameSetOrientation(int, int, int *, int);
    int position[4];
    int direction[4];
    int result = EGSFrameGetPosition((void *)frame, (void *)relative, (void *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, relative, direction, up);
    return result;
}
