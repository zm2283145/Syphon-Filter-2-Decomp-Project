#include "sf/recovered.h"

void WeaponStartThrowGrenade(int owner)
{
    extern unsigned char *iWeaponGetGrenadeFromOwner(int);
    unsigned char *grenade = iWeaponGetGrenadeFromOwner(owner);
    if (grenade) {
        grenade[0] = 0;
        grenade[1] = 255;
    }
}
