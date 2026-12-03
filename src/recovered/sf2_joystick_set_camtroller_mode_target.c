#include "sf/recovered.h"

void JoystickSetCamtrollerModeTarget(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 2, -1, enable ? joystick : 0, enable ? target : 0, 0, 0, 0, enable, arg);
}
