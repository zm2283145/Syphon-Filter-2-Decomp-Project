#include "sf/recovered.h"

int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(uint8_t *object)
{
    uint8_t *state = *(uint8_t **)(object + 0x20);
    register uint8_t *movement __asm__("$4") = *(uint8_t **)(state + 0xdc);
    register int32_t result __asm__("$3") = 0;
    if (movement[0x1a]) {
        register uint32_t mode __asm__("$2") = *(uint32_t *)(movement + 0x1f4);
        result = (mode - 2) < 2;
    }
    return result;
}
