#include "sf/recovered.h"

/* CollisionGobjSetModeGrab: name from the SF2 prototype SYPHON.MAP (neighbour after CollisionGobjBasicInit, same 228-byte size as SF2 0x80090204); switches a game object's collision mode into/out of grab (mode 1), remembering the previous mode. */

int32_t CollisionGobjSetModeGrab(uint8_t *gobj, uint32_t grab)
{
    extern uint8_t CollisionGobjSetGrabInfo(uint8_t *gobj, uint32_t grab);
    uint8_t value;
    uint8_t *mode;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0 || *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160) == 0) {
        return 0;
    }
    if (!CollisionGobjSetGrabInfo(gobj, grab)) {
        return 0;
    }    if (grab == 0) {
        mode = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160);
        if (mode[0] == 1) {
            mode[0] = mode[1];
        }
    } else {
        uint8_t *m = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160);
        value = m[0];
        if (value != 1) {
            m[1] = value;
        }
        **(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160) = 1;
    }
    return 1;
}