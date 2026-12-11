#include "sf/recovered.h"

void MainFunction_800C2350(const uint8_t *texture, uint8_t *packets, int32_t count,
                           int32_t blendMode)
{
    struct Image {
        int32_t reserved[3];
        int32_t mode;
        int16_t x, y;
        uint16_t width, height;
        int32_t reserved18;
        uint16_t clutX, clutY;
    };
    struct {
        struct Image image;
        uint8_t unused[24];
    } scratch;
    extern void EGSDisplayBuildPoly4FT(uint8_t *, int32_t, int32_t, int32_t, int32_t,
                                      uint32_t, struct Image *, int32_t);
    register int32_t mode __asm__("$21") = blendMode;
    register int32_t remaining __asm__("$20");
    register uint32_t flags __asm__("$4");
    register uint32_t rawWidth __asm__("$2");
    register uint32_t width __asm__("$6");
    register uint32_t height __asm__("$7");
    register uint32_t mask __asm__("$3");
    register uint8_t *packet __asm__("$17");
    int32_t i;
    __asm__ ("" : "=r"(mode) : "0"(mode));
    ((volatile struct Image *)&scratch.image)->mode = 9;
    ((volatile struct Image *)&scratch.image)->x = 0x300;
    ((volatile struct Image *)&scratch.image)->y = 0x1a0;
    ((volatile struct Image *)&scratch.image)->clutY = 0x1ff;
    __asm__ ("" : "=r"(texture) : "0"(texture), "m"(scratch.image.clutY));
    rawWidth = ((const volatile uint8_t *)texture)[2];
    __asm__ ("" : "=r"(rawWidth) : "0"(rawWidth));
    height = ((const volatile uint8_t *)texture)[3];
    flags = *(const volatile uint32_t *)texture;
    remaining = count;
    __asm__ ("" : "=r"(remaining), "=r"(rawWidth), "=r"(height), "=r"(flags)
                : "0"(remaining), "1"(rawWidth), "2"(height), "3"(flags) : "memory");
    ((volatile struct Image *)&scratch.image)->clutX = 0;
    __asm__ ("" : "=r"(rawWidth) : "0"(rawWidth), "m"(scratch.image.clutX));
    width = rawWidth >> 1;
    __asm__ ("" : "=r"(width) : "0"(width));
    mask = flags & 0xa00;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    scratch.image.width = width;
    scratch.image.height = height;
    if (mask == 0x800) {
        register uint32_t clipped __asm__("$2");
        register int32_t x __asm__("$2") = 0x301;
        __asm__ ("" : "=r"(x) : "0"(x));
        ((volatile struct Image *)&scratch.image)->x = x;
        clipped = width - 2;
        __asm__ ("" : "=r"(clipped) : "0"(clipped));
        scratch.image.width = clipped;
    }
    mask = flags & 0x1400;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    if (mask == 0x1000) {
        register uint32_t clipped __asm__("$2");
        register int32_t y __asm__("$2") = 0x1a1;
        __asm__ ("" : "=r"(y) : "0"(y));
        ((volatile struct Image *)&scratch.image)->y = y;
        clipped = height - 2;
        __asm__ ("" : "=r"(clipped) : "0"(clipped));
        scratch.image.height = clipped;
    }
    i = 0;
    if (remaining > 0) {
        register uint32_t rgb __asm__("$19") = 0x808080;
        register struct Image *image __asm__("$18") = &scratch.image;
        __asm__ ("" : "=r"(rgb), "=r"(image) : "0"(rgb), "1"(image));
        packet = packets;
        do {
            register uint8_t *output __asm__("$4") = packet;
            register int32_t zero __asm__("$5") = 0;
            __asm__ ("" : "=r"(output), "=r"(zero) : "0"(output), "1"(zero));
            EGSDisplayBuildPoly4FT(output, zero, 0, 0, 0, rgb, image, mode);
            packet += 0x30;
        } while (++i < remaining);
    }
}
