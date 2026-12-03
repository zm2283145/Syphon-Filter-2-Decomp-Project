#include "sf/recovered.h"

void JoystickSetCamtrollerModeDeathCircle(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 17, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
