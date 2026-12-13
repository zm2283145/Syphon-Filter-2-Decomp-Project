#include "sf/recovered.h"

int32_t iAnimateScope(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ARC(n, a)                                                                                            \
    do {                                                                                                     \
        int32_t cosine;                                                                                      \
        int32_t angle;                                                                                       \
        angle = (a);                                                                                         \
        sine = rsin(angle);                                                                                  \
        cosine = rcos(angle);                                                                                \
        WORD(poly, n) = XY((cosine * width / 4096), (sine * height / 4096));                                 \
        WORD(poly, n + 4) = XY((cosine * 350 / 4096), (sine * 200 / 4096));                                  \
    } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t scopeWindows[];
    extern const char *scopeMessages[];
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern uint8_t *iCreateLines(uint8_t *, int, unsigned int, int, uint8_t *);
    uint8_t *base = iface + 3164;
    int32_t sx, sy;
    int32_t i, level, width, height, angle, sine, cosine, x, y, rx, ry;
    uint32_t dark, light, text;
    uint8_t *lines;

    if (WORD(iface, 52) < 0 && WORD(iface, 4136))
        return WORD(iface, 96) == 4;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 52)))
        return 0;
    level = WORD(iface, 52);
    sx = WORD(iface, 20) - WORD(iface, 12);
    width = sx < 240 ? sx / 2 : 120;
    sy = WORD(iface, 24) - WORD(iface, 16);
    height = sy < 180 ? sy / 2 : 90;
    if (show) {
        int32_t *slot = &scopeWindows[WORD(iface, 0)];
        if (*slot == -1) {
            int32_t window;
            int32_t left;
            int32_t top;
            left = WORD(iface, 4) + 4;
            top = WORD(iface, 8);
            window = TextAddWindow(left - width, top - 5, 100, 50);
            *slot = window;
            TextSetWindowMini(window, 1);
            TextSetWindowColor(window, 255, 174, 77);
            TextAddString(window, scopeMessages[6], 30, 0);
            TextAddString(window, scopeMessages[7], 20, 0);
            TextAddString(window, scopeMessages[8], 20, 0);
            TextAddString(window, scopeMessages[9], 25, 0);
        }
        if (!level) {
            register int priority __asm__("$23");
            uint32_t fill;
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; ++i) {
                uint8_t *p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
                *(int16_t *)(p + 4) = 7;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
            }
            i = 0;
            fill = 0x204daeff;
            priority = 7;
            for (; i < 1; ++i) {
                uint8_t *p = base + (1804 + i * 28);
                WORD(p, 12) = fill;
                *(int16_t *)(p + 4) = priority;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
                WORD(p, 16) = WORD(p, 20) = WORD(p, 24) = 0x04000400;
            }
            iCreateLines(base + 108, 21, 0x4daeff, 1, *(uint8_t **)(iface + 28));
        }
    } else {
        int32_t *slot = &scopeWindows[WORD(iface, 0)];
        if (*slot != -1) {
            TextRemoveWindowNow(*slot);
            *slot = -1;
        }
        WORD(iface, 4984) = WORD(iface, 4988) = WORD(iface, 4992) = 0x04000400;
        if (level < 0)
            iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x1e5080, 12, level);
    light = iInterpColor(0xe77e6b, 0x4daeff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x20d0d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);
    for (i = 0; i < 26; i++) {
        uint8_t *poly = base + (972 + i * 32);
        int32_t start = i * 12;
        if (show) {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = i * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 16) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 20) = packed;
            angle = (start + level) * 4096 / 312;
            phase = angle;
            ARC(24, phase);
        } else {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = (i + 1) * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 24) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 28) = packed;
            phase = start + 12;
            start = phase - level;
            angle = start * 4096 / 312;
            phase = angle;
            ARC(16, phase);
        }
    }
    {
        int32_t sine, cosine, angle;
        lines = base + 108;
        if (level > 4) {
            int32_t duration = 8;
            angle = level - 4 < duration ? (level - 4) * 512 / duration : 512;
        } else {
            angle = 0;
        }
        sine = rsin(angle);
        cosine = rcos(angle);
        rx = level < 4 ? level * 7 / 4 : 7;
        ry = level < 4 ? level * 6 / 4 : 6;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 16) = XY(x, y);
        WORD(lines, 40) = XY(x, -y);
        WORD(lines, 64) = XY(-x, y);
        WORD(lines, 88) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 112) = XY(x, y);
        WORD(lines, 136) = XY(x, -y);
        WORD(lines, 160) = XY(-x, y);
        WORD(lines, 184) = XY(-x, -y);
        rx = level < 4 ? level * 20 / 4 : 20;
        ry = level < 4 ? level * 20 / 4 : 20;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 20) = XY(x, y);
        WORD(lines, 44) = XY(x, -y);
        WORD(lines, 68) = XY(-x, y);
        WORD(lines, 92) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 116) = XY(x, y);
        WORD(lines, 140) = XY(x, -y);
        WORD(lines, 164) = XY(-x, y);
        WORD(lines, 188) = XY(-x, -y);
    }
    {
        uint8_t *segment = base + 300, *tick = base + 444;
        int32_t delta = level * -398 / 12;
        for (i = 0; i < 7; ++i) {
            int32_t x, y, sine;
            angle = i * delta / 6 - 170;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = (width - 10) * cosine / 4096;
            y = (height - 9) * sine / 4096;
            WORD(tick, 16) = XY(x, y);
            x = (width - 5) * cosine / 4096;
            y = (height - 4) * sine / 4096;
            angle = XY(x, y);
            WORD(tick, 20) = angle;
            tick += 24;
            if (i > 0) {
                WORD(segment, 20) = angle;
                segment += 24;
            }
            if (i < 6)
                WORD(segment, 16) = angle;
        }
    }
    return 1;
#undef ARC
#undef XY
#undef WORD
}
