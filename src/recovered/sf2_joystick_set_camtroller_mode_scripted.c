#include "sf/recovered.h"

void JoystickSetCamtrollerModeScripted(int joystick, unsigned char enable, int a, int b, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 18, -1, enable ? a : 0, enable ? b : 0, 0, 0, 0, enable, arg);
}
