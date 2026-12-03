#include "sf/recovered.h"

void NPCPutFireOnNPCHide(int id)
{
    extern void ParticleNPCFireHide(int);
    SfAddress gobj = gGobjArray[id];
    unsigned int *info;
    int i;
    for (i = 0; i < 2; i++)
        ParticleNPCFireHide((short)(id | (i << 12)));
    info = *(unsigned int **)(gobj + 0x1c);
    if (info) {
        info[0] &= ~2;
        *(unsigned char *)(*(char **)(gobj + 8) + 10) &= ~1;
    }
}
