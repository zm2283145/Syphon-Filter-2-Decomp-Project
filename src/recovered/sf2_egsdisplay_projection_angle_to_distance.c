#include "sf/recovered.h"

uint32_t EGSDisplayProjectionAngleToDistance(int angle, int *distance)
{
    uint16_t width, height;
    int32_t tangent;
    uint32_t error;
    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution(&width, &height);
    if ((error = EGSMath_ValueTan(angle / 2, &tangent)) != 0)
        return error;
    *distance = EGSMathFIXDiv((short)width / 2, tangent);
    return 0;
}
