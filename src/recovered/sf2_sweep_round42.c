#include "sf/recovered.h"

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
