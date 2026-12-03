#include "sf/recovered.h"

void WeaponGetRounds(char *owner, int weapon, int *clip, int *reserve)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    struct info { char pad[0x44]; struct slot ammo[1]; };
    extern short particleTaserState;
    if (weapon == 18) {
        if (clip) {
            if (particleTaserState == 0)
                *clip = 1;
            else
                *clip = 0;
        }
        if (reserve)
            *reserve = 0;
    } else {
        if (clip)
            *clip = (*(struct info **)(owner + 0x20))->ammo[weapon].clip;
        if (reserve)
            *reserve = (*(struct info **)(owner + 0x20))->ammo[weapon].reserve;
    }
}
