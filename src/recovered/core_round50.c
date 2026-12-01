#include "sf/recovered.h"

int32_t JoystickIsDirInputDeactivated(const uint8_t *object)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    const uint8_t *input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xdc);
    int32_t result = 0;
    if (*(const uint32_t *)(input + 0x1fc) ||
        input[0x200] == 1 ||
        *(const uint32_t *)(input + 8) == 5 ||
        *(const uint32_t *)(input + 8) == 7 ||
        !(uint8_t)iJoystickGobjShouldAllowTurning(object) ||
        input[0x14] == 1)
        result = 1;
    return result;
}
