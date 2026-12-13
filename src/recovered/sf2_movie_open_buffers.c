#include "sf/recovered.h"

int32_t movieJustOpenedInitialization(const uint16_t *movieHeader, int32_t clipX, int32_t clipY,
    uint32_t *memory, int32_t bytesRemaining, int32_t count, int32_t movieMode, void *drawRect,
    void *stripRect, uint32_t **decoded, uint32_t *decodedSize, uint32_t **partial,
    uint32_t *partialWords)
{
    typedef struct { int16_t x, y, width, height; } MovieRect;
    extern void MovieGetEnvironment(const void **environment);
    extern void MovieClose(void);
    const void *environment;
    MovieRect clip;
    register uint32_t *buffer __asm__("$17");
    register int32_t remaining __asm__("$18") = bytesRemaining;
    register int32_t mode __asm__("$22") = movieMode;
    register MovieRect *draw __asm__("$20") = drawRect;
    register MovieRect *strip __asm__("$21") = stripRect;
    register const uint16_t *incomingHeader __asm__("$4") = movieHeader;
    register const uint16_t *header __asm__("$19");
    register uint32_t *decodedWords __asm__("$23") = decodedSize;
    register int32_t available __asm__("$4");
    register int32_t extent __asm__("$3");
    register int32_t component __asm__("$2");
    register uint32_t sliceWords __asm__("$2");
    register int32_t rgb24 __asm__("$2");
    register int32_t x __asm__("$16");
    int32_t i, y;

    __asm__ ("" : "=r"(remaining), "=r"(mode), "=r"(draw), "=r"(strip)
                : "0"(remaining), "1"(mode), "2"(draw), "3"(strip));
    __asm__ ("" : "=r"(incomingHeader) : "0"(incomingHeader), "r"(strip));
    header = incomingHeader;
    __asm__ ("" : "=r"(header) : "0"(header));
    x = clipX;
    y = clipY;
    buffer = memory;
    __asm__ ("" : "=r"(x), "=r"(y), "=r"(buffer) : "0"(x), "1"(y), "2"(buffer));
    MovieGetEnvironment(&environment);
    __asm__ ("" : "=r"(mode), "=r"(draw), "=r"(strip), "=r"(decodedWords)
                : "0"(mode), "1"(draw), "2"(strip), "3"(decodedWords));
    __asm__ ("" : "=r"(buffer), "=r"(remaining) : "0"(buffer), "1"(remaining));
    clip = *(const MovieRect *)environment;
    component = clip.width;
    __asm__ ("" : "=r"(component) : "0"(component));
    available = component - x;
    component = header[8];
    __asm__ ("" : "=r"(component), "=r"(available) : "0"(component), "1"(available));
    extent = component;
    if (available < 0)
        available = 0;
    __asm__ ("" : "=r"(available), "=r"(extent) : "0"(available), "1"(extent));
    if (available < extent)
        extent = available;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    draw->width = extent;
    component = (uint32_t)extent << 16;
    __asm__ ("" : "=r"(component) : "0"(component));
    extent = component >> 16;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    if (mode == 1)
        draw->width = (extent * 24) / 16;
    else
        draw->width = extent;

    {
        register int32_t vertical __asm__("$6");
        component = clip.height;
        __asm__ ("" : "=r"(component) : "0"(component));
        vertical = component - y;
        __asm__ ("" : "=r"(vertical) : "0"(vertical) : "memory");
        component = ((const volatile uint16_t *)header)[9];
        __asm__ ("" : "=r"(component), "=r"(vertical) : "0"(component), "1"(vertical));
        extent = component;
        if (vertical < 0)
            vertical = 0;
        __asm__ ("" : "=r"(vertical), "=r"(extent) : "0"(vertical), "1"(extent));
        if (vertical < extent)
            extent = vertical;
        __asm__ ("" : "=r"(extent) : "0"(extent));
        draw->height = extent;
    }

    extent = 16;
    rgb24 = 1;
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    strip->width = extent;
    if (mode == rgb24)
        strip->width = 24;
    component = draw->height;
    __asm__ ("" : "=r"(component) : "0"(component));
    if (component < 0)
        component += 15;
    component &= 0xfff0;
    __asm__ ("" : "=r"(component) : "0"(component));
    strip->height = component;

    rgb24 = 1;
    __asm__ ("" : "=r"(rgb24) : "0"(rgb24) : "memory");
    extent = ((const volatile uint16_t *)header)[9];
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    if (mode == rgb24) {
        sliceWords = extent * 12;
        goto set_decoded_size;
    }
    if (0) {
exhausted:
        MovieClose();
        return 31;
    }
    sliceWords = extent * 8;
set_decoded_size:
    *decodedWords = sliceWords;
    __asm__ ("" : : : "memory");
    for (i = 0; i < 2; ++i) {
        uint32_t words;
        decoded[i] = buffer;
        words = *decodedWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }

    *partialWords = header[3] * 1710;
    for (i = 0; i < count; ++i) {
        uint32_t words;
        partial[i] = buffer;
        words = *partialWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }
    return 0;
}
