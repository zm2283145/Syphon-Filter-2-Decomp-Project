#include "sf/recovered.h"

int32_t JoystickGobjIsInFastWalkBack(const uint8_t *object)
{
    const uint8_t *state, *owner;
    register const uint8_t *input __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    uint32_t retreat;
    if ((SfAddress)(uintptr_t)object != sf2_joystick_actor_0 &&
        (SfAddress)(uintptr_t)object != sf2_joystick_actor_1)
        goto no_walk;
    state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x10);
    if (state[0x0c] != 1)
        goto no_walk;
    retreat = (uint8_t)JoystickGobjIsInFullRetreat(object);
    __asm__("" : "=r"(retreat) : "0"(retreat));
    if (!retreat)
        goto no_walk;
    owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xdc);
    type = input[0x211];
    expected = 2;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_walk;
    result = 1;
    goto done;
no_walk:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}
