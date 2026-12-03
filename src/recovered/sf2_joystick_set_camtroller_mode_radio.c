#include "sf/recovered.h"

void JoystickSetCamtrollerModeRadio(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 14, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
