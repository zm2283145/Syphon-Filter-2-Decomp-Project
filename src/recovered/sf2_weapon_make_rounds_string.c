#include "sf/recovered.h"

#include "sf3/recovered.h"

/* WeaponMakeRoundsString: SF2 SYPHON.MAP name by position (SF2 0x8006353C, same 300 bytes). Formats a weapon's ammo as
 * text: the clip count (record at player weapon block +60 + 4 * weapon, +10, capped at 99) as two digits, then '/' and the
 * reserve (+8, three digits from 100) when there is any; empty when the weapon has no ammo display (gWeaponInfo +13).
 * The else-branch 'p = s + 3' keeps CSE from carrying the /10 constant past the hundreds block, as in retail. */
void WeaponMakeRoundsString(uint8_t *info, int32_t w, char *s)
{
    extern uint8_t gWeaponInfo[];
    uint16_t *slot = (uint16_t *)(*(uint8_t **)(info + 32) + 60);
    int32_t total;
    int32_t clip;
    char *p;

    slot += w * 2;
    total = slot[4];
    clip = slot[5];

    if (gWeaponInfo[w * 36 + 13] == 0) {
        s[0] = 0;
        return;
    }
    if (clip >= 100)
        clip = 99;
    s[0] = clip / 10 + '0';
    s[1] = clip % 10 + '0';
    if (total > 0) {
        s[2] = '/';
        if (total >= 100) {
            p = s + 4;
            s[3] = total / 100 + '0';
            total %= 100;
        } else {
            p = s + 3;
        }
        p[0] = total / 10 + '0';
        p[1] = total % 10 + '0';
        p[2] = 0;
    } else {
        s[2] = 0;
    }
}
