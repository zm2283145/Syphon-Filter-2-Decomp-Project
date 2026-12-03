#include "sf/recovered.h"

/* PlayerGetJoystickFromGameCamera: SYPHON.MAP name (port of SF3's match; SF2 records are 1372 bytes with the camera at
 * +224 and the joystick at +220). Returns the joystick of the player whose game camera is 'camera', else 0. */
int PlayerGetJoystickFromGameCamera(void *camera)
{
    typedef struct { uint8_t pad0[220]; int32_t joystick; void *camera; uint8_t pad228[1144]; } PlayerInfo;
    extern PlayerInfo gPlayerInfo_v[] __asm__("gPlayerInfo");
    int i;

    for (i = 0; i < 2; i++) {
        if (gPlayerInfo_v[i].camera == camera)
            return gPlayerInfo_v[i].joystick;
    }
    return 0;
}