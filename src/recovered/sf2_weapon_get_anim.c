#include "sf/recovered.h"

int WeaponGetAnim(int id)
{
    extern int mWeaponAnimPool[];
    extern int mWeaponUsed[];
    int i;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == id)
            return mWeaponAnimPool[i];
    }
    return 0;
}
