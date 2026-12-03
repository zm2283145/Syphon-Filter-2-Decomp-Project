#include "sf/recovered.h"

void WeaponTransferAmmo(uint8_t *gobj, int32_t from, int32_t to)
{
    typedef struct { uint16_t clip, spare; } AmmoPair;
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponRemove(uint8_t *gobj, int32_t weapon);
    uint8_t *info = *(uint8_t **)(gobj + 32);
    AmmoPair *a = (AmmoPair *)info + from;

    a += 17;
    WeaponAdd(gobj, to, a->clip + a->spare);
    if (*(int32_t *)(info + 204) == from)
        WeaponSelect(gobj, to, 0);
    WeaponRemove(gobj, from);
}
