#include "sf/recovered.h"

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
