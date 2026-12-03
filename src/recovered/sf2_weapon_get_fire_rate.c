#include "sf/recovered.h"

int WeaponGetFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 1 ? 2 : weapon].word[6] >> 26) & 0x1f;
}
