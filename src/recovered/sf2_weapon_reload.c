#include "sf/recovered.h"

int WeaponReload(char *owner, int weapon)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    extern struct { char pad[12]; unsigned char max; char pad2[23]; } gWeaponInfo[];
    extern void InterfaceWeaponDisplayUpdate(int);
    char *info = *(char **)(owner + 0x20);
    struct slot *ammo = (struct slot *)(info + (weapon * 4 + 0x44));
    int need;
    int reserve = ammo->reserve;
    if (reserve != 0) {
        need = gWeaponInfo[weapon].max - ammo->clip;
        if (need > 0) {
            if (need < reserve) {
                ammo->reserve -= need;
                ammo->clip += need;
            } else {
                ammo->clip += reserve;
                ammo->reserve = 0;
            }
            InterfaceWeaponDisplayUpdate(*(int *)(info + 0xd8));
            return 1;
        }
    }
    return 0;
}
