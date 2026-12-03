#include "sf/recovered.h"

int32_t WeaponAddAmmo(uint8_t *gobj, int32_t weapon, int32_t amount)
{
    extern struct {
        uint8_t unknown_00[12];
        uint8_t clip_size;
        uint8_t unknown_0d[2];
        uint8_t clips;
        uint8_t unknown_10[20];
    } gWeaponInfo[];
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void InterfaceWeaponDisplayUpdate(int32_t display);
    uint8_t *state = *(uint8_t **)(gobj + 32);
    int32_t offset = weapon * 4 + 68;
    uint16_t *ammo = (uint16_t *)(state + offset);
    int32_t clip_size = gWeaponInfo[weapon].clip_size;

    if (clip_size) {
        int32_t clips = gWeaponInfo[weapon].clips & 7;
        if (clips) {
            int32_t reserve = ammo[0];
            int32_t loaded = ammo[1];
            int32_t max;
            if (reserve >= clip_size * (clips + 1))
                return 0;
            reserve += amount;
            max = clip_size * clips;
            if (reserve > max) {
                int32_t excess = reserve - max;
                reserve = max;
                if (excess) {
                    loaded += excess;
                    if (loaded > clip_size) {
                        amount -= loaded - clip_size;
                        loaded = clip_size;
                    }
                    ammo[1] = loaded;
                }
            }
            ammo[0] = reserve;
            if (ammo[1] == 0)
                WeaponReload(gobj, weapon);
        } else {
            int32_t loaded, max;
            ammo[1] += amount;
            loaded = ammo[1];
            max = gWeaponInfo[weapon].clip_size;
            if (loaded > max) {
                amount -= loaded - max;
                ammo[1] = max;
            }
        }
    } else {
        ammo[1] += amount;
    }
    if (weapon == *(int32_t *)(state + 204))
        InterfaceWeaponDisplayUpdate(*(int32_t *)(state + 216));
    return amount;
}

