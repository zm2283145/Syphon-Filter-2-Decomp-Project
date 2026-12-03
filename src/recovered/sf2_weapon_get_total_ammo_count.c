#include "sf/recovered.h"

int WeaponGetTotalAmmoCount(int a, int b)
{
    extern void WeaponGetRounds(int, int, int *, int *);
    int clip, reserve;
    WeaponGetRounds(a, b, &clip, &reserve);
    return clip + reserve;
}
