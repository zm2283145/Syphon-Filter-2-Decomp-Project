#include "sf/recovered.h"

void JoystickSetCamtrollerModeParachute(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 8, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
