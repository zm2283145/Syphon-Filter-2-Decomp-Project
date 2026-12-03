#include "sf/recovered.h"

/* iPickupObjectDetermineAmmo: SYPHON.MAP name (retail 0x800AB59C, 348 bytes, gcc-2.7.2-psx). Ammo granted
   by a pickup: per-weapon counts from gWeaponInfo (36-byte records; field names authored), the clip
   count in multiplayer, scaled by the clip multiplier and capped. The separate product local keeps
   gcc from swapping the mult operands (expand_binop puts the target operand first). */

int32_t iPickupObjectDetermineAmmo(uint8_t *object, int32_t unused, int32_t type, int32_t ammo, int32_t weapon)
{
    typedef struct SfWeaponInfo36 {
        uint8_t pad_00[12];
        uint8_t clip_0c;
        uint8_t ammo_0d;
        uint8_t ammo_0e;
        uint8_t flags_0f;
        uint8_t pad_10[20];
    } SfWeaponInfo36;
    extern SfWeaponInfo36 gWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    int32_t n, max;

    if (type == 72 || gWeaponInfo[weapon].clip_0c == 0)
        n = gWeaponInfo[weapon].ammo_0d;
    else if (!gMultiPlayerFlag || !(gWeaponInfo[weapon].flags_0f & 7))
        n = gWeaponInfo[weapon].ammo_0e;
    else
        n = gWeaponInfo[weapon].clip_0c;
    if (ammo == 0) {
        if (n > 0) {
            ammo = n;
            if (type == 72)
                ammo *= (gWeaponInfo[weapon].flags_0f & 7) + 1;
        } else {
            ammo = gWeaponInfo[weapon].clip_0c != 0;
        }
    } else {
        if (n > 0) {
            int32_t t = n * ammo;
            ammo = t;
        }
        max = gWeaponInfo[weapon].clip_0c * ((gWeaponInfo[weapon].flags_0f & 7) + 1);
        if (gWeaponInfo[weapon].clip_0c && max < ammo)
            ammo = max;
    }
    return ammo;
}
