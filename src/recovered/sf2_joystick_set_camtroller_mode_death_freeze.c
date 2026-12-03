#include "sf/recovered.h"

void JoystickSetCamtrollerModeDeathFreeze(int joystick, unsigned char a, int b, int c, unsigned char d)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 15, -1, 0, 0, 0, b, c, a, d);
}
