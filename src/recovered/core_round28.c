#include "sf/recovered.h"

int32_t imovementGobjIsFrozen(const uint8_t *object, const uint8_t *movement)
{
    register const uint8_t *owner __asm__("$6") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    const uint8_t *flags =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x10);
    register int32_t frozen __asm__("$7") = 0;
    if ((*(const uint32_t *)(flags + 0x28) & 0x400000) &&
        ((owner[8] & 0x10) || !*(const SfAddress *)(object + 0x0c))) {
        frozen = 1;
    } else if (*(const uint32_t *)(movement + 0x104) & 0x100) {
        frozen = 1;
    }
    return frozen;
}

/* Retain the retail stack accesses and full-width first coordinate. */
int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output)
{
    int16_t position[3];
    register uint32_t first __asm__("$3") =
        *(const uint16_t *)(uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c);
    position[0] = first;
    __asm__ volatile ("" : : "r" (first), "m" (position[0]) : "memory");
    position[1] = *(const int16_t *)((uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c) + 2);
    __asm__ volatile ("" : : "r" (first), "m" (position[1]) : "memory");
    position[2] = *(const int16_t *)(uintptr_t)
        *(const SfAddress *)(saved + 0x10);
    output[0] = (int16_t)first;
    __asm__ volatile ("" : : : "memory");
    output[1] = position[1];
    output[2] = position[2];
    return position[1] != -32768;
}

void MovementGobjRegisterCharacterFacing(const uint8_t *object,
                                           const SfOffset4 *direction)
{
    register const SfOffset4 *source __asm__("$7") = direction;
    if (object) {
        register const uint8_t *movement __asm__("$4") =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
        if (movement) {
            register uint8_t *facing __asm__("$6") =
                (uint8_t *)(uintptr_t)*(const SfAddress *)(movement + 0x158);
            if (facing) {
                *(SfOffset4 *)(facing + 0x18) = *source;
                if (*(uint32_t *)(facing + 0x1c)) {
                    *(uint32_t *)(facing + 0x1c) = 0;
                    GTEMath_VectorNormal((uint32_t *)(facing + 0x18),
                                         (uint32_t *)(facing + 0x18));
                }
            }
        }
    }
}
