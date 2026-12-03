#include "sf/recovered.h"

void ParticleNPCFireFade(int id)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *ParticleFindGroup(short);
    extern int rand(void);
    uint8_t *g = ParticleFindGroup(id | 0x4000);
    int c;
    int green;
    c = *(int *)(g + 4) & 0xffffff;
    if (!g || c < 0 || !(c & 0x808080))
        return;
    if ((short)id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && (short)id == *(short *)(gPlayerInfo[1].gobj + 2))) {
        *(int *)(g + 4) = 0x8000001f;
        return;
    }
    green = 0;
    if ((c & 0xff00) && !(c & 0xff0000)) {
        g[50] = 2;
        green = ((rand() & 0x3f) + 20) << 8;
    }
    *(int *)(g + 4) = (green | ((rand() & 0x3f) + 30)) | 0x80000000;
}
