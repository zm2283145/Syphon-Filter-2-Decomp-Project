#include "sf/recovered.h"

void WeaponSetAmmo(char *owner, int weapon, int amount)
{
    extern void WeaponAddAmmo(char *, int, int);
    struct ammo { short clip; short reserve; };
    struct ammo *ammo = (struct ammo *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    ammo->reserve = 0;
    ammo->clip = 0;
    WeaponAddAmmo(owner, weapon, amount);
}
