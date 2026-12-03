#include "sf/recovered.h"

void iGameCameraApplyStackValue(uint8_t *cam, int32_t *stack, int32_t value, uint32_t which)
{
    struct v4 { int32_t v[4]; };
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 target;
    struct v4 axis;

    switch (which) {
    case 0:
        stack[5] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
        break;
    case 1:
        stack[9] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 1944, cam + 168);
        break;
    case 2:
        stack[10] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164), cam + 168);
        break;
    case 3:
        stack[1] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 648, cam + 168);
        break;
    case 4:
        break;
    }
}
