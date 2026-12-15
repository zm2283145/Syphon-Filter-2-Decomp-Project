#include "sf/recovered.h"

void GsInitCoordinate2(uint32_t parent, uint32_t output_word)
{
    SfGsCoordinate80 *output = (SfGsCoordinate80 *)(uintptr_t)output_word;

    output->matrix04 = GsIDMATRIX;
    output->parent72 = parent;
    output->flags00 = 0;
    if (parent >= 2u)
        ((SfGsCoordinate80 *)(uintptr_t)output->parent72)->child76 = output_word;
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
void AddPrim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask __asm__("$6") = 0x00ffffffu;
    register uint32_t high_mask __asm__("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head __asm__("$5");
    register uint32_t second __asm__("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
}

uint32_t GetTPage(uint32_t type, uint32_t abr, uint32_t x, uint32_t y)
{
    return ((type & 3) << 7) | ((abr & 3) << 5) |
           (((int32_t)(y & 0x100)) >> 4) |
           (((int32_t)(x & 0x3ff)) >> 6) | ((y & 0x200) << 2);
}

uint32_t CheckCallback(void)
{
    extern uint16_t sf_main_half_8011bdf2;
    return sf_main_half_8011bdf2;
}

uint32_t GetVideoMode(void)
{
    return sf_video_mode_word;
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

void SetDrawMove(SfDrawMove24View *packet,
                 const SfRectangleWords8View *rectangle, int32_t x, int32_t y)
{
    uint32_t length = 5;

    if (rectangle->rectangle.width == 0 || rectangle->rectangle.height == 0)
        length = 0;
    packet->word[0] = 0x01000000;
    packet->word[1] = 0x80000000;
    packet->length = length;
    packet->word[2] = rectangle->word[0];
    packet->word[3] = ((uint32_t)y << 16) | ((uint32_t)x & 0xFFFF);
    packet->word[4] = rectangle->word[1];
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
