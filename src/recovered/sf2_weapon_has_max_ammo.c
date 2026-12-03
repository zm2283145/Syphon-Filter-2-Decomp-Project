#include "sf/recovered.h"

int WeaponHasMaxAmmo(char *owner, int weapon)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    extern struct { char pad[12]; unsigned char max; char pad2[2]; unsigned char clips; char pad3[20]; } gWeaponInfo[];
    struct slot *ammo = (struct slot *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    int max = gWeaponInfo[weapon].max;
    if (max != 0) {
        int clips = gWeaponInfo[weapon].clips & 7;
        if (clips)
            return !(ammo->clip + ammo->reserve < max * (clips + 1));
        return !(ammo->clip < max);
    }
    return 0;
}
