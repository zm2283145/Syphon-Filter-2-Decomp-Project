#include "sf/recovered.h"

void iJoystickUpdateRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    int delta;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x214) = *(int *)(joystick + 0x21c);
    if (rotation)
        *(int *)(joystick + 0x220) = rotation[1];
    delta = (-*(int *)(joystick + 0x218) + *(int *)(joystick + 0x220)) & 0xfff;
    *(int *)(joystick + 0x21c) = delta;
    if (delta > 2048)
        *(int *)(joystick + 0x21c) = delta - 4096;
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
}
