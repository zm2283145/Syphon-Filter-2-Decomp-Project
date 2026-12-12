#include "sf/recovered.h"

int32_t iAnimateBinoculars(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void TextMoveString(uint32_t, int32_t, int32_t);
    uint8_t *base = iface + 3164;
    uint8_t *poly;
    int32_t i, rx, ry, angle;
    int32_t level, sine, cosine, x, y, outer_x, outer_y;
    uint32_t dark, light, text;

    if (WORD(iface, 60) < 0 && WORD(iface, 4136))
        return WORD(iface, 96) == 6;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 60)))
        return 0;
    level = WORD(iface, 60);
    if (show) {
        if (!level) {
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; i++) {
                uint8_t *poly = base + (972 + i * 32);
                WORD(poly, 12) = 0x28000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
            for (i = 0; i < 7; i++) {
                uint8_t *poly = base + (1804 + i * 28);
                WORD(poly, 12) = 0x20000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x3c3c80, 12, level);
    light = iInterpColor(0xe77e6b, 0x8080ff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x2020d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);

    /* Each arc segment has a quad and its mirror across the screen centre. */
    poly = base + 972;
    for (i = 0; i <= 13; i++) {
        angle = i * 2048 / 13 - 1024;
        rx = 150;
        ry = 165;
        rx = 230 - level * rx / 12;
        ry = 230 - level * ry / 12;
        sine = rsin(angle);
        cosine = rcos(angle);
        x = cosine * rx / 4096 + 60;
        y = sine * ry / 4096;
        angle = -2048;
        angle = -1024 - i * angle / 13;
        sine = rsin(angle);
        cosine = rcos(angle);
        outer_x = cosine * 230 / 4096;
        outer_y = sine * 230 / 4096;
        if (i) {
            WORD(poly, 24) = XY(x, y);
            WORD(poly, 28) = XY(outer_x, outer_y);
            WORD(poly, 56) = XY(-x, y);
            WORD(poly, 60) = XY(-outer_x, outer_y);
            poly += 64;
        } else {
            WORD(base, 1988) = XY(outer_x, outer_y);
            WORD(base, 1992) = XY(x, y);
            WORD(base, 1996) = XY(-x, y);
            if (WORD(iface, 84) != -1) {
                int32_t top = WORD(iface, 8) + 2;
                TextMoveString(WORD(iface, 84), WORD(iface, 4), y + top);
            }
        }
        if (i < 13) {
            WORD(poly, 16) = XY(x, y);
            WORD(poly, 20) = XY(outer_x, outer_y);
            WORD(poly, 48) = XY(-x, y);
            WORD(poly, 52) = XY(-outer_x, outer_y);
        }
    }
    {
        uint8_t *poly = base + 1804;
        int32_t x, y, angle, rx, ry, sine, cosine;

        for (i = 0; i <= 3; i++) {
            angle = 553;
            rx = 150;
            ry = 165;
            angle = i * angle / 3 + 1024;
            rx = 230 - level * rx / 12;
            ry = 230 - level * ry / 12;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = cosine * rx / 4096 + 60;
            y = sine * ry / 4096;
            if (x < 0) {
                y -= x;
                x = 0;
            }
            if (i) {
                WORD(poly, 20) = XY(x, y);
                WORD(poly, 48) = XY(-x, y);
                poly += 56;
            }
            if (i < 3) {
                WORD(poly, 16) = XY(x, y);
                WORD(poly, 44) = XY(-x, y);
                WORD(poly, 24) = 230 << 16;
                WORD(poly, 52) = 230 << 16;
            }
        }
    }
    return 1;
#undef WORD
#undef XY
}
