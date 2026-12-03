#include "sf/recovered.h"

void JoystickSetCamtrollerModeFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 4, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}
