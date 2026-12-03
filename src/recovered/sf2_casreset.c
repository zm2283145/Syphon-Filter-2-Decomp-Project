#include "sf/recovered.h"

void CASReset(int id)
{
    extern void BFClear(int *, int, int);
    SfAddress gobj = gGobjArray[id];
    char *cas = *(char **)(gobj + 0x10);
    int *track = *(int **)(cas + 0x10);
    int i;
    track[2] = -1;
    *(short *)((char *)track + 0x6c) = 0;
    for (i = 0; i < 3; i++) {
        track[i + 3] = 255;
        track[i + 6] = 0;
    }
    cas[12] = 1;
    cas[13] = 2;
    BFClear(*(int **)(gobj + 0x10), 0, 43);
    *(int *)(*(char **)(gobj + 0x10) + 8) = 0;
}
