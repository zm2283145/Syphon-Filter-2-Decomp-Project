#include "sf/recovered.h"

void iInterfaceThreatSetPosition(uint8_t *interface, const uint8_t *matrix)
{
    typedef union {
        uint32_t packed;
        uint16_t component[2];
    } ScreenPosition;
    struct {
        volatile int32_t relative[4];
        volatile int32_t world[4];
        volatile ScreenPosition translated;
        volatile ScreenPosition offset;
        uint32_t unused[2];
        const uint8_t *volatile transform;
        uint32_t unused44;
        volatile uint32_t anchor;
        uint32_t unused4c;
    } scratch;
    extern void RadarUpdateBrightThreat(uint8_t *iface, int index, int32_t x, int32_t y);
    register uint8_t *iface __asm__("$19") = interface;
    register int32_t x __asm__("$18") = 0;
    register int32_t y __asm__("$17") = 0;
    int32_t maxX = 24;
    register int32_t maxY __asm__("$23") = 20;
    register int32_t index __asm__("$20") = 0;
    register int32_t minX __asm__("$22") = -24;
    register int32_t minY __asm__("$21");
    register uint32_t anchor __asm__("$8");

    __asm__ ("" : "=r"(iface), "=r"(x), "=r"(y), "=r"(maxX), "=r"(maxY)
                : "0"(iface), "1"(x), "2"(y), "3"(maxX), "4"(maxY));
    __asm__ ("" : "=r"(index), "=r"(minX) : "0"(index), "1"(minX));
    scratch.transform = matrix;
    anchor = *(uint32_t *)(iface + 740);
    __asm__ ("" : "=r"(anchor) : "0"(anchor));
    minY = -20;
    __asm__ ("" : "=r"(minY), "=r"(anchor) : "0"(minY), "1"(anchor));
    scratch.anchor = anchor;
    do {
        register int32_t entryOffset __asm__("$2") = index * 128 + 744;
        register uint8_t *entry __asm__("$16");
        register int32_t *relative __asm__("$5") = (int32_t *)scratch.relative;
        __asm__ ("" : "=r"(entryOffset) : "0"(entryOffset));
        entry = iface + entryOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(iface));
        if (*(uint8_t **)entry) {
            uint8_t *object = *(uint8_t **)entry;
            uint8_t *animation = *(uint8_t **)(object + 8);
            int32_t *frame = *(int32_t **)(animation + 12);
            register int32_t wx __asm__("$4");
            register int32_t wy __asm__("$3");
            register int32_t wz __asm__("$7");
            register uint32_t *packet __asm__("$7");
            register int32_t corner __asm__("$6");
            register int32_t localZ __asm__("$2");
            register const uint8_t *rotation __asm__("$4");
            register uint32_t *transformed __asm__("$6");
            int32_t *local;

            __asm__ ("" : "=r"(relative) : "0"(relative));
            wx = frame[5];
            __asm__ ("" : "=r"(wx) : "0"(wx) : "memory");
            scratch.world[0] = wx;
            wy = frame[6];
            __asm__ ("" : "=r"(wy) : "0"(wy) : "memory");
            scratch.world[1] = wy;
            wz = frame[7];
            __asm__ ("" : "=r"(wz), "=r"(wy) : "0"(wz), "1"(wy));
            wy = -wy;
            __asm__ ("" : "=r"(wy) : "0"(wy));
            scratch.world[1] = wy;
            scratch.world[2] = wz;
#define PLAYER_FRAME() (*(int32_t **)(**(uint8_t **volatile *)(iface + 32) + 12))
            local = PLAYER_FRAME();
            scratch.relative[0] = wx - local[0];
            local = PLAYER_FRAME();
            scratch.relative[1] = wy - local[1];
            local = PLAYER_FRAME();
            __asm__ volatile ("" : "=r"(local) : "0"(local) : "$6");
            transformed = (uint32_t *)relative;
            __asm__ ("" : "=r"(transformed), "=r"(local) : "0"(transformed), "1"(local));
            localZ = local[2];
#undef PLAYER_FRAME
            __asm__ volatile ("" : "=r"(localZ), "=r"(wz) : "0"(localZ), "1"(wz) : "$4");
            rotation = scratch.transform;
            __asm__ ("" : "=r"(rotation), "=r"(wz), "=r"(localZ)
                        : "0"(rotation), "1"(wz), "2"(localZ));
            wz -= localZ;
            __asm__ ("" : "=r"(wz) : "0"(wz));
            ((int32_t *)scratch.relative)[2] = wz;
            ApplyMatrixLV(rotation, (const uint32_t *)relative, transformed);
            x = scratch.relative[0];
            y = scratch.relative[1];
            if (maxX < x)
                x = maxX;
            else if (x < minX)
                x = minX;
            if (maxY < y)
                y = maxY;
            else if (y < minY)
                y = minY;
            packet = (uint32_t *)(entry + 8);
            __asm__ ("" : "=r"(packet) : "0"(packet));
            corner = 0;
            do {
                register int32_t adjust __asm__("$4") = 1;
                register int32_t axis __asm__("$3");
                register uint32_t packed __asm__("$2");
                register uint32_t base __asm__("$8");
                register uint32_t offX __asm__("$4");
                register uint32_t offY __asm__("$5");
                register uint32_t baseX __asm__("$2");
                register uint32_t baseY __asm__("$3");
                register uint32_t screen __asm__("$3");
                register uint32_t yBit __asm__("$2");
                register int32_t yClamp __asm__("$2");
                if (corner >= 4)
                    adjust = 2;
                __asm__ ("" : "=r"(adjust) : "0"(adjust));
                if (corner & 1) {
                    axis = x + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (maxX < axis)
                        axis = maxX;
                } else {
                    axis = x - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (axis < minX)
                        axis = minX;
                }
                yBit = corner & 2;
                __asm__ ("" : "=r"(axis), "=r"(yBit) : "0"(axis), "1"(yBit));
                offY = axis;
                if (yBit) {
                    axis = y + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = maxY < axis;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = maxY;
                } else {
                    axis = y - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = axis < minY;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = minY;
                }
                packed = (uint16_t)offY;
                axis = (uint32_t)axis << 16;
                __asm__ ("" : "=r"(axis), "=r"(packed) : "0"(axis), "1"(packed));
                base = scratch.anchor;
                __asm__ ("" : "=r"(axis), "=r"(base) : "0"(axis), "1"(base));
                packed |= axis;
                scratch.offset.packed = packed;
                offX = scratch.offset.component[0];
                offY = scratch.offset.component[1];
                __asm__ ("" : "=r"(offX), "=r"(offY), "=r"(base)
                            : "0"(offX), "1"(offY), "2"(base));
                scratch.translated.packed = base;
                baseX = scratch.translated.component[0];
                baseY = scratch.translated.component[1];
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                baseX += offX;
                baseY += offY;
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                ((ScreenPosition *)&scratch.translated)->component[0] = baseX;
                ((ScreenPosition *)&scratch.translated)->component[1] = baseY;
                screen = scratch.translated.packed;
                switch (corner) {
                case 0:
                    packet[4] = screen;
                    break;
                case 1:
                    packet[5] = screen;
                    break;
                case 2:
                    packet[6] = screen;
                    break;
                case 3:
                    packet[7] = screen;
                    break;
                }
            } while (++corner < 4);
        }

        {
            register uint32_t mask __asm__("$3") = 0x00ff0000;
            register uint32_t color __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            color = *(uint32_t *)(entry + 68);
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            mask |= 0xffff;
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            if (color & mask) {
                register uint32_t half __asm__("$5") = 0x007f7f7f;
                register uint32_t polygon __asm__("$4") = 0x38000000;
                register uint32_t fade __asm__("$3");
                __asm__ ("" : "=r"(half), "=r"(polygon) : "0"(half), "1"(polygon));
                color = *(uint32_t *)(entry + 52);
                fade = *(uint32_t *)(entry + 68);
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                color = ((color >> 1) & half) | polygon;
                fade >>= 1;
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                *(uint32_t *)(entry + 52) = color;
                color = entry[55];
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                fade &= half;
                *(uint32_t *)(entry + 76) = fade;
                *(uint32_t *)(entry + 68) = fade;
                *(uint32_t *)(entry + 60) = fade;
                __asm__ ("" : "=r"(color) : "0"(color) : "memory");
                entry[55] = color | 2;
            } else if (*(int32_t *)(entry + 4) >= 3686 && *(uint32_t *)entry) {
                RadarUpdateBrightThreat(iface, index, x, y);
            } else if (*(uint32_t *)(entry + 40)) {
                EGSDisplayDeletePoly(*(SfAddress *)(iface + 28), entry + 40);
            }
        }
    } while (++index < 12);
}
