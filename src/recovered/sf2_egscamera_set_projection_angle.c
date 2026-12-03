#include "sf/recovered.h"

int EGSCameraSetProjectionAngle(char *camera, int angle)
{
    extern int EGSDisplayProjectionAngleToDistance(int, int *);
    int distance;
    int error;
    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(short *)(camera + 4) = distance;
    return 0;
}
