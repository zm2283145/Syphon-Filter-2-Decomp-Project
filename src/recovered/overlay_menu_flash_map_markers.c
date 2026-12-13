#include "sf/recovered.h"

void iFlashMapMarkers(void)
{
    struct MapList { int32_t count; uint32_t *items; int32_t pad[2]; };
    extern struct MapList MenuMapLists_80142280[];
    extern uint8_t *MenuGlobal_80114920;
    extern int16_t MenuShort_8012B02C;
    extern int32_t mCurItem;
    extern volatile uint32_t MapMarkerTick_8011F668;
    extern void MenuCallee_80057A98(uint8_t *, int32_t, uint32_t, int32_t, int32_t);
    struct {
        uint32_t colorA;
        uint32_t colorB;
        uint32_t unused[2];
        uint32_t color;
        uint32_t padding;
    } scratch;
    uint8_t *quad = MenuGlobal_80114920 + 0x1d2b4;
    uint32_t *entry;

#define BLEND_MAP_COLOR(sine) do { \
    register int32_t weight __asm__("$7") = ((sine) + 0x1000) >> 5; \
    register int32_t scale __asm__("$2") = 0x100; \
    register int32_t other __asm__("$9"); \
    register uint8_t *colorPtr __asm__("$2"); \
    register uint8_t *out __asm__("$3"); \
    register const uint8_t *right __asm__("$6"); \
    register const uint8_t *left __asm__("$5"); \
    register uint8_t *end __asm__("$8"); \
    __asm__ ("" : "=r"(scale) : "0"(scale)); \
    other = scale - weight; \
    __asm__ ("" : "=r"(weight), "=r"(other) : "0"(weight), "1"(other)); \
    colorPtr = (uint8_t *)&scratch.color; \
    __asm__ ("" : "=r"(colorPtr) : "0"(colorPtr)); \
    out = colorPtr; \
    __asm__ ("" : "=r"(out) : "0"(out)); \
    right = (const uint8_t *)&scratch.colorB; \
    left = (const uint8_t *)&scratch.colorA; \
    end = (uint8_t *)&scratch.color + 3; \
    __asm__ ("" : "=r"(out), "=r"(right), "=r"(left), "=r"(end) \
                : "0"(out), "1"(right), "2"(left), "3"(end)); \
    *((volatile uint8_t *)&scratch.color + 3) = 0; \
    do { \
        register int32_t channel __asm__("$2") = *(const volatile uint8_t *)left; \
        register int32_t product __asm__("$4"); \
        register int32_t otherProduct __asm__("$11"); \
        register int32_t blended __asm__("$2"); \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        product = weight * channel; \
        __asm__ ("" : "=r"(product), "=r"(right) : "0"(product), "1"(right) : "memory"); \
        channel = *(const volatile uint8_t *)right; \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        otherProduct = other * channel; \
        ++left; \
        blended = (product + otherProduct) >> 8; \
        __asm__ ("" : "=r"(blended) : "0"(blended), "r"(product)); \
        *out++ = (uint8_t)blended; \
        __asm__ ("" : "=r"(right) : "0"(right) : "memory"); \
        ++right; \
    } while ((int32_t)out < (int32_t)end); \
} while (0)

    if (mCurItem >= 0) {
        register uint32_t tick __asm__("$4");
        register int32_t item __asm__("$6");
        register uint32_t opcode __asm__("$3");
        register uint32_t entryMask __asm__("$5");
        scratch.colorA = 0x00a4a45c;
        tick = MapMarkerTick_8011F668;
        scratch.colorB = 0x00c05c00;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        entryMask = 0x3ffff0;
        __asm__ ("" : "=r"(entryMask) : "0"(entryMask));
        opcode = 0x28000000;
        __asm__ ("" : "=r"(opcode) : "0"(opcode) : "memory");
        *(uint32_t *)(quad + 12) = scratch.color | opcode;
        item = mCurItem;
        entry = &MenuMapLists_80142280[MenuShort_8012B02C].items[item];
        if ((*entry & entryMask) != 0x1509c0) {
            register int32_t markerBase __asm__("$5") = 0x1d2f4;
            register int32_t quadOffset __asm__("$2");
            register uint32_t angle __asm__("$4");
            register uint8_t *heap __asm__("$3");
            register uint32_t rgb __asm__("$2");
            __asm__ ("" : "=r"(markerBase) : "0"(markerBase));
            rgb = 0x005c5cff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb));
            scratch.colorA = rgb;
            rgb = 0x0000ffff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb) : "memory");
            scratch.colorB = rgb;
            __asm__ ("" : "=r"(item) : "0"(item) : "memory");
            quadOffset = item * 64 + markerBase;
            __asm__ ("" : "=r"(quadOffset) : "0"(quadOffset));
            angle = MapMarkerTick_8011F668;
            heap = MenuGlobal_80114920;
            angle <<= 8;
            __asm__ ("" : "=r"(angle), "=r"(heap) : "0"(angle), "1"(heap));
            quad = heap + quadOffset;
            BLEND_MAP_COLOR(rsin((int32_t)angle));
            *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
            if (*(uint32_t *)quad != 0) {
                register uint32_t ticks __asm__("$3") = MapMarkerTick_8011F668;
                register uint32_t encoded __asm__("$2") = *(volatile uint32_t *)entry;
                register int32_t frame __asm__("$7") = (ticks >> 1) & 3;
                register uint32_t x __asm__("$3");
                register uint32_t position __asm__("$6");
                __asm__ ("" : "=r"(encoded), "=r"(frame) : "0"(encoded), "1"(frame));
                x = (uint16_t)((int32_t)(encoded << 18) >> 22);
                __asm__ ("" : "=r"(x) : "0"(x));
                position = x | ((uint32_t)((int32_t)(encoded << 10) >> 24) << 16);
                __asm__ ("" : "=r"(position) : "0"(position));
                if (frame >= 2) {
                    frame = 5 - frame;
                } else {
                    ++frame;
                }
                __asm__ ("" : "=r"(frame) : "0"(frame));
                MenuCallee_80057A98(quad, 0, position, frame, frame);
            }
        }
    } else {
        register uint32_t tick __asm__("$4") = MapMarkerTick_8011F668;
        scratch.colorA = 0x005cffff;
        scratch.colorB = 0x00005cff;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
    }
#undef BLEND_MAP_COLOR
}
