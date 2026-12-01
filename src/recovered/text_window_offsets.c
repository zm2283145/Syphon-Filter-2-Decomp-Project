#include "sf/recovered.h"

/* Adapted from SF3's MIT-licensed matching C at commit 4ac8236. */
void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x, uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$7") = 0;
    register int32_t scale __asm__("$3");
    int32_t product;
    register int32_t offset __asm__("$3");
    register int32_t result __asm__("$7");
    register uint32_t inset __asm__("$2");

    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    scale = 8;
    if (window && (*(const uint32_t *)window & 0x10)) {
        scale = 6;
    }
    product = width * scale;
    inset = window[7];
    __asm__ volatile ("" : "+r" (inset));
    inset = (int32_t)(inset << 24) >> 24;
    /* Retain the product in LO until the signed inset is ready. */
    __asm__ volatile ("" : "+r" (inset) : "l" (product));
    offset = product - (int32_t)inset;
    __asm__ volatile ("" : "+r" (offset) : : "memory");
    result = offset;
    if (*(const uint32_t *)window & 0x20) {
        result = -offset;
    }
    *y = result + *(const uint16_t *)(window + 0x0a);
    *x = *(const uint16_t *)(window + 8);
}
