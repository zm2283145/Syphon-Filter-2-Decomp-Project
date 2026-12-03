#include "sf/recovered.h"

void JoystickCameraRequestCutToBehind(char *joystick)
{
    extern void JoystickCameraRequestGetBehind(char *);
    GameCameraRequestCut(*(uint8_t **)(*(char **)(joystick + 0x20) + 0xe0));
    JoystickCameraRequestGetBehind(joystick);
}
