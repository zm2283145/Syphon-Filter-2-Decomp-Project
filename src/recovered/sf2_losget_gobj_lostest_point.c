#include "sf/recovered.h"

void LOSGetGobjLOSTestPoint(uint8_t *gobj, int *point)
{
    int *frame;
    if ((unsigned char)(gobj[38] - 1) < 2 && (*(int *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 16) + 40) & 0x400000)
        && !((*(uint8_t **)(gobj + 8))[8] & 0x10) && *(int *)(gobj + 12)) {
        frame = **(int ***)(*(uint8_t **)(gobj + 8) + 24);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1] - 8;
    } else {
        frame = *(int **)(*(uint8_t **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}
