#include "sf/recovered.h"

int iModifyAnimateFactor(unsigned char increase, int *factor)
{
    if (increase) {
        if (*factor >= 12)
            return 0;
        *factor += 1;
    } else {
        if (*factor < 0)
            return 0;
        *factor -= 1;
    }
    return 1;
}

/* iAnimateRegular (SF2 0x8005D748, 1884 bytes; SYPHON.MAP name): per-tick zoom step of the regular (non-scope) target
 * interface - radar on/off, the four status lines (iCreateLines at +3176), the two corner boxes (+2316, 32-byte
 * records), the bracket triangle (+2380) and the five bracket lines (+2416, 24-byte line records) offset from the packed
 * centre at +740, then the weapon bar lines and iInterfaceWeaponPlace / iInterfaceCountdownPlace. Same shape as SF1's
 * matched radar-view step func_8004146C (w/h reused for each box, line[i] indexed by the counter so loop.c keeps the
 * line pointer with 16/20 offsets); AddXY is the packed halfword add of SF1's iPointAdd on by-value (addressable) words.
 * Struct and field names are local guesses (offset-named where unknown). */

/* iAnimateRegular: zoom step of the regular target interface (radar, status lines, corner boxes, bracket lines, weapon bar) */
typedef struct SfRgBox { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy[4]; } SfRgBox; typedef struct SfRgTri { int32_t link; int32_t unk04; uint32_t tag; uint32_t rgb0; uint32_t xy0; uint32_t rgb1; uint32_t xy1; uint32_t rgb2; uint32_t xy2; } SfRgTri; typedef struct SfRgLine { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy0, xy1; } SfRgLine; static inline uint32_t AddXY(uint32_t a, uint32_t b) { /* FORCED: address_taken_param_view - halfword adds through (int16_t *) views of the by-value words (a struct view gives 19 differing lines) */ ((int16_t *)&a)[0] += ((int16_t *)&b)[0]; ((int16_t *)&a)[1] += ((int16_t *)&b)[1]; return a; } int32_t iAnimateRegular(uint8_t *iface, uint8_t show)
{
    /* FORCED: the delete loop is a goto loop (a for/while loop lets loop.c reduce the offset to a pointer giv; retail keeps n and offset bivs with addu a1,s4,s0), and the zero clamp of length is spelled as a block-local t/mask/and (every if/?:/MAX form folds to MAX and branches; retail has slt/negu/and) */
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define UWORD(p, n) (*(uint32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    extern void iDeleteTargetCursor(uint8_t *iface);
    extern int32_t iModifyAnimateFactor(uint8_t show, int32_t *factor);
    extern void InterfaceWeaponSelect(uint8_t *iface, int32_t a, int32_t b);
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern uint8_t *iCreateLines(uint8_t *lines, int32_t count, uint32_t color, int32_t flag, uint8_t *display);
    extern void iInterfaceWeaponPlace(uint8_t *iface);
    extern void iInterfaceCountdownPlace(uint8_t *iface);
    uint32_t center;
    int32_t step, w, h, length, n;
    uint8_t *lines;
    SfRgBox *box;
    SfRgTri *tri;
    SfRgLine *line;

    if (!((3969 >> WORD(iface, 96)) & 1) && !show) {
        iDeleteTargetCursor(iface);
        show = 1;
    }
    if (WORD(iface, 40) < 0 && (WORD(iface, 80) > 0 || WORD(iface, 76) > 0))
        return WORD(iface, 96) == 1;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 40)))
        return 0;
    step = WORD(iface, 40);
    lines = iface + 3164;
    if (!show) {
        InterfaceWeaponSelect(iface, 0, 0);
        if (step < 0) {
            if (!gMultiPlayerFlag)
                iInterfaceRadarDeactivate(iface);
            {
                int32_t offset;
                uint8_t *p;

                /* FORCED: goto loop (see above) */
                n = 0;
                offset = 12;
            next:
                p = lines + offset;
                if (WORD(p, 0))
                    EGSDisplayDeletePoly(UWORD(iface, 28), p);
                n++;
                offset += 24;
                if (n < 4)
                    goto next;
            }
            return 0;
        }
        iDeleteTargetCursor(iface);
    } else if (step == 0) {
        uint32_t x, y, temp, p0, p1, p2, p3, p4, p5, c0, c1, c2, c3, c4;

        if (!gMultiPlayerFlag)
            iInterfaceRadarActivate(iface);
        iCreateLines(iface + 3176, 4, UWORD(iface, 3164), 1, *(uint8_t **)(iface + 28));
        x = UWORD(iface, 12);
        y = UWORD(iface, 16);
        temp = y + 6;
        p0 = temp << 16;
        temp = y + 10;
        p1 = temp << 16;
        temp = y + 21;
        p2 = temp << 16;
        temp = y + 25;
        p3 = temp << 16;
        temp = y + 36;
        p4 = temp << 16;
        temp = y + 40;
        x += 7;
        x = (uint16_t)x;
        c0 = x | p0;
        c1 = x | p1;
        c2 = x | p2;
        c3 = x | p3;
        c4 = x | p4;
        p5 = x | (temp << 16);
        UWORD(iface, 164) = c0;
        UWORD(iface, 160) = c0;
        UWORD(iface, 132) = c0;
        UWORD(iface, 128) = c0;
        UWORD(iface, 172) = c1;
        UWORD(iface, 168) = c1;
        UWORD(iface, 140) = c1;
        UWORD(iface, 136) = c1;
        UWORD(iface, 196) = c2;
        UWORD(iface, 192) = c2;
        UWORD(iface, 204) = c3;
        UWORD(iface, 200) = c3;
        UWORD(iface, 228) = c4;
        UWORD(iface, 224) = c4;
        UWORD(iface, 236) = p5;
        UWORD(iface, 232) = p5;
    }
    center = UWORD(iface, 740);
    box = (SfRgBox *)(iface + 2316);
    tri = (SfRgTri *)(iface + 2380);
    w = step * 2;
    h = step * 20 / 12;
    box[0].xy[0] = AddXY(center, XY(-w, -h));
    box[0].xy[1] = AddXY(center, XY(w, -h));
    box[0].xy[2] = AddXY(center, XY(-w, h));
    box[0].xy[3] = AddXY(center, XY(w, h));
    tri->xy1 = AddXY(center, XY(-w, -h));
    tri->xy2 = AddXY(center, XY(w, -h));
    line = (SfRgLine *)(iface + 2416);
    line->xy0 = AddXY(center, XY(-w, 0));
    line->xy1 = AddXY(center, XY(w - 1, 0));

    w = step * 18 / 12 * step / 12;
    h = step * 15 / 12 * step / 12;
    box[1].xy[0] = AddXY(center, XY(-w, -h));
    box[1].xy[1] = AddXY(center, XY(w, -h));
    box[1].xy[2] = AddXY(center, XY(-w, h));
    box[1].xy[3] = AddXY(center, XY(w, h));

    /* FORCED: clamp spelled as t/mask/and (see above) */
    {
        int32_t t = h - 7;
        int32_t mask = -(t > 0);

        length = t & mask;
    }
    w = length ? 9 : 0;
    for (n = 1; n < 5; n++) {
        line[n].xy0 = AddXY(center, XY((n & 1) ? w : -w, (n & 1) ? length : -length));
        line[n].xy1 = AddXY(center, XY((n & 2) ? w : -w, (n & 2) ? -length : length));
    }
    if (!gMultiPlayerFlag) {
        uint32_t x, y;
        int32_t len;

        x = UWORD(iface, 12);
        y = UWORD(iface, 16) + 6;
        UWORD(lines, 28) = XY(x, y);
        len = (step << 2) / 12 * 4 - 12;
        UWORD(lines, 32) = XY(x, y + step * 30 / 12);
        line = (SfRgLine *)(lines + 12);
        for (n = 1; n < 4; n++) {
            if (len > 0) {
                line[n].xy0 = XY(x + 1, y);
                line[n].xy1 = XY(x + len, y);
            } else {
                line[n].xy1 = 0x04000400;
                line[n].xy0 = 0x04000400;
            }
            y += 15;
        }
    }
    iInterfaceWeaponPlace(iface);
    if (WORD(iface, 3140) != -1)
        iInterfaceCountdownPlace(iface);
    return 1;
#undef WORD
#undef UWORD
#undef XY
}

/* Sweep round 42: fresh MAIN routine authored from the SF2 retail control
 * flow. Compiled with plain gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256. Callee aliases sit inside the function body. */

/* ===== iAnimateScopeNoZoom (SF2 0x8005DEA4) ===== */
/* January SYPHON.MAP name (same 0x28C-byte span; retail sits 0x770 above the
 * prototype here, and the next routine lands on retail 0x8005E130 just as
 * iAnimateIR follows it in the map). Animates the four-line scope crosshair:
 * when hiding, waits for the first two lines to leave the display list;
 * otherwise steps the animate factor, builds and adds the LineG prims on the
 * first frame of a show, sizes the cross arms from the scope box for the
 * first nine steps, and from step eight fades the line colour with
 * iInterpColor. */
int32_t iAnimateScopeNoZoom(uint8_t *obj, uint8_t arg1)
{
    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfLineG(uint8_t *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayBuildLineG");
    extern int32_t sfInterp(int32_t, int32_t, int32_t, int32_t) __asm__("iInterpColor");
    extern void sfDelDoodads(uint8_t *) __asm__("iDeleteDoodads");
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t a;
    int32_t d;
    int32_t x;
    int32_t color;

    base = obj + 0xC5C;
    if (*(int32_t *)(obj + 0x2C) < 0) {
        for (i = 0; i < 2; i++) {
            if (*(int32_t *)(base + i * 0x1C + 0x7EC) != 0) {
                return *(int32_t *)(obj + 0x60) == 2;
            }
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x2C)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x2C);
    if (arg1 != 0) {
        if (level == 0) {
            color = 0x5000FF00;
            for (i = 0; i < 4; i++) {
                p = base + 0x7EC + i * 0x1C;
                sfLineG(p, color, 0x04000400, 0x04000400, 0);
                *(uint8_t *)(p + 0xF) |= 2;
                if (i == 0) {
                    *(int16_t *)(p + 6) = 1;
                }
                if (*(int32_t *)p == 0) {
                    sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
        }
    } else if (level < 0) {
        sfDelDoodads(obj);
        return 0;
    }
    if (level < 9) {
        a = *(int32_t *)(obj + 0x14) + 0x18;
        *(int32_t *)(base + 0x804) = a & 0xFFFF;
        *(int32_t *)(base + 0x820) = -a & 0xFFFF;
        d = (*(int32_t *)(obj + 0x14) + 0x1D) * level / 8;
        x = (a - d) & 0xFFFF;
        d -= a;
        d &= 0xFFFF;
        *(int32_t *)(base + 0x7FC) = x;
        *(int32_t *)(base + 0x818) = d;
        a = *(int32_t *)(obj + 0x18) + 0x14;
        *(int32_t *)(base + 0x83C) = a << 16;
        *(int32_t *)(base + 0x858) = -a << 16;
        d = (*(int32_t *)(obj + 0x18) + 0x18) * level / 8;
        x = (a - d) << 16;
        d -= a;
        d <<= 16;
        *(int32_t *)(base + 0x834) = x;
        *(int32_t *)(base + 0x850) = d;
    }
    if (level >= 8) {
        color = sfInterp(0xFF00, 0x106010, 4, level - 8);
        color |= 0x50000000;
        for (i = 0; i < 4; i++) {
            p = base + 0x7EC + i * 0x1C;
            *(int32_t *)(p + 0xC) = color;
            *(uint8_t *)(p + 0xF) |= 2;
        }
    }
    return 1;
}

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

/* Authored name: an 8-byte stub returning zero (same shape as ssXAIsDone). */
uint32_t sf_return_zero_8005E98C(void)
{
    return 0;
}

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

int32_t iAnimateMenu(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) EGSDisplayAddPoly((uint8_t *)gTextCamera, (p))
#define ACTIVE(p) WORD((p), 0)
#define ENABLE(n) do { if (!ACTIVE(base + (n))) ADD(base + (n)); } while (0)
#define DISABLE(n) do { if (ACTIVE(base + (n))) EGSDisplayDeletePoly(gTextCamera, base + (n)); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void InterfaceSetupBorder(int32_t, const uint8_t *, uint8_t *, uint8_t *, const uint8_t *);
    extern void InterfaceSetupGrid(uint8_t *, int, int, int, int, int, int, int, int);
    extern void InterfaceAnimateGrid(int, int, int, uint32_t *);
    extern void InterfaceAnimateBorder(int, int, uint32_t *, uint32_t *);
    extern void iInterfaceUpdateRadar(uint8_t *);
    extern uint8_t *MenuGlobal_80114920;
    extern const uint8_t D_8010A4D0[];
    uint8_t *base = iface + 3164;
    uint8_t *menu, *line;
    int32_t i, step, phase, old_count, count;

    if (!MenuGlobal_80114920)
        return show;
    if (WORD(iface, 64) < 0) {
        uint8_t active = WORD(iface, 96) == 7;
        for (i = 0; i < 6; i++) {
            if (WORD(base + i * 24, 108))
                return active;
        }
    }
    step = WORD(iface, 64);
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 64)))
        return 0;
    old_count = step > 0 ? step * 2 : 0;
    step = WORD(iface, 64);
    phase = step * 30 / 12;
    count = step * 2;
    menu = MenuGlobal_80114920;
    if (step <= 0) {
        if (show) {
            InterfaceSetupBorder(30, D_8010A4D0, menu + 19672, menu + 21112, menu + 0x1d958);
            WORD(menu, 19688) = XY(40, -80);
            WORD(menu, 19704) = XY(44, -86);
            InterfaceSetupGrid(menu + 22552, 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + 23368, 10, 8, 39, 160, -89, -3, 5, 8);
            EGSDisplayBuildLineF(base + 108, 0xf060f0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; i++)
                EGSDisplayBuildLineF(base + (108 + i * 24), 0xb4645a, 0x04000400, 0x04000400);
            ENABLE(108);
            return 1;
        }
        if (step < 0)
            return 0;
    }
    if (WORD(iface, 2316))
        iInterfaceUpdateRadar(iface);
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + 19672), (uint32_t *)(menu + 21112));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + 22552));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + 23368));
    line = menu + 21784;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + 21904;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    if (show) {
        /* Each new phase also extends the lines started in the earlier phases. */
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            ENABLE(132);
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + (phase - 26) * -56 / 4, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            ENABLE(180);
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + (phase - 10) * -115 / 20, 97);
            /* fall through */
        case 8: case 9:
            ENABLE(204);
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + (phase - 8) * 8 / 22);
            /* fall through */
        case 6: case 7:
            ENABLE(228);
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + (phase - 6) * -81 / 24);
        }
        ENABLE(156);
        WORD(base, 172) = XY(35, -95);
        WORD(base, 176) = XY(35 + phase * 78 / 30, -95);
        line = menu + 23800;
        for (i = old_count; i < count; i++)
            ADD(line + i * 24);
        if (i < 12) {
            WORD(base, 124) = WORD(line + i * 24, 16);
            WORD(base, 128) = WORD(line + i * 24, 20);
        } else {
            EGSDisplayDeletePoly(gTextCamera, base + 108);
        }
    } else {
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            i = (phase - 25) * -56 / 5;
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + i, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            i = (phase - 9) * -115 / 21;
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + i, 97);
            /* fall through */
        case 8: case 9:
            i = (phase - 8) * 8 / 22;
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + i);
            /* fall through */
        case 6: case 7:
            i = (phase - 5) * -81 / 25;
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + i);
            break;
        default:
            DISABLE(132);
            DISABLE(180);
            DISABLE(204);
            DISABLE(228);
        }
        if (step <= 0) {
            DISABLE(156);
        } else {
            i = phase * 78 / 30;
            WORD(base, 172) = XY(35, -95);
            WORD(base, 176) = XY(35 + i, -95);
        }
        {
            uint8_t *lines = menu + 23800;
            for (i = count; i < old_count; i++)
                EGSDisplayDeletePoly(gTextCamera, lines + i * 24);
        }
        DISABLE(108);
    }
    return 1;
#undef DISABLE
#undef ENABLE
#undef ACTIVE
#undef ADD
#undef XY
#undef WORD
}

/* iAnimateLoading: SYPHON.MAP name. Steps the loading screen's animate factor (+68) up or down and, while it is still
 * changing, animates the loading screen with it; returns 0 once the factor stops changing. */
unsigned char iAnimateLoading(char *screen, unsigned char increase)
{
    extern unsigned char iModifyAnimateFactor(unsigned char, int *);
    extern unsigned char AnimateLoadingScreen(unsigned char, int);
    return iModifyAnimateFactor(increase, (int *)(screen + 0x44)) ? AnimateLoadingScreen(increase, *(int *)(screen + 0x44)) : 0;
}

unsigned char iAnimateTitle(char *animate, unsigned char increase)
{
    extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
    extern unsigned char AnimateTitleMode(unsigned char increase, int factor);
    int result;
    if (iModifyAnimateFactor(increase, (int *)(animate + 0x48)))
        result = AnimateTitleMode(increase, *(int *)(animate + 0x48));
    else
        result = 0;
    return result;
}

/* iAnimateLetterbox: Steps the letterbox bars toward their target heights for the current interface mode and reports whether the animation is still running. */
int32_t iAnimateLetterbox(uint8_t *obj, uint8_t arg1)
{
    static inline int32_t sfLbAdd(int32_t a, int32_t b)
{
    ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
    ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
    return a;
}

typedef struct SfLbPoly { int32_t link; int16_t f4, f6; int32_t tag; int32_t code; int32_t xy0, xy1, xy2, xy3; } SfLbPoly;

    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfDelPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayDeletePoly");
    uint8_t *base;
    uint8_t *p;
    SfLbPoly *q;
    int32_t i;
    int32_t level;
    int32_t mode;
    int32_t h;

    base = obj + 0xC5C;
    mode = *(int32_t *)(obj + 0x60);
    if (mode == 11) {
        return 0;
    }
    if (*(int32_t *)(obj + 0x4C) < 0) {
        uint8_t busy = mode == 10;
        for (i = 0; i < 16; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                return busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            return busy;
        }
    }
    if (*(int32_t *)(obj + 0x50) >= 10) {
        level = *(int32_t *)(obj + 0x4C);
        if (arg1 != 0) {
            if (level < 11) {
                *(int32_t *)(obj + 0x4C) = 11;
            }
        } else if (level > 0) {
            *(int32_t *)(obj + 0x4C) = 0;
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x4C)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x4C);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x3CC) == 0) {
            int32_t x0, y0, x1, y1;
            int32_t c00, c10, c01, c11;
            x0 = *(int32_t *)(obj + 0xC) - 22;
            y0 = *(int32_t *)(obj + 0x10) - 18;
            x1 = *(int32_t *)(obj + 0x14) + 22;
            y1 = *(int32_t *)(obj + 0x18) + 18;
            c00 = (x0 & 0xFFFF) | (y0 << 16);
            c10 = (x1 & 0xFFFF) | (y0 << 16);
            c01 = (x0 & 0xFFFF) | (y1 << 16);
            c11 = (x1 & 0xFFFF) | (y1 << 16);
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 4) = 0;
                *(int32_t *)(p + 0x10) = c00;
                *(int32_t *)(p + 0x14) = c10;
                *(int32_t *)(p + 0x18) = c01;
                *(int32_t *)(p + 0x1C) = c11;
                *(int32_t *)(p + 0xC) = 0x28202020;
                *(int16_t *)(p + 6) = 2;
                *(uint8_t *)(p + 0xF) |= 2;
                sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
        if (level == 12) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int32_t *)(p + 0xC) = 0x28000000;
                *(uint8_t *)(p + 0xF) &= ~2;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int32_t *)(p + 0xC) = 0x28202020;
            *(uint8_t *)(p + 0xF) |= 2;
        }
        if (level < 0) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 4;
                if (*(int32_t *)p != 0) {
                    sfDelPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
            return 0;
        }
    }
    h = 50;
    q = (SfLbPoly *)(base + 0x3CC);
    for (i = 0; i < 8; i++) {
        h = h * level / 12;
        q->xy2 = sfLbAdd(q->xy0, h << 16);
        q->xy3 = sfLbAdd(q->xy1, h << 16);
        q++;
        q->xy0 = sfLbAdd(q->xy2, -h << 16);
        q->xy1 = sfLbAdd(q->xy3, -h << 16);
        q++;
    }
    return 1;
}

/* sf_func_80060798: Steps an object's animate factor; while a slot or timer is busy it reports whether state 11 is active, otherwise it adds or removes the object's 16th display poly (a rectangle 22x18 around its bounds) and sets the poly's grey shade from the factor. */
int32_t sf_func_80060798(uint8_t *obj, uint8_t arg1) {
    int32_t iModifyAnimateFactor(int32_t, int32_t *);
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t shade;

    base = obj + 0xC5C;
    if (*(int32_t *)(obj + 0x50) < 0) {
        for (i = 16; i < 17; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                goto busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            goto busy;
        }
    }
    if ((uint8_t)iModifyAnimateFactor(arg1, (int32_t *)(obj + 0x50)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x50);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x5CC) == 0) {
            for (i = 16; i < 17; i++) {
                int32_t x0, y0, x1, y1;
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 2;
                *(int16_t *)(p + 4) = 0;
                x0 = *(int32_t *)(obj + 0xC) - 22;
                y0 = *(int32_t *)(obj + 0x10) - 18;
                x1 = *(int32_t *)(obj + 0x14) + 22;
                y1 = *(int32_t *)(obj + 0x18) + 18;
                *(int32_t *)(p + 0x10) = (x0 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x14) = (x1 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x18) = (x0 & 0xFFFF) | (y1 << 16);
                *(int32_t *)(p + 0x1C) = (x1 & 0xFFFF) | (y1 << 16);
                EGSDisplayAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
    } else if (level < 0) {
        for (i = 16; i < 17; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int16_t *)(p + 6) = 4;
            if (*(int32_t *)p != 0) {
                EGSDisplayDeletePoly(*(SfAddress *)(obj + 0x1C), p);
            }
        }
        return 0;
    }
    shade = (level << 8) / 12;
    if (shade >= 256) {
        goto opaque;
    }
    {
        uint8_t c = shade;
        *(int32_t *)(base + 0x5D8) = (c << 16) | (c << 8) | c | 0x28000000;
    }
    *(uint8_t *)(base + 0x5DB) |= 2;
    goto done;
busy:
    return *(int32_t *)(obj + 0x60) == 11;
opaque:
    *(int32_t *)(base + 0x5D8) = 0x28000000;
done:
    return 1;
}

/* InterfaceSetMode: SYPHON.MAP name. With iface 0 applies the mode to both interfaces (the second one only gets modes
 * 0, 1, 10 and 11; otherwise mode 0) and returns the first interface's previous mode; otherwise switches the interface
 * to the mode (restarting its transition: +104 = 1, +100 = 13, +700 = -1) and returns the previous mode (+96). */
uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode)
{
    extern uint32_t gInterface[];
    uint32_t old;
    int i;

    if (iface == 0) {
        old = *(uint32_t *)(gInterface[0] + 96);
        for (i = 0; i < 2; i++) {
            if (gInterface[i]) {
                if (i == 0 || mode < 2 || mode - 10 < 2)
                    InterfaceSetMode(gInterface[i], mode);
                else
                    InterfaceSetMode(gInterface[i], 0);
            }
        }
    } else {
        if (mode != *(uint32_t *)(iface + 96)) {
            old = *(uint32_t *)(iface + 96);
            *(int32_t *)(iface + 104) = 1;
            *(int32_t *)(iface + 100) = 13;
            *(uint32_t *)(iface + 96) = mode;
            *(int32_t *)(iface + 700) = -1;
        } else {
            old = mode;
        }
    }
    return old;
}

/* iInterfaceSetScopeDoodads: SYPHON.MAP name. Places the three sniper-scope zoom ticks on an arc inside the client
 * region: the arc angle follows the camera's current zoom between its two move values. */
void iInterfaceSetScopeDoodads(uint8_t *iface, int zoom)
{
    extern void CameraGetMoveValue(uint8_t *a, uint8_t *b, int c, uint8_t *out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 224);
    uint8_t *mv;
    int w;
    int h;
    int angle = -398;
    int rx;
    int ry;
    int lo;
    int hi;
    int s;
    int c;
    int t;
    int rx2;
    int ry2;

    w = *(int *)(iface + 20) - *(int *)(iface + 12);
    if (w < 240) {
        rx = w / 2;
    } else {
        rx = 120;
    }
    h = *(int *)(iface + 24) - *(int *)(iface + 16);
    if (h < 180) {
        ry = h / 2;
    } else {
        ry = 90;
    }
    CameraGetMoveValue(*(uint8_t **)(cam + 164) + 156, *(uint8_t **)(cam + 164) + 188, *(int *)(*(uint8_t **)(cam + 164) + 4), cam + 168);
    mv = *(uint8_t **)(cam + 164);
    lo = *(int *)(cam + 176);
    CameraGetMoveValue(mv + 172, mv + 204, *(int *)(mv + 4), cam + 168);
    hi = *(int *)(cam + 176);
    angle = angle * (hi - zoom) / (hi - lo);

    t = angle - 170;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4984) = (uint16_t)((rx - 5) * c / 4096) | ((ry - 4) * s / 4096) << 16;
    t = angle - 181;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4988) = (uint16_t)((rx2 = rx - 10) * c / 4096) | ((ry2 = ry - 9) * s / 4096) << 16;
    t = angle - 159;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4992) = (uint16_t)(rx2 * c / 4096) | (ry2 * s / 4096) << 16;
}

void iInterfaceSetBinocularsDoodads(char *iface, int angle, int range)
{
    extern char sf_binoculars_format_8010a5f4[];
    extern int TextReplaceString(int, char *);
    char text[24];
    int string = *(int *)(iface + 0x54);
    if (string != -1) {
        angle = angle * 360 / 4096;
        if (angle < 0)
            angle += 360;
        sprintf(text, sf_binoculars_format_8010a5f4, angle, range);
        *(int *)(iface + 0x54) = TextReplaceString(string, text);
    }
}

void InterfaceSetSniperDoodads(uint8_t *iface)
{
    struct q { int v[4]; };
    extern void iInterfaceSetScopeDoodads(uint8_t *, int);
    extern void iInterfaceSetBinocularsDoodads(uint8_t *, int, int);
    struct q pos;
    int zoom;
    uint8_t *cam;
    int y;

    pos = *(struct q *)(*(uint8_t **)(*(uint8_t **)(iface + 32) + 224) + 64);
    cam = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 224) + 164);
    y = pos.v[1];
    if (*(int *)(cam + 4) == 0) {
        zoom = *(int *)(cam + 12);
    } else {
        *(struct q *)&zoom = *(struct q *)(cam + 12);
    }
    switch (*(int *)(iface + 96)) {
    case 4:
        iInterfaceSetScopeDoodads(iface, zoom);
        break;
    case 6:
        iInterfaceSetBinocularsDoodads(iface, y, 0xa6f99 / (zoom * zoom));
        break;
    }
}

void iInterfaceDoScope(uint8_t *input)
{
    typedef struct {
        uint8_t pad000[524];
        uint32_t buttons;
        uint8_t pad210[8];
        int16_t objectIndex;
    } Player;
    typedef struct {
        uint8_t pad000[340];
        int32_t text;
        uint8_t hint;
    } Scope;
    extern uint8_t **objects __asm__("gGobjArray");
    extern uint8_t multiplayer __asm__("gMultiPlayerFlag");
    extern const char *scopeMessages[];
    extern int32_t scopeWindows[];
    extern int32_t sprintf(char *, const char *, ...);
    extern int32_t TextIsStringShowing(int32_t);
    extern int32_t TextReplaceString(int32_t, const char *);
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t iModifyTargetAnimateFactor(uint8_t *, int32_t);
    extern int32_t rsin(int32_t);
    extern int32_t rcos(int32_t);
    register uint8_t *hud __asm__("$16") = input;
    register Scope *scope __asm__("$17");
    register uint32_t buttons __asm__("$18");
    register int32_t direction __asm__("$19");
    register Player *player __asm__("$5");
    register uint8_t *object __asm__("$2");
    int32_t index;
    const char *message;
    char label[16];
    register int32_t factor __asm__("$18");

#define WORD_AT(base, off) (*(uint32_t *)((base) + (off)))
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
/* The next projection starts while the prior corners are being packed. */
#define START_PRODUCT(a, b) \
    __asm__ volatile ("mult %0,%1" : : "r"(a), "r"(b) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
#define STEP_NONE() ((void)0)
#define WRITE_CORNER(base, off, value) (WORD_AT(base, off) = (value))
#define HOLD_CORNER(base, off, value) do { deferredCorner = (value); BIND1(deferredCorner); } while (0)
#define CORNERS(base, off, xCoord, yCoord, beginEarly, beginNext, finalCorner) do { \
        register int32_t px __asm__("$8") = (xCoord);         \
        register int32_t py __asm__("$7") = (yCoord);         \
        register uint32_t left __asm__("$3");                \
        register uint32_t right __asm__("$2");               \
        register uint32_t top __asm__("$5");                 \
        register uint32_t bottom __asm__("$4");              \
        register uint32_t topLeft __asm__("$2");             \
        register uint32_t topRight __asm__("$5");            \
        register uint32_t bottomRight __asm__("$2");         \
        beginEarly();                                        \
        left = (uint16_t)px;                                 \
        BIND1(left);                                         \
        top = (uint32_t)py << 16;                            \
        BIND1(top);                                          \
        topLeft = left | top;                                \
        BIND1(topLeft);                                      \
        beginNext();                                         \
        bottom = -py;                                        \
        BIND1(bottom);                                       \
        bottom <<= 16;                                       \
        left |= bottom;                                      \
        BIND1(left);                                         \
        WORD_AT((base), (off)) = topLeft;                    \
        right = (uint16_t)-px;                               \
        BIND1(right);                                        \
        topRight = right | top;                              \
        bottomRight = right | bottom;                        \
        BIND2(topRight, bottomRight);                       \
        WORD_AT((base), (off) + 24) = left;                   \
        WORD_AT((base), (off) + 48) = topRight;               \
        finalCorner((base), (off) + 72, bottomRight);         \
    } while (0)
/* The final corner is stored on both sides of the signed rounding branch. */
#define BIAS_AND_STORE(product, word)                        \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tsw %2,%1\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=m"(word)           \
                      : "r"(deferredCorner), "0"(product) : "memory")
#define BIAS_AND_COPY(product, source)                       \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tmove %1,%3\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=r"(heightCopy)     \
                      : "0"(product), "r"(source))
#define PROJECT(yLeft, yRight, prepare, arg) do {             \
        register int32_t xProduct __asm__("$6");              \
        register int32_t yProduct __asm__("$2");              \
        FINISH_PRODUCT(xProduct);                             \
        prepare(xProduct, arg);                               \
        START_PRODUCT(yLeft, yRight);                         \
        FINISH_PRODUCT(yProduct);                             \
        x = xProduct >> 12;                                   \
        if (yProduct < 0)                                     \
            yProduct += 4095;                                 \
        y = yProduct >> 12;                                   \
        BIND2(x, y);                                          \
    } while (0)

    __asm__ ("" : "=r"(hud) : "0"(hud));
    message = 0;
    __asm__ ("" : "=r"(message) : "0"(message) : "$17");
    player = *(Player **)(hud + 32);
    index = player->objectIndex;
    buttons = player->buttons;
    object = objects[index];
    __asm__ ("" : "=r"(hud), "=r"(object), "=r"(buttons)
                : "0"(hud), "1"(object), "2"(buttons));
    scope = (Scope *)(hud + 2600);
    if (index >= 0 && (object[38] == 2 || multiplayer)) {
        if (buttons & 1) {
            if (hud[2944] != 1) {
                hud[2944] = 1;
                message = scopeMessages[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[2944] != 5) {
                hud[2944] = 5;
                message = scopeMessages[5];
            }
        } else if (buttons & 0x104) {
            if (hud[2944] != 3) {
                hud[2944] = 3;
                message = scopeMessages[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[2944] != 2) {
                hud[2944] = 2;
                message = scopeMessages[2];
            }
        } else if (hud[2944] != 4) {
            hud[2944] = 4;
            message = scopeMessages[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }

    __asm__ ("" : "=r"(scope) : "0"(scope));
    if (message) {
        sprintf(label, scopeMessages[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(scopeWindows[WORD_AT(hud, 0)], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }

    factor = WORD_AT(hud, 84);
    __asm__ ("" : "=r"(factor), "=r"(direction) : "0"(factor), "1"(direction));
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = WORD_AT(hud, 84);
        __asm__ ("" : "=r"(factor) : "0"(factor));
        if (factor >= 0) {
            register int32_t sine __asm__("$17") = rsin(512);
            register int32_t cosine __asm__("$9") = rcos(512);
            register int32_t angle __asm__("$19");
            register int32_t width __asm__("$4") = 7;
            register int32_t height __asm__("$10");
            register int32_t x __asm__("$8"), y __asm__("$7");
            register int32_t outerX __asm__("$8"), outerY __asm__("$7");
            register int32_t step __asm__("$8");
            register int32_t mode __asm__("$2");
            register int32_t divisor __asm__("$7");
            register int32_t numerator __asm__("$2");
            register uint8_t *corners __asm__("$20");
            register int32_t widthScale __asm__("$2"), heightScale __asm__("$3");
            register int32_t scaleTen __asm__("$7"), outerBase __asm__("$4");
            register int32_t widthCopy __asm__("$3"), heightCopy __asm__("$10");
            register uint32_t deferredCorner __asm__("$2");

            __asm__ ("" : "=r"(sine), "=r"(cosine), "=r"(width)
                        : "0"(sine), "1"(cosine), "2"(width));
            START_PRODUCT(cosine, width);
            angle = 512;
            corners = hud + 3272;
            BIND2(angle, corners);
            {
                register int32_t xProduct __asm__("$2");
                register int32_t yProduct __asm__("$3");
                FINISH_PRODUCT(xProduct);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\taddiu %1,$0,6\n\t"
                                  "addiu %0,%0,4095\n1:\n\t.set\treorder"
                                  : "=r"(xProduct), "=r"(height) : "0"(xProduct));
                START_PRODUCT(sine, height);
                FINISH_PRODUCT(yProduct);
                x = xProduct >> 12;
                if (yProduct < 0)
                    yProduct += 4095;
                y = yProduct >> 12;
                BIND2(x, y);
            }
#define STEP_INNER() START_PRODUCT(sine, width)
            CORNERS(hud, 3288, x, y, STEP_NONE, STEP_INNER, HOLD_CORNER);
#undef STEP_INNER
            PROJECT(cosine, height, BIAS_AND_STORE, WORD_AT(hud, 3360));
            {
                register uint32_t left __asm__("$6") = (uint16_t)x;
                register uint32_t right __asm__("$5") = -x;
                register uint32_t top __asm__("$3"), bottom __asm__("$4");
                register uint32_t topLeft __asm__("$2");
                BIND2(left, right);
                __asm__ ("addiu %0,$0,4" : "=r"(mode));
                step = mode - factor;
                BIND1(step);
                top = (uint32_t)y << 16;
                bottom = -y;
                BIND2(top, bottom);
                __asm__ ("addiu %0,$0,4" : "=r"(divisor));
                topLeft = left | top;
                BIND1(topLeft);
                bottom <<= 16;
                left |= bottom;
                BIND1(left);
                right &= 65535;
                BIND1(right);
                top = right | top;
                right |= bottom;
                BIND2(top, right);
                WORD_AT(hud, 3384) = topLeft;
                WORD_AT(hud, 3408) = left;
                WORD_AT(hud, 3432) = top;
                WORD_AT(hud, 3456) = right;
                if (step < 4) {
                    numerator = (uint32_t)step << 9;
                    BIND1(numerator);
                    angle = numerator / divisor;
                }
            }
            sine = rsin(angle);
            cosine = rcos(angle);
            __asm__ ("" : "=r"(sine), "=r"(cosine) : "0"(sine), "1"(cosine));
            widthScale = factor << 3;
            BIND1(widthScale);
            if (widthScale < 0)
                widthScale += 3;
            scaleTen = 10;
            BIND1(scaleTen);
            START_PRODUCT(factor, scaleTen);
            widthScale >>= 2;
            outerBase = 20;
            BIND1(outerBase);
            FINISH_PRODUCT(heightScale);
            outerX = outerBase - widthScale;
            if (heightScale < 0)
                heightScale += 3;
            START_PRODUCT(cosine, outerX);
            widthScale = heightScale >> 2;
            BIND1(widthScale);
            outerY = outerBase - widthScale;
            __asm__ volatile ("move %0,%1" : "=r"(widthCopy) : "r"(outerX), "r"(outerY));
            PROJECT(sine, outerY, BIAS_AND_COPY, outerY);
#define STEP_OUTER() \
    __asm__ volatile ("mult %1,%2" : "=r"(px) : "r"(sine), "r"(widthCopy), "0"(px) : "memory")
            CORNERS(hud, 3292, x, y, STEP_OUTER, STEP_NONE, HOLD_CORNER);
#undef STEP_OUTER
            PROJECT(cosine, heightCopy, BIAS_AND_STORE, WORD_AT(hud, 3364));
            CORNERS(corners, 116, x, y, STEP_NONE, STEP_NONE, WRITE_CORNER);
        }
    }
#undef CORNERS
#undef PROJECT
#undef BIAS_AND_COPY
#undef BIAS_AND_STORE
#undef HOLD_CORNER
#undef WRITE_CORNER
#undef STEP_NONE
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef BIND2
#undef BIND1
#undef WORD_AT
}
