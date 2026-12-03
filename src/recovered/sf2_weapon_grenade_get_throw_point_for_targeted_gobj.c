#include "sf/recovered.h"

void WeaponGrenadeGetThrowPointForTargetedGobj(char *gobj, int *point)
{
    short *movement = *(short **)(gobj + 12);
    if (movement) {
        point[0] = movement[0x84];
        point[1] = movement[0x85];
        point[2] = movement[0x86];
    } else {
        int *frame = *(int **)(*(char **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}
