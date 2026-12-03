#include "sf/recovered.h"

void WeaponSetPreviousNextIDs(int id, int prev, int next)
{
    extern char mWeaponPrev[];
    extern char mWeaponNext[];
    mWeaponPrev[id] = prev;
    mWeaponNext[id] = next;
}
