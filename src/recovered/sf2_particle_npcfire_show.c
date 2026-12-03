#include "sf/recovered.h"

void ParticleNPCFireShow(unsigned short id, int a, int b)
{
    extern short gTaserGobjID;
    extern uint8_t *ParticleFireShow(short, int, int, int);
    extern int rand(void);
    uint8_t *p;
    uint8_t *gobj;
    int mode = 2;
    if ((id & 0xfff) == gTaserGobjID)
        mode = 0;
    else
        b <<= 2;
    p = ParticleFireShow(id | 0x4000, a, b, mode);
    if (p) {
        gobj = (uint8_t *)gGobjArray[id & 0xfff];
        *(int *)(p + 4) = mode == 0 ? 0x800000ff : 0x8000ff00;
        p[47] = rand() & 15;
        if (*(uint8_t **)(gobj + 8))
            p[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) - 30;
        *(short *)(p + 30) = *(short *)(gobj + 2);
    }
}
