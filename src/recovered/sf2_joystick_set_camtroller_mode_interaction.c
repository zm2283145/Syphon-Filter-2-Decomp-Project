#include "sf/recovered.h"

void JoystickSetCamtrollerModeInteraction(int joystick, unsigned char enable, int object, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 13, -1, enable ? object : 0, 0, position, 0, target, enable, arg);
}
