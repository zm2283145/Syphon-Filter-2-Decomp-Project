#include "sf/recovered.h"

int32_t iJoystickGobjShouldAllowTurning(const uint8_t *object)
{
    const uint8_t *flags = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    register const uint8_t *current __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    if (flags[0x0c] == 5)
        goto no_turn;
    if (SF_BITFIELD_TEST(flags, 29) &&
        !SF_BITFIELD_TEST(flags, 41) &&
        !SF_BITFIELD_TEST(flags, 40))
        goto no_turn;
    current = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    type = current[0x0c];
    expected = 16;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_turn;
    result = 1;
    goto done;
no_turn:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}
