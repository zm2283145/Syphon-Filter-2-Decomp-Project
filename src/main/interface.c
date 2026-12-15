#include "sf/recovered.h"

unsigned int iFadeColor(unsigned int target, unsigned int current)
{
    unsigned char *c = (unsigned char *)&current;
    unsigned char *t = (unsigned char *)&target;
    int i;
    for (i = 0; i < 3; i++) {
        if (c[i] < t[i]) {
            int goal = t[i] - 10;
            int value = c[i];
            if (value < goal)
                value = goal;
            c[i] = value;
        } else if (t[i] < c[i]) {
            int goal = t[i] + 10;
            int value = c[i];
            if (goal < value)
                value = goal;
            c[i] = value;
        }
    }
    return current;
}

uint32_t iInterpColor(uint32_t from_color, uint32_t to_color,
                      int32_t duration, int32_t phase)
{
    register const uint8_t *left __asm__("$5") = (const uint8_t *)&from_color;
    register uint8_t *right __asm__("$4") = (uint8_t *)&to_color;
    const uint8_t *end;
    uint32_t inverse;
    if (duration < phase) {
        int32_t quotient = phase / duration;
        register int32_t remainder __asm__("$3") = phase % duration;
        __asm__("" : "=r"(remainder) : "0"(remainder), "r"(quotient));
        phase = remainder;
        if (quotient & 1) {
            phase = (uint32_t)duration - (uint32_t)phase;
        }
    }
    inverse = (uint32_t)duration - (uint32_t)phase;
    end = right + 3;
    do {
        register int32_t channel __asm__("$2") = *left;
        register int32_t first __asm__("$3") =
            (int32_t)SF_LINEAR_PRODUCT((int32_t)inverse, channel);
        register int32_t second __asm__("$11");
        register int32_t mixed __asm__("$2");
        __asm__("" : "=r"(first) : "0"(first));
        channel = *right;
        second = (int32_t)SF_LINEAR_PRODUCT(phase, channel);
        __asm__("" : "=r"(second) : "0"(second));
        mixed = (uint32_t)first + (uint32_t)second;
        *right++ = mixed / duration;
        ++left;
    } while ((int32_t)(uintptr_t)right < (int32_t)(uintptr_t)end);
    return to_color;
}

uint8_t *iCreateLines(uint8_t *polys, int count, unsigned int color, int flag, uint8_t *display)
{
    uint8_t *p = polys;
    int i;
    color = (color & 0xffffff) | 0x40000000;
    for (i = 0; i < count; i++, p += 24) {
        EGSDisplayBuildLineF(p, color, 0x04000400, 0x04000400);
        if (flag)
            p[15] |= 2;
        else
            p[15] &= ~2;
        if (!*(int *)p && display)
            EGSDisplayAddPoly(display, p);
    }
    return polys;
}

/* iDeleteDoodads: SYPHON.MAP name (adapted from SF3's match; SF2 doodad block at +3164). Marks every interface doodad
 * (36 lines, 26 quads, 8 + 4 triangles) for deletion and removes the active ones from the display. */
void iDeleteDoodads(uint8_t *iface)
{
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[16]; } Doodad24;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[24]; } Doodad32;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[20]; } Doodad28;
    typedef struct {
        uint8_t pad[108];
        Doodad24 lines[36];
        Doodad32 quads[26];
        Doodad28 tris[8];
        Doodad28 marks[4];
    } DoodadSet;
    DoodadSet *set = (DoodadSet *)(iface + 3164);
    SfAddress camera = *(SfAddress *)(iface + 28);
    int i;

    for (i = 0; i < 36; i++) {
        Doodad24 *p = &set->lines[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 26; i++) {
        Doodad32 *p = &set->quads[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 8; i++) {
        Doodad28 *p = &set->tris[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 4; i++) {
        Doodad28 *p = &set->marks[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
}

void InterfaceForceOff(uint32_t first, uint32_t second)
{
    extern uint32_t gInterface[];
    extern void InterfaceAnimate(uint32_t);
    int *timers = (int *)(first + 36);
    int i;
    if (!first) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceForceOff(gInterface[i], second);
        }
        return;
    }
    for (i = 0; i < 12; i++, timers++) {
        if (*timers > 0)
            *timers = 1;
    }
    InterfaceSetMode(first, 0);
    InterfaceAnimate(first);
    InterfaceAnimate(first);
    if (second) {
        InterfaceSetMode(first, 11);
        InterfaceAnimate(first);
        *(int *)(first + 80) = 11;
        InterfaceAnimate(first);
    }
}

void InterfacePlaceQuad(uint8_t *poly, uint8_t *display, struct qpos { short x, y; } pos, int w, int h)
{
    struct qpos *p = &pos;
    if (display && !*(int *)poly)
        EGSDisplayAddPoly(display, poly);
    *(int *)(poly + 16) = ((p->x - w) & 0xffff) | ((p->y - h) << 16);
    *(int *)(poly + 20) = ((p->x + w) & 0xffff) | ((p->y - h) << 16);
    *(int *)(poly + 24) = ((p->x - w) & 0xffff) | ((p->y + h) << 16);
    *(int *)(poly + 28) = ((p->x + w) & 0xffff) | ((p->y + h) << 16);
}

/* InterfaceAnimate: Steps the interface animation for the current mode through its 12-entry handler table, recursing for chained modes. */
uint8_t InterfaceAnimate(uint8_t *iface)
{


    extern uint8_t *gInterface[2];
    extern int32_t (*D_8010A4A0[12])(uint8_t *iface, int32_t current);
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceAnimateMP(int32_t score);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t mode = *(int32_t *)(iface + 96);
    uint8_t busy = 0;
    int32_t i;

    if (iface == 0) {
        int32_t any = 0;
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                any |= InterfaceAnimate(gInterface[i]);
        }
        return any;
    }
    if (*(int32_t *)(iface + 104) != 0) {
        for (i = 1; i < 12; i++) {
            if (i != mode)
                busy |= D_8010A4A0[i](iface, 0);
        }
        if (mode == 10 || mode == 11 || (*(int32_t *)(iface + 80) < 0 && *(int32_t *)(iface + 76) < 0)) {
            if (mode != 0)
                busy |= D_8010A4A0[mode](iface, 1);
        } else {
            busy = 1;
        }
        if (!busy) {
            *(int32_t *)(iface + 104) = 0;
            *(int32_t *)(iface + 100) = mode;
            if (*(SfAddress *)(iface + 108) != 0) {
                EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 108), 1, 0);
                *(SfAddress *)(iface + 108) = 0;
            }
        }
        if (gMultiPlayerFlag) {
            int32_t a = *(int32_t *)(gInterface[0] + 40);
            int32_t b = *(int32_t *)(gInterface[1] + 40);
            if (a < b)
                a = b;
            iInterfaceAnimateMP(a);
        }
    }
    if (*(int32_t *)(iface + 32) != 0)
        iInterfaceUpdateBars(iface);
    return busy;
}

/* InterfaceSetDoneCallback: SYPHON.MAP name (port of SF3 main-a's match). With first == 0 it applies the callback to
 * both interfaces; otherwise it installs the done callback when the interface is busy (returning the previous one)
 * or calls it at once. */
SfAddress InterfaceSetDoneCallback(uint32_t first, SfAddress callback)
{
    typedef void (*SfCallback)(void);
    extern uint8_t *gInterface[];
    uint8_t *iface = (uint8_t *)first;
    SfAddress old = 0;
    uint8_t **p;
    int i;

    if (iface == 0) {
        for (i = 0, p = gInterface; i < 2; i++, p++) {
            if (*p != 0) {
                InterfaceSetDoneCallback((uint32_t)*p, callback);
            }
        }
        return old;
    }
    if (*(int32_t *)(iface + 104) != 0) {
        old = *(SfAddress *)(iface + 108);
        *(SfAddress *)(iface + 108) = callback;
    } else {
        ((SfCallback)callback)();
    }
    return old;
}

int32_t InterfaceSetRadarWorldRadius(int32_t radius)
{
    int32_t divisor = (int32_t)((uint32_t)radius << 5);
    int32_t horizontal = 98304 / divisor;
    int32_t vertical = -81920 / divisor;
    sf2_radar_scales[0] = (int16_t)horizontal;
    sf2_radar_scales[1] = (int16_t)vertical;
    return vertical;
}

/* InterfaceSetClientRegion: positional SF2 SYPHON.MAP name (same slot/shape in SF2). Stores the client rectangle
 * (x, y, w, h shorts) in the interface's sprite (+28 -> +12, flag bit 0 at +6), then clamps it to the safe screen
 * area (x 12..372, y 10..230 after folding y >= 240 into the second field) and stores the centred left/top/right/
 * bottom margins (+12/+16/+20/+24) and centre offsets (+4 = cx - 192, +8 = cy - 120). */
void InterfaceSetClientRegion(uint8_t *iface, int16_t *rect)
{
    int32_t off, lo, hi;
    uint8_t *spr;

    *(int16_t **)(*(uint8_t **)(iface + 28) + 12) = rect;
    spr = *(uint8_t **)(iface + 28);
    *(uint16_t *)(spr + 6) |= 1;

    off = 0;
    if (rect[0] < 13) {
        off = off + rect[0] - 12;
        lo = 12;
    } else {
        lo = rect[0];
    }
    hi = rect[0] + rect[2];
    if (hi >= 372) {
        off = off + (hi - 372);
        hi = 372;
    }
    off += lo + hi;
    off /= 2;
    *(int32_t *)(iface + 12) = lo - off + 10;
    *(int32_t *)(iface + 20) = hi - off - 10;
    *(int32_t *)(iface + 4) = off - 192;

    {
        int32_t y;
        off = 0;
        if (rect[1] >= 240)
            y = rect[1] - 240;
        else
            y = rect[1];
        if (y < 11) {
            off = off + (y - 10);
            lo = 10;
        } else {
            lo = y;
        }
        hi = y + rect[3];
        if (hi >= 230) {
            off = off + (hi - 230);
            hi = 230;
        }
        off += lo + hi;
        off /= 2;
        *(int32_t *)(iface + 16) = lo - off + 8;
        *(int32_t *)(iface + 24) = hi - off - 8;
        *(int32_t *)(iface + 8) = off - 120;
    }
}

/* iInterfaceHUDColor: SYPHON.MAP name (port of SF3 main-a's match; SF2 interface offsets are 4 lower). Stores the
 * dark / light / text HUD colours and re-tints every HUD primitive (semi-transparent), the three text strings, the
 * weapon sprites and the weapon name string, then requests a redraw (+3160 = 3). */
void iInterfaceHUDColor(uint8_t *iface, uint32_t dark, uint32_t light, uint32_t text)
{
#define W(p, o) (*(uint32_t *)((uint8_t *)(p) + (o)))
#define SEMI(p, o) (((uint8_t *)(p))[(o) + 3] |= 2)
    extern void TextSetStringIntensity(int handle, int r, int g, int b);
    uint8_t *col = iface + 3164;
    uint8_t *ln = iface + 112;
    uint8_t *rec = iface + 2604;
    uint8_t *hud = iface + 740;
    int r, g, b;
    int i;

    dark &= 0xFFFFFF;
    light &= 0xFFFFFF;
    text &= 0xFFFFFF;
    W(iface, 3168) = dark;
    W(iface, 3164) = light;
    W(iface, 3172) = text;
    for (i = 0; i < 2; i++) {
        W(hud, 1588 + i * 32) = dark | 0x28000000;
        SEMI(hud, 1588 + i * 32);
    }
    W(hud, 1652) = 0x30000000;
    SEMI(hud, 1652);
    W(hud, 1660) = dark;
    W(hud, 1668) = dark;
    for (i = 0; i < 5; i++) {
        W(hud, 1688 + i * 24) = light | 0x40000000;
        SEMI(hud, 1688 + i * 24);
    }
    for (i = 0; i < 4; i++) {
        W(col, 24 + i * 24) = light | 0x40000000;
        SEMI(col, 24 + i * 24);
    }
    for (i = 0; i < 6; i++) {
        W(ln, 140 + i * 24) = light | 0x40000000;
        SEMI(ln, 140 + i * 24);
    }
    W(hud, 1816) = light;
    W(hud, 1836) = light | 0x30000000;
    W(hud, 1844) = dark;
    W(hud, 1852) = dark;
    W(hud, 1808) = text | 0x50000000;
    r = ((uint8_t *)&text)[0];
    g = ((uint8_t *)&text)[1];
    b = ((uint8_t *)&text)[2];
    if (W(ln, 272) != -1)
        TextSetStringIntensity(W(ln, 272), r, g, b);
    if (W(ln, 276) != -1)
        TextSetStringIntensity(W(ln, 276), r, g, b);
    if (W(ln, 280) != -1)
        TextSetStringIntensity(W(ln, 280), r, g, b);
    for (i = 0; i < 3; i++) {
        rec[i * 44 + 20] = r;
        rec[i * 44 + 21] = g;
        rec[i * 44 + 22] = b;
    }
    TextSetStringIntensity(W(iface, 2844), r, g, b);
    W(iface, 3160) = 3;
}

/* iInterfaceThreatMaxFlash: builds the max-threat flash arrow of marker i: adds its POLY_G4 (+0x28) to the display list if needed, takes the direction ratan2(y, x) and for the two edge angles (+/-0xAA) projects rsin/rcos onto the 48x40 interface box (edge-aligned cases, else the nearer edge by |0x18000/cos| vs |0x14000/sin| with 31/4096 scaling), picks the apex (midpoint when the edges share an axis, else the larger component per axis) and writes the four corners relative to the interface anchor (+0x2E4) through the nested inline packed XY add, colour 0x38400040 / 0xFF and the semi-transparency bit. Fresh C */
void iInterfaceThreatMaxFlash(uint8_t *iface, int32_t i, int32_t x, int32_t y)
{
    typedef struct SfFlashPt { int16_t x, y; } SfFlashPt;
    extern int ratan2(int y, int x);
    extern int rsin(int a);
    extern int rcos(int a);
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    SfFlashPt pts[3];
    uint8_t *t;
    uint32_t *poly;
    int32_t ang;
    int32_t a;
    int32_t s;
    int32_t c;
    int32_t base;
    int32_t k;

    t = iface + ((i << 7) + 0x2E8);
    ang = ratan2(y, x);
    poly = (uint32_t *)(t + 0x28);
    if (poly[0] == 0)
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    for (k = 0; k < 2; k++) {
        if (k != 0)
            a = ang - 0xaa;
        else
            a = ang + 0xaa;
        s = rsin(a);
        c = rcos(a);
        if (s == 0) {
            pts[k].y = 0;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else if (c == 0) {
            pts[k].x = 0;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        } else if (__builtin_abs(0x18000 / c) < __builtin_abs(0x14000 / s)) {
            pts[k].y = s * 31 / 4096;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else {
            pts[k].x = c * 31 / 4096;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        }
    }
    if (pts[0].x == pts[1].x || pts[0].y == pts[1].y) {
        pts[2].x = (pts[0].x + pts[1].x) / 2;
        pts[2].y = (pts[0].y + pts[1].y) / 2;
    } else {
        if (__builtin_abs(pts[0].x) < __builtin_abs(pts[1].x))
            pts[2].x = pts[1].x;
        else
            pts[2].x = pts[0].x;
        if (__builtin_abs(pts[0].y) < __builtin_abs(pts[1].y))
            pts[2].y = pts[1].y;
        else
            pts[2].y = pts[0].y;
    }
    base = *(int32_t *)(iface + 0x2e4);
    poly[4] = base;
    poly[6] = XYAdd(base, (uint16_t)pts[0].x | ((uint16_t)pts[0].y << 16));
    poly[8] = XYAdd(base, (uint16_t)pts[1].x | ((uint16_t)pts[1].y << 16));
    poly[10] = XYAdd(base, (uint16_t)pts[2].x | ((uint16_t)pts[2].y << 16));
    poly[3] = 0x38400040;
    poly[5] = 0xff;
    poly[7] = 0xff;
    poly[9] = 0xff;
    ((uint8_t *)poly)[0xf] |= 2;
}

/* Claude MAIN matcher round 18: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iInterfaceThreatBlink: per threat marker (12 records of 128 bytes at interface +0x2E8): when its gobj is the camera's target and the camera blink byte (+0x548) is set, the corner colours pulse between the marker colour and 0x503028 (iInterpColor, period 4); when the gobj has flag 0x20 at +0x27 they pulse to 0x503028 (period 8); otherwise the POLY_G4 (+0x54) fades out (iFadeColor) and is deleted once fully faded. Pulsing markers get their four packed corners offset by (-1,-1), (1,-1), (-1,1), (1,1) through the nested inline packed XY add and are added to the display list when not yet listed. Fresh C */
void iInterfaceThreatBlink(uint8_t *iface)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    extern uint32_t sfTick __asm__("gSystemTick");
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    int32_t i;
    uint8_t *t;
    uint32_t *poly;
    uint8_t *obj;
    uint8_t *cam;
    uint32_t a;
    uint32_t b;

    for (i = 0; i < 12; i++) {
        t = iface + ((i << 7) + 0x2E8);
        poly = (uint32_t *)(t + 0x54);
        obj = *(uint8_t **)t;
        if (obj != 0) {
            cam = **(uint8_t ***)(iface + 0x20);
            if (**(int16_t **)(cam + 0x14) == *(int16_t *)(obj + 2) && (*(uint8_t **)(cam + 0x20))[0x548]) {
                a = *(uint32_t *)(t + 0x14) & 0xffffff;
                b = a;
                a = iInterpColor(b, 0x503028, 4, sfTick);
                b = iInterpColor(0x503028, b, 4, sfTick);
                goto set;
            }
            if (*(uint8_t **)t != 0 && ((*(uint8_t **)t)[0x27] & 0x20)) {
                a = iInterpColor(*(uint32_t *)(t + 0x14), 0x503028, 8, sfTick);
                b = a;
                goto set;
            }
        }
        if (poly[0] != 0 && poly[3] == 0x38503028) {
            EGSDisplayDeletePoly(*(int32_t *)(iface + 0x1c), (uint8_t *)poly);
            continue;
        }
        poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
        poly[5] = iFadeColor(poly[5], 0x503028);
        poly[7] = iFadeColor(poly[7], 0x503028);
        poly[9] = iFadeColor(poly[9], 0x503028);
        continue;
set:
        poly[3] = a | 0x38000000;
        poly[5] = b;
        poly[7] = b;
        poly[9] = a;
        poly[4] = XYAdd(*(int32_t *)(t + 0x18), 0xFFFFFFFF);
        poly[6] = XYAdd(*(int32_t *)(t + 0x1c), 0xFFFF0001);
        poly[8] = XYAdd(*(int32_t *)(t + 0x20), 0x0001FFFF);
        poly[10] = XYAdd(*(int32_t *)(t + 0x24), 0x00010001);
        if (poly[0] == 0)
            EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    }
}

int32_t iInterfaceThreatSetLevel(uint8_t *entry)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *D_8012AAD0;
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *object = *(uint8_t **)entry;
    int32_t id = *(int16_t *)(object + 2);
    int32_t kind = gameObjectsInfo[id * 76 + 42];
    int32_t level = 0;
    int32_t target;
    uint8_t *record;

    if (object[39] & 0x10)
        goto unavailable;
    if (object[38] != 2) {
        register int32_t objectKind __asm__("$3") = kind;
        __asm__("" : "=r"(objectKind) : "0"(objectKind));
        if (objectKind != 24)
            goto color;
    }
    target = **(int16_t **)(object + 20);
    if (target == *(int16_t *)(gPlayerInfo + 2))
        goto target_level;
    if (!gMultiPlayerFlag)
        goto color;
    if (target != *(int16_t *)(D_8012AAD0 + 2))
        goto color;
target_level:
    record = *(uint8_t * volatile *)(object + 20);
    level = *(int32_t *)(record + 232) & 0xffff3fff;
    if ((uint32_t)level > 4096)
        level = (level > 4096) << 12;
    goto color;
unavailable:
    level = -1;
color:
    *(int32_t *)(entry + 4) = level;
    if (level < 0) {
        level = 0xfa6464;
    } else if (level < 1363) {
        level *= 768;
        level /= 4096;
        level = 0xff00 | (uint8_t)level;
    } else if (level < 2727) {
        level = (level - 1363) * 768;
        level /= 4096;
        level = 0xff | ((uint8_t)~level << 8);
    } else {
        level = 0xff;
    }
    *(uint32_t *)(entry + 20) = iFadeColor(*(uint32_t *)(entry + 20), level) | 0x28000000;
    return *(int32_t *)(entry + 4);
}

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

/* Claude MAIN matcher round 10: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iInterfaceThreatAdd: adds threat marker i (128-byte record at interface +744 + i*128) to the interface display list and offsets its four packed screen corners by (-3,+3), (-3,-3), (+3,+3), (+3,-3) as a white POLY_F4. The corner adds go through a nested inline helper that adds the packed 16-bit halves through memory, which is what gives retail its stack round trip */
void iInterfaceThreatAdd(uint8_t *iface, int32_t i)
{
    typedef struct { int32_t hdr[2]; int32_t prim[3]; int32_t code; int32_t xy[4]; } Threat;
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    Threat *t = (Threat *)(iface + ((i << 7) + 0x2E8));
    EGSDisplayAddPoly(*(int32_t *)(iface + 0x1C), t->prim);
    t->code = 0x28FFFFFF;
    t->xy[0] = XYAdd(t->xy[0], 0x0003FFFD);
    t->xy[1] = XYAdd(t->xy[1], 0xFFFDFFFD);
    t->xy[2] = XYAdd(t->xy[2], 0x00030003);
    t->xy[3] = XYAdd(t->xy[3], 0xFFFD0003);
}

void iInterfaceThreatRemove(uint8_t *iface, int index)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *t = iface + (index * 128 + 744);
    uint32_t *poly2 = (uint32_t *)(t + 8);
    uint32_t *poly = (uint32_t *)(t + 84);

    if (poly[0]) {
        if (poly[3] != 0x38503028) {
            poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
            poly[5] = iFadeColor(poly[5], 0x503028);
            poly[7] = iFadeColor(poly[7], 0x503028);
            poly[9] = iFadeColor(poly[9], 0x503028);
        } else {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly);
        }
    }
    if (poly2[0]) {
        if (poly2[3] != 0x28503028) {
            poly2[3] = iFadeColor(poly2[3], 0x503028) | 0x28000000;
        } else if (*(int *)(t + 40) == 0 && *(int *)(t + 84) == 0) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly2);
        }
    }
}

void iInterfaceRadarDeactivate(uint8_t *iface)
{
    uint8_t *radar = iface + 740;
    int display = *(int *)(iface + 28);
    int i;

    for (i = 0; i < 12; i++) {
        uint8_t *t = radar + (i * 128 + 4);
        if (*(int *)(t + 8)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 8);
        }
        if (*(int *)(t + 40)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 40);
        }
        if (*(int *)(t + 84)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 84);
        }
    }
    EGSDisplayDeletePoly(display, radar + 1540);
    EGSDisplayDeletePoly(display, radar + 1576);
    EGSDisplayDeletePoly(display, radar + 1608);
    EGSDisplayDeletePoly(display, radar + 1796);
    EGSDisplayDeletePoly(display, radar + 1824);
    EGSDisplayDeletePoly(display, radar + 1640);
    for (i = 0; i < 5; i++) {
        EGSDisplayDeletePoly(display, radar + 1676 + i * 24);
    }
}

void iInterfaceRadarActivate(uint8_t *radar)
{
    struct radar_polys { char pad[1676]; char poly[5][24]; };
    uint8_t *display = *(uint8_t **)(radar + 28);
    struct radar_polys *polys = (struct radar_polys *)(radar + 740);
    int i;
    EGSDisplayAddPoly(display, radar + 2280);
    EGSDisplayAddPoly(display, radar + 2316);
    EGSDisplayAddPoly(display, radar + 2348);
    EGSDisplayAddPoly(display, radar + 2564);
    EGSDisplayAddPoly(display, radar + 2536);
    EGSDisplayAddPoly(display, radar + 2380);
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly(display, (uint8_t *)polys->poly[i]);
}

/* InterfaceRadarAddGobj: SYPHON.MAP name (port of SF3 main-a's match; SF2 radar block at +740). Puts gGobjArray[id] in
 * the radar slot that already tracks it, else the first free one. */
void InterfaceRadarAddGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + 740;
    int32_t slot = -1;
    int32_t i;
    int32_t off;
    uint8_t **p;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    i = 0;
    off = 4;
loop:
        p = (uint8_t **)(radar + off);
        if (*p == 0) {
            if (slot < 0) {
                slot = i;
            }
        } else if (*p == gobj) {
            slot = i;
        }
    i++;
    off += 128;
    if (i < 12)
        goto loop;
    if (slot >= 0) {
        p = (uint8_t **)(radar + (slot * 128 + 4));
        i = slot;
    }
    if (i < 12) {
        *p = gobj;
    }
}

/* InterfaceRadarRemoveGobj: SYPHON.MAP name (port of SF3 main-a's match; SF2 radar block at +740). With iface == 0 it
 * applies to both interfaces; otherwise clears the radar slot that tracks gGobjArray[id]. */
void InterfaceRadarRemoveGobj(uint8_t *iface, int32_t id)
{
    extern uint8_t *gInterface[];
    uint8_t *radar = iface + 740;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t **p;
    int32_t off;
    int32_t i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceRadarRemoveGobj(gInterface[i], id);
            }
        }
        return;
    }
    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == gobj) {
            break;
        }
    }
    if (i < 12) {
        p[0] = 0;
        p[1] = 0;
    }
}

void iInterfaceUpdateRadar(uint8_t *interface)
{
    typedef struct { int16_t xyz[3]; } RadarAxis;
    typedef struct { RadarAxis axis[3]; } RadarRotation;
    typedef struct {
        RadarRotation rotation;
        int16_t pad;
        int32_t origin[3];
    } RadarTransform;
    extern uint16_t RadarHorizontalScale[];
    extern const RadarAxis RadarVerticalAxis;
    extern const SfVector3Words12 RadarBasisOrigin;
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern void RadarNormalizeMatrix(RadarTransform *src, RadarTransform *dst);
    extern void RadarTransposeMatrix(const RadarTransform *src, RadarTransform *dst);
    extern void RadarComposeMatrices(const RadarTransform *lhs, const RadarTransform *rhs,
                                     RadarTransform *out);
    extern void iInterfaceUpdatePointers(uint8_t *iface, RadarTransform *transform);
    extern void iInterfaceThreatSetPosition(uint8_t *iface, RadarTransform *transform);
    extern int32_t iInterfaceThreatSetLevel(uint8_t *entry);
    extern int32_t EGSMathFIXMul(int32_t lhs, int32_t rhs);
    extern void iInterfaceThreatAdd(uint8_t *iface, int index);
    extern void iInterfaceThreatRemove(uint8_t *iface, int index);
    extern void iInterfaceThreatBlink(uint8_t *iface);
    RadarTransform view, basis, prepared;
    RadarRotation axes;
    RadarAxis x, z;
    register uint8_t *iface __asm__("$17") = interface;
    register uint32_t *anchor __asm__("$20");
    register RadarTransform *viewPtr __asm__("$16");
    register int32_t index __asm__("$18");
    register int32_t slotOffset __asm__("$19");
    register int32_t component __asm__("$2");
    register int32_t depth __asm__("$3");
    register RadarTransform *viewSource __asm__("$4");
    register RadarTransform *viewTarget __asm__("$5");
    uint8_t *seat, *camera;
    uint32_t position;
    register const volatile RadarTransform *input __asm__("$3");
    int32_t level;

    __asm__ volatile ("" : "=r"(iface) : "0"(iface) : "memory");
    component = RadarHorizontalScale[0];
    __asm__ ("" : "=r"(component) : "0"(component));
    x.xyz[1] = 0;
    x.xyz[2] = 0;
    x.xyz[0] = component;
    axes.axis[0] = x;
    __asm__ ("" : : : "memory");
    component = RadarHorizontalScale[1];
    __asm__ ("" : "=r"(component) : "0"(component));
    z.xyz[0] = 0;
    z.xyz[1] = 0;
    z.xyz[2] = component;
    axes.axis[1] = z;
    axes.axis[2] = RadarVerticalAxis;
    prepared.rotation = axes;
    *(SfVector3Words12 *)prepared.origin = RadarBasisOrigin;
    basis = prepared;

    {
        register int32_t left __asm__("$3") = *(int32_t *)(iface + 12);
        register int32_t top __asm__("$2") = *(int32_t *)(iface + 24);
        register uint32_t previous __asm__("$4") = *(uint32_t *)(iface + 740);
        __asm__ ("" : "=r"(left), "=r"(top), "=r"(previous) : "0"(left), "1"(top), "2"(previous));
        left += 24;
        top -= 20;
        __asm__ ("" : "=r"(left), "=r"(top) : "0"(left), "1"(top));
        left &= 0xffff;
        top = (uint32_t)top << 16;
        left |= top;
        __asm__ ("" : "=r"(left) : "0"(left));
        position = left;
        anchor = (uint32_t *)(iface + 740);
        if (previous != position) {
            uint8_t multiplayer = gMultiPlayerFlag;
            *(uint32_t *)(iface + 740) = position;
            if (!multiplayer) {
                iInterfaceRadarDeactivate(iface);
                iInterfaceRadarActivate(iface);
            }
        }
    }
    __asm__ ("" : "=r"(anchor) : "0"(anchor));

    seat = *(uint8_t **)(iface + 32);
    camera = **(uint8_t ***)(seat + 224);
    input = *(const volatile RadarTransform **)camera;
    __asm__ ("" : "=r"(input) : "0"(input));
#define RADAR_LOAD(axisIndex, componentIndex)                                 \
    component = (uint16_t)input->rotation.axis[axisIndex].xyz[componentIndex]; \
    __asm__ ("" : "=r"(component), "=r"(input) : "0"(component), "1"(input))
#define RADAR_SAVE(axisIndex, componentIndex, sign)                          \
    component = sign component;                                             \
    __asm__ ("" : "=r"(component) : "0"(component));                          \
    view.rotation.axis[axisIndex].xyz[componentIndex] = component;           \
    __asm__ ("" : : : "memory")
#define RADAR_COPY(axisIndex, componentIndex, sign) \
    RADAR_LOAD(axisIndex, componentIndex);         \
    RADAR_SAVE(axisIndex, componentIndex, sign)
    RADAR_COPY(0, 0, +);
    RADAR_COPY(0, 1, -);
    RADAR_COPY(0, 2, +);
    RADAR_COPY(1, 0, -);
    RADAR_COPY(1, 1, +);
    RADAR_COPY(1, 2, -);
    RADAR_LOAD(2, 0);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$16");
    viewPtr = &view;
    __asm__ ("" : "=r"(viewPtr), "=r"(component) : "0"(viewPtr), "1"(component));
    RADAR_SAVE(2, 0, +);
    RADAR_LOAD(2, 1);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$4");
    viewSource = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewSource) : "0"(component), "1"(viewSource));
    RADAR_SAVE(2, 1, -);
    RADAR_LOAD(2, 2);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$5");
    viewTarget = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewTarget) : "0"(component), "1"(viewTarget));
    RADAR_SAVE(2, 2, +);
#undef RADAR_COPY
#undef RADAR_SAVE
#undef RADAR_LOAD
    component = input->origin[0];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$18");
    index = 0;
    __asm__ ("" : "=r"(index), "=r"(component) : "0"(index), "1"(component));
    view.origin[0] = component;
    component = input->origin[1];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$19");
    slotOffset = 4;
    __asm__ ("" : "=r"(slotOffset), "=r"(component) : "0"(slotOffset), "1"(component));
    view.origin[1] = -component;
    __asm__ ("" : : : "memory");
    depth = input->origin[2];
    __asm__ ("" : "=r"(depth), "=r"(index), "=r"(slotOffset)
                : "0"(depth), "1"(index), "2"(slotOffset));
    view.rotation.axis[2].xyz[1] = 0;
    view.rotation.axis[1].xyz[2] = 0;
    view.rotation.axis[1].xyz[0] = 0;
    view.rotation.axis[0].xyz[1] = 0;
    view.rotation.axis[1].xyz[1] = 4096;
    view.origin[2] = depth;
    RadarNormalizeMatrix(viewSource, viewTarget);
    RadarTransposeMatrix(viewPtr, viewPtr);
    {
        volatile int32_t *origin = view.origin;
        int32_t x = origin[0], y = origin[1], z = origin[2];
        view.origin[0] = x;
        view.origin[1] = y;
        view.origin[2] = z;
    }
    iInterfaceUpdatePointers(iface, viewPtr);
    RadarComposeMatrices(&basis, viewPtr, viewPtr);
    iInterfaceThreatSetPosition(iface, viewPtr);

    do {
        register uint8_t *entry __asm__("$16") = (uint8_t *)anchor + slotOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(index));
        if (*(uint32_t *)entry) {
            int32_t amount = iInterfaceThreatSetLevel(entry);
            level = amount;
            if (amount > 0) {
                amount = EGSMathFIXMul(*(int32_t *)(iface + 92), 4096 - amount);
                level = amount;
                *(int32_t *)(iface + 92) = amount;
            }
            __asm__ ("" : : "m"(level));
            if (!*(uint32_t *)(entry + 8))
                iInterfaceThreatAdd(iface, index);
        } else if (*(uint32_t *)(entry + 8)) {
            iInterfaceThreatRemove(iface, index);
        }
        ++index;
        slotOffset += 128;
    } while (index < 12);
    iInterfaceThreatBlink(iface);
}

/* iAnimateBarBox: SYPHON.MAP name (mapped between InterfaceRadarRemoveGobj and
 * iAddTargetCursor with the same 272-byte size; retail's three callers sit in
 * the following iInterfaceUpdateBars interval). Opens or
 * closes an interface bar box anchored at pos: an open request widens it by 8
 * up to 53 (returning 1 once full), a close request narrows it by 8 and parks
 * all four corners off-screen at (0x400, 0x400) once it is empty (returning 1).
 * gcc-2.7.2-cdk; the unused 16-byte local reproduces retail's empty frame, and
 * the closing clamp compares against grow, which is zero on that path. */
int32_t iAnimateBarBox(uint8_t *box, int16_t *pos, uint8_t grow)
{
    typedef union SfBarXY {
        int32_t w;
        struct {
            int16_t x;
            int16_t y;
        } s;
    } SfBarXY;
    typedef struct SfBarBox {
        uint8_t pad_00[0x10];
        SfBarXY a_10;
        SfBarXY b_14;
        uint8_t pad_18[0x10];
        SfBarXY c_28;
        SfBarXY d_2c;
    } SfBarBox;
#define SF_BAR_XY(x, y) (((x) & 0xffff) | ((y) << 16))
#define bar ((SfBarBox *)box)
    SfBarXY lo;
    SfBarXY hi;
    int32_t width;
    int32_t done;
    int32_t unused[4];

    if (grow || bar->a_10.w != bar->b_14.w) {
        width = bar->b_14.s.x - bar->a_10.s.x;
        hi = bar->b_14;
        lo = bar->a_10;
        if (grow) {
            if (lo.w == hi.w) {
                int32_t x = pos[0] - 3;
                int32_t y = pos[1];

                width = 1;
                done = 0;
                bar->c_28.w = SF_BAR_XY(x, y);
                bar->d_2c.w = SF_BAR_XY(x, y + 4);
                bar->a_10.w = SF_BAR_XY(x, y + 5);
            } else {
                if (width + 8 > 0x34) {
                    width = 0x35;
                    done = 1;
                } else {
                    width += 8;
                    done = 0;
                }
            }
        } else {
            width = ({ int32_t t_ = width - 8; int32_t f_ = t_ > grow; t_ & -f_; });
            done = 0;

            done = 0;
        }
        bar->b_14.w = SF_BAR_XY(pos[0] - 3 + width, pos[1] + 5);
        return done;
    }
    bar->a_10.w = bar->b_14.w = bar->c_28.w = bar->d_2c.w = 0x04000400;
    return 1;
#undef SF_BAR_XY
#undef bar
}

/* Two adjoining widths share the first box. The two additional boxes
 * are only updated in single-player mode. Empty constraints preserve the
 * retail register allocation and load scheduling without emitting code. */
void iInterfaceUpdateBars(uint8_t *iface)
{
    typedef struct {
        int32_t unknown[3];
        uint32_t color;
        int16_t x0, y0, x1, y1, x2, y2, x3, y3;
    } Bar;
    typedef struct {
        int16_t x, y;
    } Point;
    typedef struct {
        Bar bars[4];
        uint8_t box[3][48];
        int32_t ids[3];
        uint8_t strings[3][96];
    } Group;
    typedef union {
        uint32_t word;
        uint8_t c[4];
    } Color;
    extern int32_t TextAddPersistentString(char *, void *, int16_t, int16_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern void TextRemoveString(int32_t);
    extern void iAnimateBarBox(void *, Point *, uint8_t);
    extern char *D_80138578, *D_8013857C, *D_80138580, *D_80138584;
    extern uint32_t D_8010A494, D_8010A498, D_8010A49C;
#define FIELD(n) (*(int32_t *)(iface + (n)))
#define HIDDEN ((0xf81 >> FIELD(96)) & 1)
#define SET_COLOR(b, v)            \
    (b)->color = (v) | 0x28000000; \
    ((uint8_t *)&(b)->color)[3] |= 2
#define ADD_LABEL(k, t)                                                                  \
    if ((g->ids[k] = TextAddPersistentString(t, g->strings[k], pos.x + (int16_t)(x + 2), \
                                             pos.y + (int16_t)(y - 8))) != -1)           \
        TextSetStringIntensity(g->ids[k], iface[3172], iface[3173], iface[3174])
#define REMOVE_LABEL(k)          \
    TextRemoveString(g->ids[k]); \
    g->ids[k] = -1
#define LIMIT(a, n)          \
    a = maximum(a, (n) - 5); \
    a = minimum(a, (n) + 5)
/* Interpolate the three color channels, leaving the command byte clear. */
#define PULSE(b, v, w)                                        \
    {                                                         \
        uint8_t *p, *q, *r;                                   \
        Color *result;                                        \
        int32_t u, t;                                         \
        colors[0].word = v;                                   \
        colors[1].word = w;                                   \
        u = ((int32_t)rcos(gSystemTick[0] << 8) + 4096) >> 5; \
        t = 256 - u;                                          \
        result = &out;                                        \
        __asm__("" : "=r"(result) : "0"(result));             \
        r = result->c;                                        \
        q = colors[1].c;                                      \
        p = colors[0].c;                                      \
        out.c[3] = 0;                                         \
        do {                                                  \
            int32_t value = u * *p++ + t * *q;                \
            value >>= 8;                                      \
            __asm__("" : "=r"(value) : "0"(value));           \
            {                                                 \
                register uint8_t *h __asm__("$6");            \
                __asm__("" : "=r"(h) : "0"(q));               \
                q = h;                                        \
            }                                                 \
            __asm__("" : "=r"(q) : "0"(q), "r"(value));       \
            *r++ = value;                                     \
            q++;                                              \
        } while ((int32_t)r < (int32_t)(out.c + 3));          \
        (b)->color = out.word | 0x28000000;                   \
    }
    /* Clamp each change to five pixels. The lower bound has three
       register allocations across the four original call sites. */
    auto inline int32_t maximum(int32_t a, int32_t b);
    inline int32_t maximum(int32_t a, int32_t b)
    {
        if (a < b)
            a = b;
        return a;
    }
    auto inline int32_t minimum(int32_t a, int32_t b);
    inline int32_t minimum(int32_t a, int32_t b)
    {
        if (a > b)
            a = b;
        return a;
    }

    auto inline int maxThird(int a, int b);
    inline int maxThird(int a, int b)
    {
        {
            register int v __asm__("$6");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    auto inline int maxFourth(int a, int b);
    inline int maxFourth(int a, int b)
    {
        {
            register int v __asm__("$3");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    register Group *g __asm__("$19") = (Group *)(iface + 112);
    uint8_t *obj = **(uint8_t ***)(iface + 32);
    int32_t x, y;
    Point pos;
    /* The third word preserves the gap before the interpolated color. */
    Color colors[3], out;
    Bar *first = &g->bars[0];
    Bar *second;
    register Bar *b __asm__("$17");
    register char *title __asm__("$5");
    int32_t innerWidth;
    int32_t totalWidth;
    int32_t previousWidth;
    int32_t previousTotal;
    __asm__("" : "=r"(first) : "0"(first));
    second = (Bar *)(iface + 144);
    pos.x = FIELD(12) + 7;
    pos.y = FIELD(16) + 6;
    x = FIELD(4);
    y = FIELD(8);

    if (!HIDDEN && FIELD(40) > 0) {
        int16_t *hp = *(int16_t **)(obj + 24);
        int a = hp[3];
        innerWidth = a / 12;
        {
            int h = hp[4];
            totalWidth = h / 3;
        }
        if (!innerWidth) {
            PULSE(second, 255, 0);
            __asm__("" ::: "memory");
            title = D_80138578;
        } else {
            SET_COLOR(second, D_8010A494);
            title = D_8013857C;
        }
    } else {
        totalWidth = 0;
        innerWidth = 0;
        title = 0;
    }
    {
        int x1 = first->x1, x0 = first->x0, x2 = second->x1;
        __asm__("" ::"r"(x1), "r"(x0), "r"(x2));
        previousWidth = x1 - x0;
        previousTotal = x2 - x0;
    }
    {
        register int32_t tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    __asm__("" ::"r"(innerWidth), "r"(first));

    if (title) {
        int32_t id = g->ids[0];
        if (id != -1) {
            if (previousWidth > 0 && innerWidth == 0)
                g->ids[0] = TextReplaceString(id, title);
            else if (previousWidth == 0 && innerWidth > 0)
                g->ids[0] = TextReplaceString(g->ids[0], title);
        } else {
            __asm__("" : : : "$4");
            ADD_LABEL(0, title);
        }
    } else if (g->ids[0] != -1) {
        REMOVE_LABEL(0);
    }

    iAnimateBarBox(g->box[0], &pos, FIELD(40) > 0 && !HIDDEN);
    {
        register int tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    if (innerWidth != previousWidth) {
        int32_t width;
        width = maximum(innerWidth, previousWidth - 5);
        width = minimum(width, previousWidth + 5);
        first->x1 = second->x0 = first->x0 + width;
        first->x3 = second->x2 = first->x2 + width;
        totalWidth = maximum(totalWidth, width);
    } else {
        {
            register int tmp __asm__("$21");
            __asm__("" : "=r"(tmp) : "0"(previousWidth));
            previousWidth = tmp;
        }
        totalWidth = maximum(totalWidth, innerWidth);
    }
    if (totalWidth != previousTotal) {
        LIMIT(totalWidth, previousTotal);
        second->x1 = first->x0 + totalWidth;
        second->x3 = first->x2 + totalWidth;
    }

    /* The lower two bars have their own show and hide thresholds. */
    if (!gMultiPlayerFlag) {
        int32_t previousFourth, level;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[2];
        if (FIELD(40) > 0) {
            level = -1;
            if ((*(uint8_t **)(obj + 32))[0x548]) {
                int16_t *state = *(int16_t **)(obj + 20);
                if (state[0] >= 0) {
                    int v = minimum(state[31], 100);
                    level = ((int)((unsigned)v >> 31) + v) >> 1;
                }
            }
        } else
            level = -1;
        {
            unsigned int t;
            int x1 = b->x1;
            b->color = D_8010A498 | 0x28000000;
            t = ((uint8_t *)b)[15];
            __asm__("" ::: "memory");
            {
                t |= 2;
                previousWidth = x1 - b->x0;
            }
            ((uint8_t *)b)[15] = t;
        }
        if (g->ids[1] == -1) {
            if (level >= 0) {
                ADD_LABEL(1, D_80138580);
            }
        } else if (level < 0) {
            REMOVE_LABEL(1);
        }
        iAnimateBarBox(g->box[1], &pos, level != -1);
        if (level < 0)
            level = 0;
        if (level != previousWidth) {
            level = maxThird(level, previousWidth - 5);
            level = minimum(level, previousWidth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }

        level = 0;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[3];
        if (FIELD(40) > 0) {
            level = 50 - FIELD(92) * 50 / 4096;
            if (level < 3)
                level = 0;
            else if (level > 50)
                level = 50;
        }
        if (level >= 49) {
            PULSE(b, 0, 255);
        } else {
            SET_COLOR(b, D_8010A49C);
        }
        previousFourth = b->x1 - b->x0;
        if (g->ids[2] == -1) {
            if (level > 0) {
                ADD_LABEL(2, D_80138584);
            }
        } else if (!level) {
            REMOVE_LABEL(2);
        }
        iAnimateBarBox(g->box[2], &pos, level);
        if (level != previousFourth) {
            level = maxFourth(level, previousFourth - 5);
            level = minimum(level, previousFourth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }
        FIELD(92) = 4096;
    }
#undef FIELD
#undef HIDDEN
#undef SET_COLOR
#undef ADD_LABEL
#undef REMOVE_LABEL
#undef LIMIT
#undef PULSE
}

/* Sweep round 40: MAIN routine written fresh from the SF2 disassembly.
 * Compiled with gcc-2.7.2-psx --expand-div and checked against its SF2
 * retail address and SHA-256. Types and helpers sit on the function's
 * definition line. */

/* ===== iInterfaceUpdatePointers (SF2 0x80059FD4) ===== */
/* Places the interface direction pointers: the facing vector of the player
 * object is normalised and rotated into screen space to offset three packed
 * XY pointer positions from the interface origin; then, outside the
 * 5..6 view modes, a default forward vector (or the camera matrix column in
 * those modes) gives the angle for the three arrow sprites written into the
 * interface primitive block. The two struct-member stores reproduce the
 * retail scheduling, and register $4 holds e as in retail; abs() is the
 * gcc builtin expansion. */
typedef struct { int32_t x, y, z, pad; } SfUpVec; typedef struct { uint8_t pad0[0x8f8]; int32_t p0; int32_t pad1; int32_t p1; } SfUpIfc; typedef struct { int16_t m[3][3]; int32_t t[3]; } SfUpMat; void iInterfaceUpdatePointers(uint8_t *iface, uint8_t *mat)
{
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    extern int16_t gSysInfo;
    extern int abs(int);
    SfUpVec v;
    SfUpVec *vp;
    int16_t *src;
    int32_t sx;
    int32_t sz;
    int32_t a;
    int32_t b;
    int32_t c;
    register int32_t e __asm__("$4");
    uint8_t *p;
    int32_t x0;
    int32_t y0;
    int32_t angA;
    int32_t angB;
    int32_t i;
    int32_t dx;
    int32_t dy;
    int32_t px;
    int32_t base;
    int32_t py;

    src = *(int16_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 0x20) + 8) + 0xc);
    vp = &v;
    v.x = src[2];
    v.y = src[5];
    v.z = src[8];
    v.y = 0;
    GTEMath_VectorNormal((uint32_t *)vp, (uint32_t *)vp);
    ApplyMatrixLV(mat, (uint32_t *)vp, (uint32_t *)vp);
    sx = v.x < 0 ? -1 : 1;
    sz = v.z < 0 ? -1 : 1;
    a = (v.x * 24 / 4096 - sx) / 8;
    b = (-v.z * 20 / 4096 - sz) / 8;
    c = (v.x * 20 / 4096 - sx) / 6;
    e = (-v.z * 24 / 4096 - sz) / 6;
    base = *(int32_t *)(iface + 0x2e4);
    {
        int32_t k;
        ((SfUpIfc *)iface)->p0 = XYAdd(base, (uint16_t)a | ((uint16_t)b << 16));
        ((SfUpIfc *)iface)->p1 = XYAdd(base, (uint16_t)(e - a) | ((uint16_t)(-c - b) << 16));
        *(int32_t *)(iface + 0x908) = XYAdd(base, (uint16_t)(-e - a) | ((uint16_t)(c - b) << 16));
    }
    if (gSysInfo >= 7) goto dflt;
    if (gSysInfo < 5) {
    dflt:
        v.x = v.y = 0;
        v.z = 0x1000;
    } else {
        SfUpMat lm;
        int16_t *m;

        m = *(int16_t **)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(iface + 0x20) + 0xe0) + 0x1320) + 0xc);
        lm.m[0][0] = m[0];
        lm.m[0][1] = -m[1];
        lm.m[0][2] = m[2];
        lm.m[1][0] = -m[3];
        lm.m[1][1] = m[4];
        lm.m[1][2] = -m[5];
        lm.m[2][0] = m[6];
        lm.m[2][1] = -m[7];
        lm.m[2][2] = m[8];
        v.x = lm.m[0][2];
        v.y = lm.m[1][2];
        v.z = lm.m[2][2];
    }
    ApplyMatrixLV(mat, (uint32_t *)&v, (uint32_t *)&v);
    p = iface + 0x2e4;
    x0 = *(int16_t *)(iface + 0x2e4);
    y0 = *(int16_t *)(iface + 0x2e6);
    {
        int32_t ang = ratan2(v.z, v.x);
        angA = ang + 0x71;
        angB = ang - 0x71;
    }
    dx = v.x;
    dy = -v.z;
    for (i = 0; i < 3; i++) {
        if (abs(dx) > abs(dy)) {
            dy = dy * 20;
            if (dx > 0) {
                dy = dy / dx;
                dx = 24;
            } else {
                dy = dy / -dx;
                dx = -24;
            }
        } else {
            dx = dx * 24;
            if (dy > 0) {
                dx = dx / dy;
                dy = 20;
            } else {
                dx = dx / -dy;
                dy = -20;
            }
        }
        switch (i) {
        case 0:
            px = x0 + dx;
            *(int32_t *)(p + 0x714) = (uint16_t)px | ((uint16_t)(y0 + dy) << 16);
            py = y0 + dy;
            {
                int32_t tx = v.x * 9 / 4096;
                int32_t tz = v.z * 7 / 4096;
                *(int32_t *)(p + 0x71c) = *(int32_t *)(p + 0x730) = (uint16_t)(px + tx) | ((uint16_t)(py - tz) << 16);
            }
            dx = rcos(angA);
            dy = -rsin(angA);
            break;
        case 1:
            *(int32_t *)(p + 0x738) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            dx = rcos(angB);
            dy = -rsin(angB);
            break;
        case 2:
            *(int32_t *)(p + 0x740) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            break;
        }
    }
}

/* InterfaceUpdate: SYPHON.MAP name (port of SF3 main-a; SF2 has no mode-5 case and interface offsets 4 lower). Per-frame
 * update of both players' interfaces (gInterface[0..1]): target cursor (mode 1), radar, the owner's weapon, countdown,
 * markers; an animating interface (+104) skips the rest, otherwise the scope / sniper doodads are updated by mode and
 * the bars refreshed. */
void InterfaceUpdate(void)
{
    extern uint8_t *gInterface[];
    extern void iPlaceTargetCursor(uint8_t *iface);
    extern void iInterfaceUpdateRadar(uint8_t *iface);
    extern void WeaponUpdate(uint8_t *gobj);
    extern void iInterfaceCountdownUpdate_l(uint8_t *iface) __asm__("iInterfaceCountdownUpdate");
    extern void iInterfaceUpdateMarkers(uint8_t *iface);
    extern void InterfaceAnimate(uint8_t *iface);
    extern void iInterfaceDoScope(uint8_t *iface);
    extern void InterfaceSetSniperDoodads_l(uint8_t *iface) __asm__("InterfaceSetSniperDoodads");
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t i;

    for (i = 0; i < 2; i++) {
        uint8_t *iface = gInterface[i];
        uint8_t *owner;

        if (iface == 0)
            continue;
        owner = **(uint8_t ***)(iface + 32);
        if (*(int32_t *)(iface + 100) == 1)
            iPlaceTargetCursor(iface);
        if (*(int32_t *)(iface + 2316) != 0)
            iInterfaceUpdateRadar(iface);
        if (*(int32_t *)(iface + 32) != 0 && owner != 0)
            WeaponUpdate(owner);
        if (*(int32_t *)(iface + 3156) != 0)
            iInterfaceCountdownUpdate_l(iface);
        if (*(int32_t *)(iface + 736) != 0)
            iInterfaceUpdateMarkers(iface);
        if (*(int32_t *)(iface + 104) != 0) {
            InterfaceAnimate(iface);
            continue;
        }
        switch (*(int32_t *)(iface + 100)) {
        case 0:
        case 13:
            break;
        case 4:
            iInterfaceDoScope(iface);
            InterfaceSetSniperDoodads_l(iface);
            break;
        case 5:
            break;
        case 6:
            InterfaceSetSniperDoodads_l(iface);
            break;
        }
        if (*(int32_t *)(iface + 32) != 0)
            iInterfaceUpdateBars(iface);
    }
}

/* iInterfaceCountdownDisplay: SYPHON.MAP name. Regenerates the countdown text and creates or replaces its string; under
 * 1200 ticks it is drawn at full alert intensity (192,80,96), otherwise in the interface colour (the IR colour in
 * mode 1). sf_interface_ir_color_8011f12c is an AUTHORED name (3 colour bytes, no MAP symbol at that address). */
void iInterfaceCountdownDisplay(uint8_t *iface)
{
    extern void iInterfaceCountdownGenerateString(uint8_t *iface, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, uint8_t *owner, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, uint8_t r, uint8_t g, uint8_t b);
    extern uint8_t sf_interface_ir_color_8011f12c[3];
    char text[16];
    uint8_t *cd;

    iInterfaceCountdownGenerateString(iface, text);
    cd = iface + 2948;
    if (*(int32_t *)(iface + 3140) != -1) {
        *(int32_t *)(iface + 3140) = TextReplaceString(*(int32_t *)(iface + 3140), text);
    } else {
        *(int32_t *)(iface + 3140) = TextAddPersistentString(text, cd, 400, 400);
        TextSetStringJustification(*(int32_t *)(iface + 3140), 0);
    }
    if (*(uint32_t *)(cd + 196) >= 1200) {
        if (*(int32_t *)(cd + 212) != 2) {
            *(int32_t *)(cd + 212) = 2;
            if (*(int32_t *)(iface + 96) == 1)
                TextSetStringIntensity(*(int32_t *)(cd + 192), sf_interface_ir_color_8011f12c[0] + 20,
                                       sf_interface_ir_color_8011f12c[1] + 30, sf_interface_ir_color_8011f12c[2] + 40);
            else
                TextSetStringIntensity(*(int32_t *)(cd + 192), iface[3172], iface[3173], iface[3174]);
        }
    } else if (*(int32_t *)(cd + 212) != 0) {
        *(int32_t *)(cd + 212) = 0;
        TextSetStringIntensity(*(int32_t *)(cd + 192), 192, 80, 96);
    }
}

/* iInterfaceCountdownPlace: moves the countdown string (interface +0xC44) to the packed countdown anchor (+0x2E4: x in the low half, y in the high half) relative to the interface origin (+4/+8), sliding it down by (12 - scroll) * 68 / 12 - 30 while the interface scrolls in (+40). The scale is a nested inline helper; the register-asm hint inside it ($3) emits no instruction and keeps the scaled slide in v1 as retail does */
void iInterfaceCountdownPlace(uint8_t *iface)
{
    auto inline int32_t scale(int32_t a, int32_t b);
    inline int32_t scale(int32_t a, int32_t b)
    {
        /* Register hint: retail keeps the scaled slide in v1. */
        register int32_t p __asm__("$3") = a * b;
        return p / 12 - 30;
    }
    int32_t pos = *(int32_t *)(iface + 0x2E4);
    int32_t x = (pos & 0xFFFF) + *(int32_t *)(iface + 4);
    TextMoveString(*(int32_t *)(iface + 0xC44), x,
                   (pos >> 16) + scale(12 - *(int32_t *)(iface + 0x28), 68) + *(int32_t *)(iface + 8));
}

/* iInterfaceCountdownUpdate: SYPHON.MAP name. When the countdown (+3144) has run out (3148 >= 3144) it fires the done
 * callback (+3152) through the display interrupt queue and posts message 0x1B0000; otherwise it ticks the countdown down
 * (unless the interface mode +96 is one of 0,7..11) and redraws it. A newly created countdown string is placed. */
void iInterfaceCountdownUpdate(uint8_t *iface)
{
    extern void iInterfaceCountdownDisplay(uint8_t *iface);
    extern void iInterfaceCountdownPlace(uint8_t *iface);
    uint8_t *cd = iface + 2948;
    int created = *(int32_t *)(iface + 3140) != -1;

    if (*(uint32_t *)(iface + 3148) >= *(uint32_t *)(iface + 3144)) {
        if (*(SfAddress *)(iface + 3152) != 0) {
            EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 3152), 1, 0);
            *(SfAddress *)(iface + 3152) = 0;
        }
        *(int32_t *)(iface + 3156) = 0;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1B0000, 0, 0, 0);
    } else if (!((0xF81 >> *(int32_t *)(iface + 96)) & 1)) {
        *(int32_t *)(iface + 3144) = *(int32_t *)(iface + 3144) - 1;
        iInterfaceCountdownDisplay(iface);
    }
    if (!created && *(int32_t *)(cd + 192) != -1 && *(int32_t *)(iface + 40) >= 0)
        iInterfaceCountdownPlace(iface);
}

/* iInterfaceCountdownGenerateString: SYPHON.MAP name. Formats the countdown (+3144, in 1/20 s ticks) as
 * minutes / seconds / hundredths into buf with gStringTable[13]; the hundredths digit is jittered by rand() % 5. */
void iInterfaceCountdownGenerateString(uint8_t *iface, char *buf)
{
    extern char *gStringTable[];
    extern int rand(void);
    extern int sprintf(char *, const char *, ...);
    int min, sec, hund;

    if (*(int32_t *)(iface + 3144) > 0) {
        min = *(int32_t *)(iface + 3144) / 1200;
        hund = *(int32_t *)(iface + 3144) - min * 1200;
        sec = hund / 20;
        hund = (hund - sec * 20) * 5 + rand() % 5;
    } else {
        min = 0;
        sec = 0;
        hund = 0;
    }
    sprintf(buf, gStringTable[13], min, sec, hund);
}

/* InterfaceStartCountdown: SYPHON.MAP name (SF2 shape differs from SF3: it recurses for iface == 0 and sets up the
 * countdown fields itself). Positions the countdown at (x*20+1, y*20) with 'time', state 3, then runs
 * iInterfaceCountdownUpdate. */
void InterfaceStartCountdown(uint8_t *iface, int16_t x, int16_t y, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void iInterfaceCountdownUpdate(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceStartCountdown(gInterface[i], x, y, time);
            }
        }
    } else {
        *(int32_t *)(iface + 3144) = x * 20 + 1;
        *(int32_t *)(iface + 3148) = y * 20;
        *(int32_t *)(iface + 3160) = 3;
        *(int32_t *)(iface + 3152) = time;
        *(int32_t *)(iface + 3156) = 1;
        iInterfaceCountdownUpdate(iface);
    }
}

void InterfaceCountdownAbort(char *iface)
{
    extern char *gInterface[];
    extern int TextIsStringShowing(int);
    extern void TextRemoveString(int);
    int i;
    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceCountdownAbort(gInterface[i]);
        }
        return;
    }
    if (TextIsStringShowing(*(int *)(iface + 0xc44)))
        TextRemoveString(*(int *)(iface + 0xc44));
    *(int *)(iface + 0xc44) = -1;
    *(int *)(iface + 0xc48) = -1;
    *(int *)(iface + 0xc4c) = -1;
    *(int *)(iface + 0xc50) = 0;
    *(int *)(iface + 0xc54) = 0;
}

/* InterfaceCountdownReset: SYPHON.MAP name (port of SF3 main-a's match; SF2 field at +3144). NULL interface resets both
 * players; a negative time aborts the countdown. */
void InterfaceCountdownReset(uint8_t *iface, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void InterfaceCountdownAbort(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                InterfaceCountdownReset(gInterface[i], time);
        }
    } else if (time < 0) {
        InterfaceCountdownAbort(iface);
    } else {
        *(int32_t *)(iface + 3144) = time;
    }
}

/* InterfaceCountdownGet: SYPHON.MAP name (port of SF3 main-a's match; SF2 fields at +3144/+3148/+3156). */
int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + 3144);
    *seconds = *(int32_t *)(iface + 3148);
    return *(int32_t *)(iface + 3156);
}

/* iInterfaceWeaponPlace: SYPHON.MAP name. Positions the weapon-menu sprite strip (+2736) and its name string (+2844):
 * the strip is centred on the client centre (+20) using the width of the current weapon's icon run (gWeaponInfo[w].+8
 * icons, 44-byte sprites from +2604) and slides in while the interface (+40, 0..12) scrolls; parked at x 400 when hidden. */
void iInterfaceWeaponPlace(uint8_t *iface)
{
    extern uint8_t gWeaponInfo[];
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t n = *(uint16_t *)(gWeaponInfo + *(int32_t *)(iface + 2600) * 36 + 8);
    int32_t k = *(int32_t *)(iface + 40);
    int32_t x = 400;
    int32_t y;
    int32_t ox, oy;

    if (n > 0 && k > 0) {
        struct { int32_t pad; int16_t x; int16_t y; uint16_t w; uint8_t rest[34]; } *spr = (void *)(iface + 2604);
        int32_t width;
        k = 12 - k;
        width = spr[n - 1].w + (spr[n - 1].x - spr[0].x);
        if (k != 0) {
            x = ((width + 22) * k) / 12;
            x += *(int32_t *)(iface + 20) - width / 2;
        } else {
            x = *(int32_t *)(iface + 20) - width / 2;
        }
    }
    y = *(int32_t *)(iface + 24);
    y -= 10;
    SpriteSetMultiXY((SfSpriteMulti *)(iface + 2736), x, y);
    ox = *(int32_t *)(iface + 4) - 18;
    oy = *(int32_t *)(iface + 8) + 3;
    TextMoveString_l(*(int32_t *)(iface + 2844), x + ox, y + oy);
}

/* InterfaceWeaponDisplayUpdate: SYPHON.MAP name. Rebuilds the weapon rounds string for the interface owner's current
 * weapon (+204 of its info) and replaces the weapon rounds text (+2844) with it. */
void InterfaceWeaponDisplayUpdate(uint8_t *iface)
{
    extern void WeaponMakeRoundsString(int32_t owner, int32_t weapon, char *buf);
    extern int32_t TextReplaceString(int32_t handle, char *text);
    char buf[16];
    uint8_t *info = *(uint8_t **)(iface + 32);
    int32_t handle = *(int32_t *)(iface + 2844);

    WeaponMakeRoundsString(*(int32_t *)info, *(int32_t *)(info + 204), buf);
    handle = TextReplaceString(handle, buf);
    *(int32_t *)(iface + 2844) = handle;
}

void InterfaceWeaponChange(char *iface)
{
    extern void SpriteHideMulti(int, char *);
    extern struct { char pad[8]; unsigned short count; unsigned short sprite; char pad2[24]; } gWeaponInfo[];
    extern void SpriteGetMulti(int, int, char *);
    extern void SpriteRecenterMulti(char *);
    extern void SpriteShowMulti(int, char *);
    extern void InterfaceWeaponDisplayUpdate(char *);
    extern void iInterfaceWeaponPlace(char *);
    char *multi = iface + 0xab0;
    int weapon;
    unsigned short count;
    SpriteHideMulti(*(int *)(iface + 0x1c), multi);
    weapon = *(int *)(*(char **)(iface + 0x20) + 0xcc);
    *(int *)(iface + 0xa28) = weapon;
    count = gWeaponInfo[weapon].count;
    SpriteGetMulti(gWeaponInfo[weapon].sprite, count, iface + 0xa2c);
    *(int *)(iface + 0xab4) = count;
    SpriteRecenterMulti(multi);
    SpriteShowMulti(*(int *)(iface + 0x1c), multi);
    InterfaceWeaponDisplayUpdate(iface);
    iInterfaceWeaponPlace(iface);
}

/* iMakeWeaponMenuSprites: SYPHON.MAP name (port of SF3's match; SF2 menu at +2600, current weapon at +204). Builds the seven
 * weapon-menu sprites centred on the current weapon, 96 pixels apart. */
void iMakeWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[36]; int32_t a; int32_t b; } SpriteTemp;
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    typedef struct { uint16_t count; uint16_t id; uint8_t pad[32]; } WeaponSpriteInfo;
    extern WeaponSpriteInfo gWeaponSpriteInfo[];
    extern int WeaponGetPreviousID(int owner, int weapon);
    extern int WeaponGetNextID(int owner, int weapon);
    extern SpriteTemp *SpriteGetTemporary_l(int count) __asm__("SpriteGetTemporary");
    extern void SpriteGetMulti_l(int id, int count, SpriteTemp *sprites) __asm__("SpriteGetMulti");
    extern void SpriteCreateMulti_l(MenuSprite *sprite, int count, SpriteTemp *sprites) __asm__("SpriteCreateMulti");
    extern void SpriteShowMulti_l(void *display, MenuSprite *sprite) __asm__("SpriteShowMulti");
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    uint8_t *info = *(uint8_t **)(iface + 32);
    int owner = *(int32_t *)info;
    int weapon = *(int32_t *)(info + 204);
    int i;
    int x;

    for (i = 2; i != -1; i--)
        weapon = WeaponGetPreviousID(owner, weapon);
    for (i = 0, x = -288; i < 7; i++, x += 96) {
        int count = gWeaponSpriteInfo[weapon].count;
        SpriteTemp *sprites = SpriteGetTemporary_l(count);
        int j;
        SpriteGetMulti_l(gWeaponSpriteInfo[weapon].id, count, sprites);
        for (j = 0; j < count; j++) {
            sprites[j].a = 0;
            sprites[j].b = 0;
        }
        SpriteCreateMulti_l(&menu->items[i], j, sprites);
        SpriteShowMulti_l(*(void **)(iface + 28), &menu->items[i]);
        SpriteSetMultiXY_l(&menu->items[i], x, *(int32_t *)(iface + 16) + 20);
        weapon = WeaponGetNextID(owner, weapon);
    }
}

void iDestroyWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void SpriteHideMulti(void *display, MenuSprite *sprite);
    extern void SpriteDisposeTemporary(void *temp);
    extern void SpriteDestroyMulti_l(MenuSprite *sprite) __asm__("SpriteDestroyMulti");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    int i;

    for (i = 0; i < 7; i++) {
        MenuSprite *s = &menu->items[i];
        SpriteHideMulti(*(void **)(iface + 28), s);
        SpriteDisposeTemporary(s->temp);
        SpriteDestroyMulti_l(s);
    }
}

void iRotateWeaponMenu(uint8_t *iface, int rot)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    int i;

    iDestroyWeaponMenuSprites(iface);
    iMakeWeaponMenuSprites(iface);
    for (i = 0; i < 7; i++) {
        int slot = i - 3;
        SpriteSetMultiXY_l(&menu->items[i], (slot + rot) * 96, *(int32_t *)(iface + 16) + 20);
    }
}

/* InterfaceWeaponSelect: Drives the HUD weapon-select menu: opens and closes it, scrolls the weapon sprites and commits the selected weapon. */
void InterfaceWeaponSelect(uint8_t *iface, int32_t open, int32_t dir)
{
    typedef struct { int16_t x; uint8_t rest[10]; } Spr;
    extern uint8_t D_8011F144[4];
    extern int32_t JoystickSetMode(uint8_t *joy, int32_t mode);
    extern void WeaponSelect(uint8_t *gobj, int32_t mode, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(uint8_t *iface);
    extern void SpriteHideMulti(uint8_t *display, uint8_t *multi);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iRotateWeaponMenu(uint8_t *iface, int32_t dir);
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iDeleteDoodads(uint8_t *iface);
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void InterfaceWeaponChange(uint8_t *iface);
    uint8_t *gobj = **(uint8_t ***)(iface + 0x20);
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC);
    uint8_t *m = iface + 0xA28;
    int32_t state;
    int32_t d;
    int32_t n;
    int32_t weapon;
    int32_t ok;

    if ((int32_t)WeaponNumAvailable(gobj) < 2)
        return;
    if ((uint8_t)open && (*(int32_t *)(iface + 0xB20) == -5 ||
                          *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC) + 8) != 6))
        *(int32_t *)(iface + 0xB78) = JoystickSetMode(joy, 6);
    if (*(int32_t *)(m + 0xF8) <= 0) {
        if (*(int32_t *)(iface + 0xCC8)) {
            ok = 1;
            goto have;
        }
        if (*(int32_t *)(iface + 0x1028)) {
            ok = 1;
            goto have;
        }
    }
    ok = *(int32_t *)(iface + 0x64) != 1;
have:
    if (ok) {
        state = *(int32_t *)(m + 0xF8);
        if (state <= 0) {
            if (!(uint8_t)open) {
            if (state < -4)
                return;
            WeaponSelect(gobj, 35, 0);
            *(int32_t *)m = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            InterfaceWeaponDisplayUpdate(iface);
            *(int32_t *)(m + 0xF8) = -5;
            if (*(int32_t *)(m + 0x150) != 6)
                *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
            return;
            }
            if (state < 0)
                *(int32_t *)(m + 0xF8) = state + 1;
            return;
        }
        open = 0;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state >= 0) {
        if ((uint8_t)open) {
            if (state == 0) {
                EGSDisplayBuildLineF(iface + 0xCC8, 0x808080, ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xC8);
                EGSDisplayBuildLineF(iface + 0xCE0, 0x808080, ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0xCC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0xCE0);
                EGSDisplayBuildPoly4F(iface + 0x1028, 0x503028, ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xC8,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xC8);
                EGSDisplayBuildPoly4F(iface + 0x1048, 0x503028, ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0x30,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0x30);
                iface[0x1037] |= 2;
                iface[0x1057] |= 2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0x1028);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0x1048);
                SpriteHideMulti(*(uint8_t **)(iface + 0x1C), iface + 0xAB0);
                iMakeWeaponMenuSprites(iface);
                *(int32_t *)(m + 0xF4) = TextReplaceString(*(int32_t *)(m + 0xF4), D_8011F144);
            }
            if (*(int16_t *)(m + 0x120) != 0) {
                d = *(int16_t *)(m + 0x120);
                if ((uint32_t)(d + 32) > 64)
                    d >>= 2;
                else
                    d >>= 1;
                if (d == 0) {
                    d = -1;
                    if (*(int16_t *)(m + 0x120) > 0)
                        d = 1;
                }
                for (n = 0; n < 7; n++)
                    SpriteSetMultiXY((SfSpriteMulti *)(m + 0xFC + n * 12), ((Spr *)(m + 0xFC))[n].x - d,
                                     *(int32_t *)(iface + 0x10) + 20);
            }
            if (dir != 0) {
                for (n = dir; n > 0; n--)
                    WeaponSelect(gobj, 35, 1);
                for (; n < 0; n++)
                    WeaponSelect(gobj, 36, 1);
                iRotateWeaponMenu(iface, dir);
            }
        } else if (state > 0) {
            iDestroyWeaponMenuSprites(iface);
            iDeleteDoodads(iface);
        }
    }
    if ((uint8_t)open) {
        *(int32_t *)(m + 0xF8) += 1;
        return;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state < -4)
        return;
    if (state < 2) {
        WeaponSelect(gobj, 35, 0);
    } else {
        weapon = *(int32_t *)(*(uint8_t **)(iface + 0x20) + 0xCC);
        if (weapon != *(int32_t *)m) {
            WeaponReload(gobj, weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 38);
        }
    }
    *(int32_t *)(m + 0xF8) = -5;
    InterfaceWeaponChange(iface);
    if (*(int32_t *)(m + 0x150) != 6)
        *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
}

int32_t iInterfaceAddMessageWindow(char *iface)
{
    int32_t left, right, center, leftOfWindow, top, y, window;

    right = *(int32_t *)(iface + 20);
    left = *(int32_t *)(iface + 12);
    center = (right + left - 210) / 2;
    leftOfWindow = center < left;
    top = *(int32_t *)(iface + 8) - 8;
    y = *(int32_t *)(iface + 24) + top;
    if (leftOfWindow)
        y -= 20;
    center += *(int32_t *)(iface + 4);
    window = TextAddWindow(center, y, 210, 60);
    TextSetWindowBackground(window, (uint8_t *)iface + 704);
    *(int32_t *)(iface + 700) = window;
    return window;
}

int InterfaceMessage(char *iface, char *text, int width)
{
    extern char *gInterface;
    extern int iInterfaceAddMessageWindow(char *);
    extern int strlen();
    extern int TextAddString(int, char *, int, int);
    int window;
    if (iface == 0)
        iface = gInterface;
    window = *(int *)(iface + 0x2bc);
    if (window == -1)
        window = iInterfaceAddMessageWindow(iface);
    if (width == 0)
        width = strlen(text) * 2 + 24;
    return TextAddString(window, text, width, 0);
}

/* InterfaceAddMarker: Adds an on-screen interface marker: reuses or picks a free marker slot, fills its type, target and text, and refreshes both interfaces. */
int32_t InterfaceAddMarker(uint8_t *iface, int32_t type, int32_t str, int32_t dur) {
    typedef struct { int32_t str; int32_t type; uint8_t lines[48]; } Mk;
    extern uint8_t gInterface[];
    extern int32_t D_8011F14C;
    extern int32_t TextIsStringShowing();
    extern int32_t TextReplaceString();
    extern void TextChangeStringDuration();
    extern int32_t TextAddMovableString();
    extern void iCreateLines();
    extern void iInterfaceUpdateMarkers();
#define MK ((Mk *)(gInterface + 0x220))
#define IF ((uint8_t **)gInterface)
    Mk *m;
    int32_t i;
    int32_t start;

    if (iface == 0) {
        iface = IF[0];
    }
    {
    int32_t k;
    for (k = 0; k < 6; k++) {
        Mk *p = &MK[k];
        if (type == p->type && EGSListFind(iface + 0x2E0, 0, (uint32_t)p) != 0) {
            if (TextIsStringShowing(p->str) != 0) {
                str = TextReplaceString(p->str, str);
                TextChangeStringDuration(str, dur);
                p->str = str;
                return str;
            }
        }
    }
    }
    str = TextAddMovableString(str, dur);
    if (str != -1) {
        start = D_8011F14C;
        m = &MK[start];
        while (m->type != 0) {
            if (TextIsStringShowing(m->str) == 0) {
                break;
            }
            if (++D_8011F14C >= 6) {
                D_8011F14C = 0;
            }
            m = &MK[D_8011F14C];
            if (D_8011F14C == start) {
                TextChangeStringDuration(m->str, 0);
                for (i = 0; i < 2; i++) {
                    if (IF[i] != 0) {
                        iInterfaceUpdateMarkers(IF[i]);
                    }
                }
                break;
            }
        }
        m->str = str;
        m->type = type;
        EGSListAdd((SfAddress *)(iface + 0x2E0), (uint32_t)m);
        iCreateLines(m->lines, 2, *(int32_t *)(iface + 0xC64), 0, 0);
        if (++D_8011F14C >= 6) {
            D_8011F14C = 0;
        }
    }
    return str;
#undef MK
#undef IF
}

/* Project an object marker, attach the two leader segments and clamp
 * the caption to the HUD. Layouts describe only the fields used here. */
void iInterfaceMoveMarker(uint8_t *hud, uint8_t *marker)
{
    typedef struct {
        int32_t x, y, z, pad;
    } V;
    typedef struct {
        int16_t rotation[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        void *first;
        uint8_t pad[8];
        Mat *frame;
        V *box;
        int32_t pad2;
        Mat **bones;
    } Anim;
    typedef struct {
        int16_t pad, id;
        int32_t ref;
        Anim *anim;
        uint8_t pad2[16];
        int32_t *flags;
        uint8_t pad3[6];
        uint8_t type;
    } Obj;
    typedef struct {
        int32_t id;
        Obj *object;
        uint32_t lines[12];
    } Marker;
    typedef struct {
        int32_t pad, x, y, left, top, right, bottom;
        void *display;
        uint8_t *player;
        uint8_t data[3136];
        uint8_t r, g, b;
    } Hud;
    extern Obj *firstPlayer __asm__("gPlayerInfo"), *secondPlayer __asm__("sf_gPlayer2Info");
    extern uint8_t *models __asm__("gameObjectsModelInfo"), *infos __asm__("gameObjectsInfo");
    extern void intensity(int32_t, int32_t, int32_t, int32_t) __asm__("TextSetStringIntensity");
    extern int16_t *rect(int32_t, int32_t) __asm__("TextStringRect");
    extern void duration(int32_t, int32_t) __asm__("TextChangeStringDuration");
    extern void transform(V *, Mat *, int32_t, V *) __asm__("EGSFrameTransformVector");
    extern void setup(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void project(V *, V *) __asm__("EGSDisplayTransformWorldToScreen");
    extern void position(int32_t, V *) __asm__("ObjectIDGetPosition");
    extern void justify(int32_t, int32_t) __asm__("TextSetStringJustification");
    extern void add(void *, void *) __asm__("EGSDisplayAddPoly");
    extern void del(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void moveText(int32_t, int32_t, int32_t) __asm__("TextMoveString");
#define h ((Hud *)hud)
#define m ((Marker *)marker)
#define PACK(x, y) (((x) & 65535) | ((uint32_t)(-(y)) << 16))
    V a, b, c, label;
    Obj *obj = m->object;
    int32_t human = 0;
    int16_t *r;
    int32_t w, height;
    int32_t line, offset;
    uint32_t *p, *q;
    intensity(m->id, h->r, h->g, h->b);
    r = rect(m->id, 0);
    w = r[2];
    height = r[3];
    /* Keep the comparisons on one line for the GCC 2.7 branch layout. */
    {
        int isPlayer;
#define PLAYER_MATCH() { isPlayer = 1; __asm__("" : "=r"(isPlayer) : "0"(isPlayer)); }
        if (obj == firstPlayer) PLAYER_MATCH() else { if (obj == secondPlayer) PLAYER_MATCH() else { isPlayer = 0; } }
#undef PLAYER_MATCH
        if (isPlayer)
            goto actor;
    }
    if (**(uint8_t **)(models + 20 * *(int32_t *)(infos + obj->id * 76) + 4)) {
        if (obj->type == 2) {
            if (!(*obj->flags & 128)) {
                duration(m->id, 0);
                return;
            }
        actor:
            {
                Mat *frame = obj->anim->bones[14];
                b.x = frame->x;
                b.y = frame->y;
                b.z = frame->z;
                b.y = -b.y;
                frame = obj->anim->bones[0];
                a.x = frame->x;
                a.y = frame->y;
                a.z = frame->z;
                a.y = -a.y;
                a.x -= frame->rotation[1] / 128;
                a.y += frame->rotation[4] / 128;
                a.z -= frame->rotation[7] / 128;
                human = 1;
            }
        } else {
            Anim *anim = obj->anim;
            void *camera = **(void ***)(h->player + 224);
            V *box;
            Mat *frame;
            if (!anim->first) {
                m->lines[4] = m->lines[5] = 0x04000400;
                m->lines[10] = m->lines[11] = 0x04000400;
                return;
            }
            box = anim->box;
            a.x = b.x = (box[0].x + box[1].x) / 2;
            a.y = -box[0].y;
            b.y = -box[1].y;
            a.z = b.z = (box[0].z + box[1].z) / 2;
            transform(&a, obj->anim->frame, 0, &a);
            transform(&b, obj->anim->frame, 0, &b);
            setup(camera);
            frame = obj->anim->frame;
            c.x = frame->x;
            c.y = frame->y;
            c.z = frame->z;
            c.y = -c.y;
            a.x = c.x + a.x;
            a.y = c.y + a.y;
            a.z = c.z + a.z;
            b.x = c.x + b.x;
            b.y = c.y + b.y;
            b.z = c.z + b.z;
        }
        project(&a, &a);
        project(&b, &b);
    } else {
        position(obj->id, &a);
        project(&a, &a);
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
    }
    /* Model the incoming stack word without initializing it. */
    __asm__("" : "=m"(label.x));
    if (a.z > 0 || b.z > 0) {
        int32_t depth = b.z;
        if (depth < a.z)
            depth = a.z;
        a.z = b.z = depth;
        if (human) {
            c.x = a.x;
            c.y = a.y;
            c.z = a.z;
        } else {
            c.x = a.x + b.x;
            c.y = a.y + b.y;
            c.z = a.z + b.z;
            c.x /= 2;
            c.y /= 2;
            c.z /= 2;
        }
        label.y = c.y + 8;
        label.y = label.y > h->top ? label.y : h->top;
        label.y = label.y < h->bottom ? label.y : h->bottom;
        {
            register int32_t span __asm__("$2") = w + 8;
            if (h->right < c.x + span) {
                register int32_t space __asm__("$16");
                register int32_t start __asm__("$2") = c.x - 8;
                label.x = h->right;
                space = h->right - start;
                offset = 6 * space / (w + 16);
                if (offset < 0)
                    offset = 0;
                line = w * space / (w + 16);
                if (line < 0)
                    line = 0;
                line = h->right - line;
                justify(m->id, 1);
            } else {
                justify(m->id, -1);
                if (c.x + 8 < h->left)
                    label.x = h->left;
                else
                    label.x = c.x + 8;
                line = label.x;
                offset = 6;
            }
        }
        m->lines[3] = m->lines[9] = ((uint32_t)h->b << 16) | (h->g << 8) | h->r | 0x40000000;
        m->lines[4] = PACK(c.x, c.y);
        m->lines[5] = PACK(line, label.y);
        m->lines[10] = PACK(line + offset, label.y);
        {
            int32_t endX = line - 6;
            m->lines[11] = PACK(endX + offset, label.y);
        }
        p = m->lines;
        q = p + 6;
        if (!*p) {
            add(h->display, p);
            add(h->display, q);
        }
        label.y += height;
    } else {
        /* Retail leaves the horizontal coordinate in its stack slot
         * when moving the caption below the screen. */
        label.y = 300;
        p = m->lines;
        if (*p) {
            del(h->display, p);
            del(h->display, p + 6);
        }
    }
    moveText(m->id, (uint32_t)label.x + h->x, -label.y + h->y);
#undef PACK
#undef m
#undef h
}

void iInterfaceUpdateMarkers(uint8_t *hud)
{
    typedef union {
        int32_t packed;
        uint8_t component[4];
    } Color;
    typedef struct {
        int32_t text, playerId;
        uint32_t firstPoly[6], secondPoly[6];
    } Marker;
    typedef struct Link {
        Marker *marker;
        struct Link *previous, *next;
    } Link;
    typedef struct {
        int32_t id;
        uint8_t pad004[220];
        void **camera;
        uint8_t pad0e4[692];
        uint8_t hidden;
    } Player;
    typedef struct {
        uint8_t pad000[28];
        void *display;
        Player *player;
        uint8_t pad024[4];
        int32_t active;
        uint8_t pad02c[692];
        Link *markers;
        uint8_t pad2e4[2424];
        Color palette[3];
    } Interface;
    struct {
        Color flash, normal, spare[2], blend, unused1;
        Color savedSecondary, unused2, savedMain, unused3, savedAccent, unused4;
    } colors;
    extern void setupCamera(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void deletePoly(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void setHUDColor(Interface *, int32_t, int32_t, int32_t) __asm__("iInterfaceHUDColor");
    extern void removeMarker(Link **, Link *) __asm__("EGSListRemove");
    extern void positionMarker(Interface *, Marker *) __asm__("iInterfaceMoveMarker");
    extern int32_t markerTicks[] __asm__("gSystemTick");
    extern int32_t rcos(int32_t);
    register Interface *interface __asm__("$17") = (Interface *)hud;
    register Link *link __asm__("$19");
    Link *next;
    register Marker *marker __asm__("$18");
    register int32_t visible __asm__("$23");
    register int32_t currentPlayer __asm__("$22");
    int32_t first;
    register int32_t second __asm__("$16");
    register uint8_t *colorOut __asm__("$21");
    register Color *palette __asm__("$20");
    int32_t weight;

#define BLEND_COLOR(last) do {                                \
        register int32_t full __asm__("$10") = 256;            \
        register int32_t otherWeight __asm__("$9");           \
        register uint8_t *out __asm__("$3");                  \
        register uint8_t *base __asm__("$4");                 \
        register uint8_t *from __asm__("$5");                 \
        register uint8_t *end __asm__("$8");                  \
        __asm__ ("" : "=r"(full) : "0"(full));                 \
        otherWeight = full - weight;                          \
        __asm__ ("" : "=r"(otherWeight) : "0"(otherWeight));   \
        out = colorOut;                                       \
        from = colors.normal.component;                       \
        base = colors.flash.component;                        \
        if (last)                                             \
            __asm__ ("" : "=r"(out) : "0"(out));              \
        end = (last ? out : colorOut) + 3;                    \
        __asm__ ("" : "=r"(out), "=r"(base), "=r"(from), "=r"(end), "=r"(otherWeight) \
                    : "0"(out), "1"(base), "2"(from), "3"(end), "4"(otherWeight)); \
        colors.blend.component[3] = 0;                         \
        do {                                                  \
            register int32_t component __asm__("$2") = *base; \
            register int32_t bright __asm__("$6");            \
            register int32_t ordinary __asm__("$11");          \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            bright = weight * component;                      \
            __asm__ ("" : "=r"(bright) : "0"(bright));         \
            component = *from;                                \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            ordinary = otherWeight * component;              \
            __asm__ ("" : "=r"(ordinary) : "0"(ordinary));    \
            ++base;                                           \
            component = (bright + ordinary) >> 8;             \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            *out++ = component;                               \
            if ((int32_t)out >= (int32_t)end)                  \
                break;                                        \
            ++from;                                           \
        } while (1);                                          \
    } while (0)

    __asm__ ("" : "=r"(interface) : "0"(interface));
    link = interface->markers;
    if (interface->player)
        setupCamera(*interface->player->camera);
    if (!link)
        return;
    colorOut = colors.blend.component;
    __asm__ ("" : "=r"(colorOut) : "0"(colorOut));
    while (link) {
        register int32_t markerOwner __asm__("$4");
        register int32_t showing __asm__("$2");
        marker = link->marker;
        __asm__ ("" : "=r"(marker) : "0"(marker));
        showing = TextIsStringShowing(marker->text);
        markerOwner = marker->playerId;
        __asm__ ("" : "=r"(markerOwner) : "0"(markerOwner));
        currentPlayer = markerOwner == interface->player->id;
        __asm__ ("" : "=r"(currentPlayer), "=r"(showing) : "0"(currentPlayer), "1"(showing));
        visible = showing;
        if (currentPlayer) {
            register int32_t color __asm__("$10");
            register int32_t phase __asm__("$4");
            if (!visible)
                goto fade;
            palette = interface->palette;
            __asm__ ("" : "=r"(palette) : "0"(palette));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = interface->palette[1].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            colors.savedSecondary.packed = color;
            colors.normal.packed = color;
            color = interface->palette[0].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedMain.packed = color;
            color = interface->palette[2].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedAccent.packed = color;
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            first = colors.blend.packed;
            __asm__ ("" : "=r"(first) : "0"(first));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            second = colors.blend.packed;
            __asm__ ("" : "=r"(second) : "0"(second));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(1);
            setHUDColor(interface, first, second, colors.blend.packed);
            color = colors.savedSecondary.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[1].packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[0].packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[2].packed = color;
        }
        if (visible && interface->active >= 0) {
            if (!currentPlayer || interface->player->hidden)
                goto show;
        }
fade:
        TextSetStringIntensity(marker->text, 0, 0, 0);
        if (marker->firstPoly[0]) {
            register uint32_t *poly __asm__("$16") = marker->firstPoly;
            __asm__ ("" : "=r"(poly) : "0"(poly));
            deletePoly(interface->display, poly);
            deletePoly(interface->display, marker->secondPoly);
        }
        next = link->next;
        if (!visible) {
            __asm__ ("" : "=r"(visible) : "0"(visible));
            if (currentPlayer) {
                setHUDColor(interface, interface->palette[1].packed,
                            interface->palette[0].packed, interface->palette[2].packed);
            }
            marker->playerId = 0;
            marker->text = -1;
            removeMarker(&interface->markers, link);
        }
        link = next;
        continue;
show:
        TextSetStringIntensity(marker->text, 128, 128, 128);
        positionMarker(interface, marker);
        link = link->next;
    }
#undef BLEND_COLOR
}

int InterfaceIRView(char *iface, int on)
{
    extern void iInterfaceHUDColor(char *, int, int, int);
    uint8_t *camera = *(uint8_t **)*(char **)(*(char **)(iface + 0x20) + 0xe0);
    if (on) {
        EGSDisplayInfraredOn(camera, on);
        iInterfaceHUDColor(iface, 0x285030, 0x40ff40, 0x20d020);
    } else {
        EGSDisplayInfraredOff(camera);
        iInterfaceHUDColor(iface, 0x503028, 0xe77e6b, 0xd0d0d0);
    }
    return 0;
}

void InterfaceSetupBorder(int32_t count, const uint8_t *points, uint8_t *polys,
                          uint8_t *linePackets, const uint8_t *texture)
{
    extern void MainFunction_800C2350(const uint8_t *, uint8_t *, int32_t, int32_t);
    register int32_t limit __asm__("$23") = count;
    register const uint8_t *base __asm__("$20") = points;
    register uint8_t *quads __asm__("$16") = polys;
    uint8_t *lines = linePackets;
    register int32_t i __asm__("$21");
    register int32_t pointOffset __asm__("$18");
    register int32_t lineOffset __asm__("$22");
    register const uint32_t *packed __asm__("$17");
    register uint8_t *line __asm__("$19");
    register uint8_t *quadArg __asm__("$5");
    register int32_t countArg __asm__("$6");
    register const uint8_t *textureArg __asm__("$4");
    register int32_t blendArg __asm__("$7");
    uint32_t callScratch[2];

    __asm__ ("" : "=r"(limit), "=r"(base), "=r"(quads), "=r"(lines)
                : "0"(limit), "1"(base), "2"(quads), "3"(lines));
    quadArg = quads;
    countArg = limit;
    textureArg = texture;
    __asm__ ("" : "=r"(textureArg) : "0"(textureArg));
    blendArg = 4;
    __asm__ ("" : "=r"(quadArg), "=r"(countArg), "=r"(textureArg), "=r"(blendArg)
                : "0"(quadArg), "1"(countArg), "2"(textureArg), "3"(blendArg));
    i = 0;
    __asm__ ("" : "=r"(i) : "0"(i));
    MainFunction_800C2350(textureArg, quadArg, countArg, blendArg);
    if (limit <= 0)
        return;
    lineOffset = 0x18;
    packed = (const uint32_t *)base;
    pointOffset = 0;
    line = lines;
    __asm__ ("" : "=r"(lineOffset), "=r"(packed), "=r"(pointOffset), "=r"(line), "=m"(callScratch)
                : "0"(lineOffset), "1"(packed), "2"(pointOffset), "3"(line));
    do {
        register const int16_t *p0 __asm__("$5") = (const int16_t *)(base + pointOffset);
        register const int16_t *p3 __asm__("$4");
        register uint32_t dxSquare __asm__("$8");
        register uint32_t dySquare __asm__("$7");
        register uint32_t uxSquare __asm__("$6");
        register const int16_t *p1 __asm__("$5");
        register const int16_t *p2 __asm__("$4");
        register int32_t delta __asm__("$2");
        register int32_t other __asm__("$3");
        register uint32_t uySquare __asm__("$2");
        register uint32_t outerSquare __asm__("$3");
        register int32_t offset __asm__("$2") = pointOffset + 12;
        __asm__ ("" : "=r"(p0), "=r"(offset) : "0"(p0), "1"(offset));
        p3 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p0), "=r"(p3) : "0"(p0), "1"(p3));
        delta = p0[0];
        other = p3[0];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta) : "0"(delta));
        dxSquare = (uint32_t)delta * delta;
        delta = p0[1];
        other = p3[1];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(dxSquare) : "0"(delta), "1"(dxSquare));
        dySquare = (uint32_t)delta * delta;
        offset = pointOffset + 4;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        p1 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p1) : "0"(p1));
        offset = pointOffset + 8;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        p2 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p1), "=r"(p2) : "0"(p1), "1"(p2));
        delta = p1[0];
        other = p2[0];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(dySquare) : "0"(delta), "1"(dySquare));
        uxSquare = (uint32_t)delta * delta;
        other = p2[1];
        delta = p1[1];
        __asm__ ("" : "=r"(other), "=r"(delta) : "0"(other), "1"(delta));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(uxSquare) : "0"(delta), "1"(uxSquare));
        uySquare = (uint32_t)delta * delta;
        outerSquare = dxSquare + dySquare;
        __asm__ ("" : "=r"(outerSquare), "=r"(uySquare) : "0"(outerSquare), "1"(uySquare));

        if ((int32_t)(uxSquare + uySquare) < (int32_t)outerSquare) {
            uint32_t a = packed[0];
            uint32_t b = packed[1];
            uint32_t c = packed[2];
            uint32_t d = packed[3];
            *(uint32_t *)(quads + 0x10) = a;
            *(uint32_t *)(quads + 0x18) = b;
            *(uint32_t *)(quads + 0x20) = c;
            *(uint32_t *)(quads + 0x28) = d;
        } else {
            uint32_t a = packed[0];
            uint32_t b = packed[1];
            uint32_t c = packed[2];
            uint32_t d = packed[3];
            uint16_t uv0 = *(uint16_t *)(quads + 0x14);
            uint16_t uv1 = *(uint16_t *)(quads + 0x1c);
            uint16_t uv3 = *(uint16_t *)(quads + 0x2c);
            uint16_t uv2 = *(uint16_t *)(quads + 0x24);
            *(uint32_t *)(quads + 0x20) = a;
            *(uint32_t *)(quads + 0x10) = b;
            *(uint32_t *)(quads + 0x28) = c;
            *(uint32_t *)(quads + 0x18) = d;
            *(uint16_t *)(quads + 0x14) = uv1;
            *(uint16_t *)(quads + 0x1c) = uv3;
            *(uint16_t *)(quads + 0x2c) = uv2;
            *(uint16_t *)(quads + 0x24) = uv0;
        }
        {
            register uint8_t *out __asm__("$4") = line;
            register uint32_t zero __asm__("$5") = 0;
            uint32_t x0, x1;
            __asm__ ("" : "=r"(out), "=r"(zero) : "0"(out), "1"(zero));
            pointOffset += 8;
            __asm__ ("" : "=r"(pointOffset) : "0"(pointOffset) : "memory");
            *(uint32_t *)(quads + 12) = 0x2c000000;
            *(uint16_t *)(quads + 4) = 4;
            quads += 0x30;
            x0 = packed[0];
            x1 = packed[2];
            ++i;
            EGSDisplayBuildLineF(out, zero, x0, x1);
        }
        {
            register uint8_t *nextLine __asm__("$4") = lines + lineOffset;
            register uint32_t zero __asm__("$5") = 0;
            uint32_t x0, x1;
            __asm__ ("" : "=r"(nextLine), "=r"(zero) : "0"(nextLine), "1"(zero));
            lineOffset += 0x30;
            x0 = packed[1];
            x1 = packed[3];
            packed += 2;
            EGSDisplayBuildLineF(nextLine, zero, x0, x1);
        }
        *(uint16_t *)(line + 4) = 3;
        *(uint16_t *)(line + 0x1c) = 3;
        line += 0x30;
    } while (i < limit);
}

/* Build vertical lines at 12-pixel intervals and horizontal lines every 10 pixels. */
void InterfaceSetupGrid(uint8_t *primitives, int32_t columns, int32_t rows, int32_t left, int32_t right,
                        int32_t inputTop, int32_t bottom, int32_t dx, int32_t dy)
{
    register uint8_t *buffer __asm__("$17") = primitives;
    int32_t i;
    int32_t pos;
    int32_t top = *(volatile int32_t *)&inputTop;

    pos = left + dx;
    for (i = 0; i < columns; i++) {
        EGSDisplayBuildLineF(buffer, 0, (uint16_t)pos | ((uint32_t)top << 16),
                             (uint16_t)pos | ((uint32_t)bottom << 16));
        {
            register int32_t type __asm__("$2") = 5;
            *(int16_t *)(buffer + 4) = type;
        }
        buffer += 24;
        pos += 12;
    }
    pos = top + dy;
    /* Preserve the original X coordinate across the row loop. */
    {
        register int32_t originX __asm__("$23") = left;
        __asm__("" : "=r"(originX) : "0"(left));
        left = originX;
    }
    for (i = 0; i < rows; i++) {
        EGSDisplayBuildLineF(buffer, 0, (left & 0xffff) | ((uint32_t)pos << 16),
                             (right & 0xffff) | ((uint32_t)pos << 16));
        *(int16_t *)(buffer + 4) = 5;
        buffer += 24;
        pos += 10;
    }
    __asm__ volatile("" : : "r"(left));
}

/* InterfaceAnimateBorder: SYPHON.MAP name (ported from the SF3 main-a match) (480 bytes in both games; InterfaceAnimateGrid follows with
 * the same size). Reveals the first total*step/12 segments of an interface border - each segment is one 48-byte
 * frame poly (colour 0x2C808080) and two 24-byte line polys (0x40B4645A), added to the text camera's list if not yet
 * linked - and blanks the rest (0x2C000000 / 0x40000000), unlinking them unless the system state is 1. */
void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame, uint32_t *line)
{
    extern int32_t sysState __asm__("gSystemState");
    int32_t i = 0;
    int32_t n = total * step / 12;

    for (; i < n; i++) {
        if (frame[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)frame);
        frame[3] = 0x2C808080;
        frame += 12;
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40B4645A;
        line += 6;
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40B4645A;
        line += 6;
    }
    for (; i < total; i++) {
        if (sysState != 1 && frame[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)frame);
        frame[3] = 0x2C000000;
        frame += 12;
        if (sysState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
        if (sysState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
}

/* InterfaceAnimateGrid: SYPHON.MAP name (ported from the SF3 main-a match) (after InterfaceAnimateBorder, 480 bytes in both games).
 * Reveals the first cols*step/12 vertical and rows*step/12 horizontal grid lines (24-byte line polys, colour
 * 0x40461E23), adding them to the text camera's list if not yet linked, and blanks the rest (0x40000000), unlinking
 * them unless the system state is 1. */
void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line)
{
    int32_t i = 0;
    int32_t n = cols * step / 12;

    for (; i < n; i++) {
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40461E23;
        line += 6;
    }
    for (; i < cols; i++) {
        if (gSystemState[0] != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
    i = 0;
    n = rows * step / 12;
    for (; i < n; i++) {
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40461E23;
        line += 6;
    }
    for (; i < rows; i++) {
        if (gSystemState[0] != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
}

/* iInterfaceAnimateMP: SYPHON.MAP name. Multiplayer interface reveal animation: scales the split-screen frame line
 * vertices (static tables after gInterface; sf_mp_* are authored names, split direction gSplitVertical) by step/12 along the split axis - frame lines (6 x 3),
 * boxes (4 x 4), dividers (2 x 2) and ticks (12 x 2); a non-positive step hides them (0x04000400). At step 12 the
 * two score strings are refreshed from the players' score records (capped at 999), otherwise blanked.
 * sf_str_* are authored names for the unnamed small string constants "%d" and " " in .sdata. */
void iInterfaceAnimateMP(int step)
{
    typedef struct { uint8_t pad[1324]; uint8_t *score; uint8_t pad2[44]; } PlayerRec;
    extern uint8_t gSplitVertical;
    extern uint8_t *sf_mp_interface_80114a74;
    extern int16_t sf_mp_boxes_80114a78[2][4][4][2];
    extern int16_t sf_mp_frame_80114af8[2][6][3][2];
    extern int16_t sf_mp_dividers_80114b88[2][2][2][2];
    extern int16_t sf_mp_ticks_80114ba8[2][12][2][2];
    extern PlayerRec gPlayerRecs[] __asm__("gPlayerInfo");
    extern char sf_str_percent_d_8011f150[3];
    extern char sf_str_space_8011f148[2];
    extern int32_t TextReplaceString(int32_t handle, char *text);
    extern int TextIsStringShowing(int32_t handle);
    int flag = gSplitVertical != 0;
    uint8_t *mp = sf_mp_interface_80114a74;
    int i;
    int j;
    uint32_t v;
    int16_t *e;
    uint8_t *prim;
    char buf[8];

    if (mp == 0)
        return;
    for (i = 0; i < 6; i++) {
        prim = mp + 336 + i * 36;
        for (j = 0; j < 3; j++) {
            if (step > 0) {
                e = sf_mp_frame_80114af8[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 24) = v;
                break;
            case 2:
                *(uint32_t *)(prim + 32) = v;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        prim = mp + 552 + i * 44;
        for (j = 0; j < 4; j++) {
            if (step > 0) {
                e = sf_mp_boxes_80114a78[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 24) = v;
                break;
            case 2:
                *(uint32_t *)(prim + 32) = v;
                break;
            case 3:
                *(uint32_t *)(prim + 40) = v;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        prim = mp + i * 24;
        for (j = 0; j < 2; j++) {
            if (step > 0) {
                e = sf_mp_dividers_80114b88[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 20) = v;
                break;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        prim = mp + 48 + i * 24;
        for (j = 0; j < 2; j++) {
            if (step > 0) {
                e = sf_mp_ticks_80114ba8[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 20) = v;
                break;
            }
        }
    }
    if (step == 12) {
        for (i = 0; i < 2; i++) {
            int n = *(int32_t *)(gPlayerRecs[i].score + 20);

            if (n >= 1000)
                n = 999;
            sprintf(buf, sf_str_percent_d_8011f150, n);
            ((int32_t *)(mp + 728))[i] = TextReplaceString(((int32_t *)(mp + 728))[i], buf);
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (TextIsStringShowing(((int32_t *)(mp + 728))[i]))
                ((int32_t *)(mp + 728))[i] = TextReplaceString(((int32_t *)(mp + 728))[i], sf_str_space_8011f148);
        }
    }
}
