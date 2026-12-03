#include "sf/recovered.h"

unsigned char iCameraShiftTargetScalar(char *camera, char *target)
{
    extern unsigned char iCameraSetTargetScalar(char *, char *);
    *(int *)(target + 8) += *(int *)(camera + 0x3c);
    return iCameraSetTargetScalar(camera, target);
}
