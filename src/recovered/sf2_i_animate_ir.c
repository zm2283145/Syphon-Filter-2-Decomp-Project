#include "sf/recovered.h"

int32_t iAnimateIR(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) do { if (!WORD(p, 0)) EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern int InterfaceIRView(char *, int);
    extern int32_t gInfraredMode;
    extern void iDeleteDoodads(uint8_t *);
    uint32_t shade, color;
    uint8_t *base = iface + 3164;
    uint8_t *p;
    int32_t i, level, angle, sine, cosine, x, y, ox, oy;

    if (WORD(iface, 48) < 0) {
        for (i = 0; i < 24; ++i)
            if (WORD(base + i * 32, 972))
                return WORD(iface, 96) == 3;
        for (i = 0; i < 8; ++i)
            if (WORD(base + i * 28, 1804))
                return WORD(iface, 96) == 3;
        for (i = 0; i < 4; ++i)
            if (WORD(base + i * 28, 2028))
                return WORD(iface, 96) == 3;
    }
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 48)))
        return 0;
    level = WORD(iface, 48);
    if (show) {
        if (!level) {
            int32_t left, right, top, bottom;
            uint8_t *tri;
            for (i = 0; i < 24; ++i) {
                p = base + (972 + i * 32);
                if (i == 20)
                    HALF(p, 6) = 2;
                else if (!i)
                    HALF(p, 6) = 0;
                if (i < 20) {
                    WORD(p, 12) = 0x2840ff40;
                    HALF(p, 4) = 2;
                } else {
                    WORD(p, 12) = 0x28000000;
                    HALF(p, 4) = 7;
                }
                base[i * 32 + 987] |= 2;
                ADD(p);
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
                HALF(p, 4) = 7;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 2;
                ADD(p);
            }
            for (i = 0; i < 4; ++i) {
                p = base + (2028 + i * 28);
                WORD(p, 12) = 0x5040ff40;
                WORD(p, 20) = WORD(p, 24) = 0;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 1;
                ADD(p);
            }
            WORD(iface, 84) = gInfraredMode;
            InterfaceIRView((char *)iface, 1);
            WORD(iface, 3160) = 3;
            left = WORD(iface, 12) - 50;
            right = WORD(iface, 20) + 50;
            top = WORD(iface, 16) - 50;
            bottom = WORD(iface, 24) + 50;
            WORD(base, 1628) = XY(left, top);
            WORD(base, 1632) = XY(right, top);
            WORD(base, 1636) = XY(left, -70);
            WORD(base, 1640) = XY(right, -70);
            WORD(base, 1660) = XY(left, 70);
            WORD(base, 1664) = XY(right, 70);
            WORD(base, 1668) = XY(left, bottom);
            WORD(base, 1672) = XY(right, bottom);
            WORD(base, 1692) = XY(left, -70);
            WORD(base, 1696) = XY(left, 70);
            WORD(base, 1700) = XY(-120, -70);
            WORD(base, 1704) = XY(-120, 70);
            WORD(base, 1724) = XY(120, -70);
            WORD(base, 1728) = XY(120, 70);
            WORD(base, 1732) = XY(right, -70);
            WORD(base, 1736) = XY(right, 70);
            angle = 0;
            tri = base + 1804;
            ox = 120;
            oy = 60;
            for (i = 0; i < 3; ++i) {
                if (i) {
                    angle += 512;
                    sine = rsin(angle);
                    cosine = rcos(angle);
                    ox = cosine * 12 / 4096;
                    ox += 108;
                    oy = sine * 10 / 4096;
                    oy += 60;
                    WORD(tri, 24) = XY(-ox, -oy);
                    WORD(tri, 52) = XY(-ox, oy);
                    WORD(tri, 80) = XY(ox, -oy);
                    WORD(tri, 108) = XY(ox, oy);
                    tri += 112;
                }
                if (i < 2) {
                    WORD(tri, 20) = XY(-ox, -oy);
                    WORD(tri, 48) = XY(-ox, oy);
                    WORD(tri, 76) = XY(ox, -oy);
                    WORD(tri, 104) = XY(ox, oy);
                    ox = 120;
                    oy = 70;
                    WORD(tri, 16) = XY(-ox, -oy);
                    WORD(tri, 44) = XY(-ox, oy);
                    WORD(tri, 72) = XY(ox, -oy);
                    WORD(tri, 100) = XY(ox, oy);
                }
            }
        } else if (level == 12) {
            for (i = 20; i < 24; ++i) {
                p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
        InterfaceIRView((char *)iface, WORD(iface, 84));
        WORD(iface, 84) = 0;
        WORD(iface, 3160) = 3;
        return 0;
    }
    if (level < 12) {
        union PrimitiveColor {
            uint32_t rgb;
            uint8_t bytes[4];
        };
        color = level * 255 / 12 * level / 12;
        shade = (uint8_t)color;
        color = (shade << 16) | (shade << 8) | shade | 0x28000000;
        {
            struct Quad {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[4];
            } *prim = (struct Quad *)(base + 1612);
            for (i = 0; i < 4; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
        color = (color & 0xffffff) | 0x20000000;
        {
            struct Triangle {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[3];
            } *prim = (struct Triangle *)(base + 1804);
            for (i = 0; i < 8; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
    }
    {
        p = base + 972;
        level = level * -1024 / 12;
        sine = 0;
        cosine = 4096;
        x = 30;
        ox = 34;
        y = 0;
        oy = 0;
        for (i = 0; i <= 10; i++) {
            if (i) {
                angle = i * level / 10;
                sine = rsin(angle);
                cosine = rcos(angle);
                x = cosine * 30 / 4096;
                ox = cosine * 34 / 4096;
                y = sine * 25 / 4096;
                oy = sine * 28 / 4096;
                WORD(p, 24) = XY(x, y);
                WORD(p, 56) = XY(-x, -y);
                WORD(p, 28) = XY(ox, oy);
                WORD(p, 60) = XY(-ox, -oy);
                p += 64;
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2044) = XY(dx, dy);
                WORD(base, 2072) = XY(-dx, -dy);
            }
            if (i < 10) {
                WORD(p, 16) = XY(x, y);
                WORD(p, 48) = XY(-x, -y);
                WORD(p, 20) = XY(ox, oy);
                WORD(p, 52) = XY(-ox, -oy);
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2100) = XY(dx, dy);
                WORD(base, 2128) = XY(-dx, -dy);
            }
        }
    }
    return 1;
#undef ADD
#undef HALF
#undef WORD
#undef XY
}
