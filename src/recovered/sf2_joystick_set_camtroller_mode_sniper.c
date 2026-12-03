#include "sf/recovered.h"

void JoystickSetCamtrollerModeSniper(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 11, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
