#include "sf/recovered.h"

/* Claude MAIN matcher round 26: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iDrawGrenadeCursor: Draws the grenade landing cursor: projects the target point, sizes the four marker polys from the screen depth (size clamped at 0) with a random green flicker, copies the previous frame's marker geometry into the trail polys (+112), then places the eight rim points of a ring spun by gSystemTick (two per poly, 512 apart) around the target in the plane normal to the throw direction; off screen it parks all twelve polys at (1024,1024). */
void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, int32_t *dir, int32_t unused, int32_t size)
{
    typedef struct { int32_t x, y, z, pad; } SfGcVec;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1, xy2; } SfGcPoly;
    extern SfGcVec D_8010A5D4;
    extern SfGcVec D_8010A5E4;
    extern uint32_t sfGcTick __asm__("gSystemTick");
    extern void sfSetupW2S(int32_t *m) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfW2S(int32_t *in, SfGcVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfOuter12(int32_t *a, SfGcVec *b, SfGcVec *out) __asm__("OuterProduct12");
    uint8_t *p = iface + 4968;
    uint8_t *q;
    SfGcVec pt;
    SfGcVec u;
    SfGcVec v;
    int32_t c;
    int32_t i;
    int32_t a;
    int32_t r;
    uint32_t xy;

    sfSetupW2S(**(int32_t ***)(*(uint8_t **)(iface + 32) + 224));
    sfW2S(pos, &pt);
    if (pt.z > 0) {
        size = (pt.z >> 3) + size - 18;
        size = size < 0 ? 0 : size;
        r = rand() & 31;
        xy = (uint16_t)pt.x | (-pt.y << 16);
        for (i = 0; i < 4; i++) {
            q = p + i * 28;
            {
            uint32_t a0 = *(uint32_t *)(q + 16);
            uint32_t a1 = *(uint32_t *)(q + 20);
            uint32_t a2 = *(uint32_t *)(q + 24);
            uint16_t a3 = *(uint16_t *)(q + 4);

            *(uint32_t *)(q + 16) = xy;
            *(uint32_t *)(q + 12) = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x20000000;
            *(uint16_t *)(q + 4) = size;
            *(uint32_t *)(q + 128) = a0;
            *(uint32_t *)(q + 132) = a1;
            *(uint32_t *)(q + 136) = a2;
            *(uint16_t *)(q + 116) = a3;
            }
        }
        if (__builtin_abs(dir[0]) >= 2909)
            sfOuter12(dir, &D_8010A5D4, &u);
        else
            sfOuter12(dir, &D_8010A5E4, &u);
        sfOuter12(dir, &u, &v);
        u.x = EGSMathFIXMul(u.x, 64);
        u.y = EGSMathFIXMul(u.y, 64);
        u.z = EGSMathFIXMul(u.z, 64);
        v.x = EGSMathFIXMul(v.x, 64);
        v.y = EGSMathFIXMul(v.y, 64);
        v.z = EGSMathFIXMul(v.z, 64);
        a = (sfGcTick << 6) & 0xfff;
        for (i = 0; i < 4; i++) {
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy1 = (uint16_t)pt.x | (-pt.y << 16);
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy2 = (uint16_t)pt.x | (-pt.y << 16);
        }
    } else {
        for (i = 0; i < 12; i++) {
            q = p + i * 28;
            *(uint32_t *)(q + 24) = 0x04000400;
            *(uint32_t *)(q + 20) = 0x04000400;
            *(uint32_t *)(q + 16) = 0x04000400;
        }
    }
}

/* SniperUpdate: Sniper-mode update (SF3 twin sf_func_8004B438): runs the sniper LOS check (0x80049940), reads the two aim values at +1956 / +2004 of the view's aim record (when the record's +1948 mode word is set retail copies the whole 16-byte record into the 4-byte locals - an original stack overrun kept as in SF3), sets gobj info +920 to 0 when both are zero and the joystick state bit (0x1E00 >> state) is set, else 1, then requests CAS action 43 unless the current weapon (player +204 or game-object table +36 & 0x3F) is 0, 19-20, 22-23 or its gWeaponInfo byte +12 is 0, and always action 6. */
void SniperUpdate(uint8_t *gobj)
{
    typedef struct SfSniperQuad { int32_t a, b, c, d; } SfSniperQuad;
    extern uint8_t *sfSniperPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfSniperPlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t gWeaponInfo[][36];
    extern void sf_func_80049940(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int32_t active = *(int32_t *)(info + 516);
    uint8_t *view = *(uint8_t **)(info + 224);
    uint8_t *joy = *(uint8_t **)(info + 220);
    int32_t x;
    int32_t y;
    uint8_t *aim;
    int32_t weapon;
    int32_t skip;

    if (active != 0) {
    sf_func_80049940(gobj);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        x = *(int32_t *)(aim + 1956);
    else
        *(SfSniperQuad *)&x = *(SfSniperQuad *)(aim + 1956);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        y = *(int32_t *)(aim + 2004);
    else
        *(SfSniperQuad *)&y = *(SfSniperQuad *)(aim + 2004);
    if (x == 0 && y == 0 && ((0x1E00 >> *(int32_t *)(joy + 472)) & 1))
        (*(uint8_t **)(gobj + 32))[920] = 0;
    else
        (*(uint8_t **)(gobj + 32))[920] = 1;
    if (gobj == sfSniperPlayer1 || gobj == sfSniperPlayer2)
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    skip = 0;
    if (weapon == 0 || (uint32_t)(weapon - 19) < 2 || gWeaponInfo[weapon][12] == 0 || (uint32_t)(weapon - 22) < 2)
        skip = 1;
    if (!skip)
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    CASRequestAction(*(int16_t *)(gobj + 2), 6);
    } else
        info[920] = 1;
}
