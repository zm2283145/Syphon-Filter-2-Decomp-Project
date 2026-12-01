#include "sf/recovered.h"

uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector,
                                                 const uint32_t *normal,
                                                 uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first << 1;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = first;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)(dot << 1));
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)(dot << 1));
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

void iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output)
{
    const uint8_t *source = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(frame + 0x20);
    uint16_t *rotation = (uint16_t *)output;
    register uint32_t current __asm__("$2");
    register uint32_t even __asm__("$3");
    register uint32_t translation_x __asm__("$4");
    *(SfOffset4 *)output = *(const SfOffset4 *)source;
    *(SfOffset4 *)(output + 0x10) = *(const SfOffset4 *)(source + 0x10);
    __asm__ volatile ("" : : : "memory");
    current = rotation[0];
    even = rotation[2];
    translation_x = *(const uint32_t *)(output + 0x14);
    *(volatile uint16_t *)(output + 0) = current;
    current = rotation[1];
    *(volatile uint16_t *)(output + 4) = even;
    even = rotation[4];
    current = 0u - current;
    *(volatile uint16_t *)(output + 2) = current;
    current = rotation[3];
    *(volatile uint16_t *)(output + 8) = even;
    even = rotation[6];
    current = 0u - current;
    *(volatile uint16_t *)(output + 6) = current;
    current = rotation[5];
    *(volatile uint16_t *)(output + 0x0c) = even;
    even = rotation[8];
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0a) = current;
    current = rotation[7];
    *(volatile uint16_t *)(output + 0x10) = even;
    even = *(const uint32_t *)(output + 0x1c);
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0e) = current;
    current = *(const uint32_t *)(output + 0x18);
    *(volatile uint32_t *)(output + 0x14) = translation_x;
    *(volatile uint32_t *)(output + 0x1c) = even;
    current = 0u - current;
    *(uint32_t *)(output + 0x18) = current;
}
