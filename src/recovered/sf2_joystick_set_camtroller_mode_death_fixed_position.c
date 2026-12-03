#include "sf/recovered.h"

void JoystickSetCamtrollerModeDeathFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 16, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}
