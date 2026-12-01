#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *object)
{
    uint8_t *animation = *(uint8_t **)(object + 0x10);
    uint32_t type = animation[0x0c];
    register int32_t result __asm__("$5") = 0;
    register uint32_t one __asm__("$6") = 1;

    if (type == one || type == 10) {
        register uintptr_t aligned __asm__("$4") = (uintptr_t)animation;
        register int32_t bit __asm__("$3") = 3;
        uint32_t offset = aligned & 3;
        int32_t word_index;
        uint32_t word;
        if (offset) {
            register uint32_t shifted __asm__("$2") = offset << 3;
            __asm__ volatile ("" : "+r" (shifted));
            bit = shifted + 3;
            aligned &= ~(uintptr_t)3;
        }
        word_index = bit >> 5;
        bit &= 31;
        word = *(uint32_t *)(aligned + word_index * 4);
        if (word & (one << bit))
            result = 1;
    }
    return result;
}
