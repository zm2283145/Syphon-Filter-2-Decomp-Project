#include "sf/recovered.h"

/* WeaponGetTip: SYPHON.MAP name. World position of the muzzle of the gobj's weapon (players: weapon +204 of their
 * info; others: object-info weapon bits): the weapon's tip offset (gWeaponInfo bytes +30/+31 as y/z) is transformed
 * by the weapon frame (gobj +8 -> +24 -> +32) flipped to Y-up into the function's static matrix m (the MAP's local static 'm', #408; linker symbol
 * sf_weapon_tip_m_8012F080 is AUTHORED because the matcher only takes identifiers).
 * Returns 1. */
int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfMat;
    extern SfMat m __asm__("sf_weapon_tip_m_8012F080");
    extern SfMat mcall[] __asm__("sf_weapon_tip_m_8012F080"); /* same static, unsized view for the call */
    extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[];
    int32_t kind;
    uint8_t *w;
    SfMat *f;

    if (gobj == gPlayer1Gobj || gobj == sf_gPlayer2Info)
        kind = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
    w = gWeaponInfo + kind * 36;
    tip[0] = 0;
    tip[1] = (int8_t)w[30];
    tip[2] = (int8_t)w[31];
    f = *(SfMat **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
    m.m[0][0] = f->m[0][0];
    m.m[0][1] = -f->m[0][1];
    m.m[0][2] = f->m[0][2];
    m.m[1][0] = -f->m[1][0];
    m.m[1][1] = f->m[1][1];
    m.m[1][2] = -f->m[1][2];
    m.m[2][0] = f->m[2][0];
    m.m[2][1] = -f->m[2][1];
    m.m[2][2] = f->m[2][2];
    m.t[0] = f->t[0];
    m.t[1] = -f->t[1];
    m.t[2] = f->t[2];
    ApplyMatrixLV((const uint8_t *)mcall, (const uint32_t *)tip, (uint32_t *)tip);
    tip[0] += m.t[0];
    tip[1] += m.t[1];
    tip[2] += m.t[2];
    return 1;
}