#include "sf/recovered.h"

int WeaponGetPlayerFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 2 ? 1 : weapon].word[6] >> 26) & 0x1f;
}
