#include "sf/recovered.h"

void PhysicsGobjDampenRotation(const uint8_t *object, uint32_t coefficient)
{
    register const uint8_t *owner __asm__("$17") = object;
    register uint32_t factor __asm__("$16");
    uint32_t sum[3];
    uint32_t change[3];
    register const uint8_t *first __asm__("$2");
    register const uint8_t *input __asm__("$3");
    register uint8_t *output __asm__("$4");
    first = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[0] = *(const uint32_t *)(first + 0xe0)
        + *(const uint32_t *)(first + 0xf0);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[1] = *(const uint32_t *)(input + 0xe4)
        + *(const uint32_t *)(input + 0xf4);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[2] = *(const uint32_t *)(input + 0xe8)
        + *(const uint32_t *)(input + 0xf8);
    factor = 0u - coefficient;
    change[0] = (uint32_t)EGSMathFIXMul((int32_t)sum[0], (int32_t)factor);
    change[1] = (uint32_t)EGSMathFIXMul((int32_t)sum[1], (int32_t)factor);
    change[2] = (uint32_t)EGSMathFIXMul((int32_t)sum[2], (int32_t)factor);
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf0) += change[0];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf4) += change[1];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf8) += change[2];
}

uint32_t iInterpColor(uint32_t from_color, uint32_t to_color,
                      int32_t duration, int32_t phase)
{
    register const uint8_t *left __asm__("$5") = (const uint8_t *)&from_color;
    register uint8_t *right __asm__("$4") = (uint8_t *)&to_color;
    const uint8_t *end;
    uint32_t inverse;
    if (duration < phase) {
        int32_t quotient = phase / duration;
        register int32_t remainder __asm__("$3") = phase % duration;
        __asm__("" : "=r"(remainder) : "0"(remainder), "r"(quotient));
        phase = remainder;
        if (quotient & 1) {
            phase = (uint32_t)duration - (uint32_t)phase;
        }
    }
    inverse = (uint32_t)duration - (uint32_t)phase;
    end = right + 3;
    do {
        register int32_t channel __asm__("$2") = *left;
        register int32_t first __asm__("$3") =
            (int32_t)SF_LINEAR_PRODUCT((int32_t)inverse, channel);
        register int32_t second __asm__("$11");
        register int32_t mixed __asm__("$2");
        __asm__("" : "=r"(first) : "0"(first));
        channel = *right;
        second = (int32_t)SF_LINEAR_PRODUCT(phase, channel);
        __asm__("" : "=r"(second) : "0"(second));
        mixed = (uint32_t)first + (uint32_t)second;
        *right++ = mixed / duration;
        ++left;
    } while ((int32_t)(uintptr_t)right < (int32_t)(uintptr_t)end);
    return to_color;
}

void iUseUpdateStringData(uint8_t *data, int32_t index)
{
    int32_t count;
    uint32_t next = (uint32_t)index + 1u;
    register uint32_t sentinel __asm__("$3");
    register uint8_t *tail __asm__("$2");
    *(uint32_t *)data -= 1u;
    count = *(const int32_t *)data;
    for (; index < count; ++index, ++next) {
        ((uint32_t *)(data + 4))[index] = ((const uint32_t *)(data + 4))[next];
        ((int16_t *)(data + 0x54))[index] =
            ((const int16_t *)(data + 0x54))[next];
        ((int16_t *)(data + 0x24))[index] =
            ((const int16_t *)(data + 0x24))[next];
    }
    tail = (uint8_t *)((uintptr_t)((uint32_t)count * 4) + (uintptr_t)data);
    __asm__ volatile ("" : "=r"(tail) : "0"(tail) : "$3");
    sentinel = 0xffffffffu;
    *(uint32_t *)(tail + 4) = sentinel;
    /* Keep the distinct halfword sentinel materialization. */
    __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
    ((int16_t *)(data + 0x54))[count] = -1;
    ((int16_t *)(data + 0x24))[count] = -1;
}

void iPickupUpdateData(uint8_t *data, int32_t index)
{
    register int32_t previous __asm__("$2") = *(const int32_t *)data;
    int32_t count;
    *(uint32_t *)data = (uint32_t)previous - 1u;
    /* Retain the old count separately from its updated storage. */
    __asm__("" : "=r"(previous) : "0"(previous));
    count = previous;
    if (index < count) {
        uint32_t next = (uint32_t)index + 1u;
        do {
            uint8_t *destination = data + index;
            const uint8_t *source = data + next;
            ((int16_t *)(data + 4))[index] = ((const int16_t *)(data + 4))[next];
            destination[0x36] = source[0x36];
            destination[0x2c] = source[0x2c];
            ((int16_t *)(data + 0x18))[index] =
                ((const int16_t *)(data + 0x18))[next];
            destination[0x40] = source[0x40];
            ++index;
            ++next;
        } while (index < count);
    }
    ((int16_t *)(data + 4))[count] = -1;
    (data + count)[0x36] = 0;
    (data + count)[0x2c] = 0;
    *(uint16_t *)(data + 0x18 + (uint32_t)count * 2) = 0;
    (data + count)[0x40] = 0;
}
