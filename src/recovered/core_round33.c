#include "sf/recovered.h"

uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    register const uint8_t *input __asm__("$5") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    register uint32_t matched __asm__("$6") = 0;
    if (*(const uint32_t *)(input + 8) != 5 &&
        *(const uint32_t *)(input + 0x1f4) - 2u < 2u) {
        const uint8_t *action =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x10);
        uint8_t state = action[0x0c];
        if (state == 1 || state == 2 || state == 9) {
            const uint8_t *movement =
                (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
            if (!(*(const uint32_t *)(movement + 0x154) & 0x04000000)) {
                matched = 1;
            }
        }
    }
    return matched;
}

uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted)
{
    register uint8_t *entry __asm__("$9") =
        (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(camera + 0x14a0);
    if (!frame && !wanted) {
        return 0;
    }
    while (entry) {
        SfAddress candidate = *(const SfAddress *)entry;
        if (candidate == wanted) {
            return entry;
        }
        if (!wanted && *(const uint32_t *)(uintptr_t)candidate == mode) {
            register uint32_t same __asm__("$8") =
                *(const uint32_t *)((uintptr_t)candidate + 0x18) ==
                    *(const uint32_t *)(frame + 0x14) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x1c) ==
                    *(const uint32_t *)(frame + 0x18) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x20) ==
                    *(const uint32_t *)(frame + 0x1c);
            register uint32_t comparison __asm__("$2") = same;
            /* Retain the observed equality materialization and delay-slot copies. */
            __asm__("" : "=r"(comparison) : "0"(comparison), "r"(same));
            if (comparison) {
                return entry;
            }
        }
        entry = (uint8_t *)(uintptr_t)*(const SfAddress *)(entry + 8);
    }
    return entry;
}

/* Capture all components before writing potentially overlapping storage. */
uint32_t *TransMatrix(uint32_t *matrix, const uint32_t *translation)
{
    register uint32_t x __asm__("$8") = translation[0];
    register uint32_t y __asm__("$9") = translation[1];
    register uint32_t z __asm__("$10") = translation[2];
    register uint32_t *target __asm__("$4") = matrix;
    register uint32_t *result __asm__("$2");
    __asm__ volatile ("" : : "r"(x), "r"(y), "r"(z) : "memory");
    target[5] = x;
    target[6] = y;
    target[7] = z;
    __asm__ volatile ("" : "=r"(target) : "0"(target) : "memory");
    result = target;
    __asm__ volatile ("" : : "r"(result) : "memory");
    return result;
}

/* Keep packed overwrites, in-place behavior, and the final signed load. */
uint8_t *TransposeMatrix(const uint8_t *source, uint8_t *output)
{
    register uint8_t *result __asm__("$2") = output;
    register uint32_t first __asm__("$9");
    register int32_t second __asm__("$10");
    register uint32_t third __asm__("$11");
    __asm__ volatile ("" : "=r"(result) : "0"(result));
    first = *(const uint32_t *)source;
    second = *(const int32_t *)(source + 4);
    *(volatile uint32_t *)(output + 4) = first;
    *(volatile uint32_t *)output = (uint32_t)second;
    *(volatile uint16_t *)output = (uint16_t)first;
    third = *(const uint32_t *)(source + 8);
    first = *(const uint32_t *)(source + 12);
    *(volatile uint32_t *)(output + 12) = third;
    *(volatile uint32_t *)(output + 8) = first;
    *(volatile uint16_t *)(output + 12) = (uint16_t)second;
    *(volatile uint16_t *)(output + 8) = (uint16_t)third;
    second = *(const int16_t *)(source + 16);
    __asm__ volatile ("" : : "r"(second));
    *(volatile uint16_t *)(output + 4) = (uint16_t)first;
    *(uint16_t *)(output + 16) = (uint16_t)second;
    return result;
}
