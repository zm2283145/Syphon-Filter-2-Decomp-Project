#include "sf/recovered.h"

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
