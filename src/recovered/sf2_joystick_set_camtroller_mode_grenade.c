#include "sf/recovered.h"

void JoystickSetCamtrollerModeGrenade(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 12, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
