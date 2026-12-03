#include "sf/recovered.h"

void iJoystickResetRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
    *(int *)(joystick + 0x214) = 0;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x21c) = 0;
    *(int *)(joystick + 0x220) = *(int *)(joystick + 0x228);
}
