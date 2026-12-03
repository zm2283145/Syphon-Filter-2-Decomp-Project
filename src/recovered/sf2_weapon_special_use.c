#include "sf/recovered.h"

void WeaponSpecialUse(char *owner, int weapon)
{
    struct ammo { unsigned short clip; unsigned short reserve; };
    extern struct { char pad[12]; unsigned char unlimited; char pad2[23]; } gWeaponInfo[];
    extern void InterfaceWeaponDisplayUpdate(int);
    struct ammo *ammo = (struct ammo *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    if (!gWeaponInfo[weapon].unlimited && ammo->reserve) {
        ammo->reserve--;
        if (weapon == *(int *)(*(char **)(owner + 0x20) + 0xcc))
            InterfaceWeaponDisplayUpdate(*(int *)(*(char **)(owner + 0x20) + 0xd8));
    }
}
