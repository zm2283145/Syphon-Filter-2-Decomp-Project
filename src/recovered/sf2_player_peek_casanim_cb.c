#include "sf/recovered.h"

void PlayerPeekCASAnimCB(short id)
{
    struct vec4 { int x, y, z, w; };
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void EGSMathINT_VectorClipToLength(struct vec4 *, int, struct vec4 *);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    struct vec4 pos;
    struct vec4 d;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        pos = **(struct vec4 **)(gobj + 12);
        d.x = *(int *)(*(uint8_t **)(gobj + 32) + 1328) - pos.x;
        d.y = *(int *)(*(uint8_t **)(gobj + 32) + 1332) - pos.y;
        d.z = *(int *)(*(uint8_t **)(gobj + 32) + 1336) - pos.z;
        EGSMathINT_VectorClipToLength(&d, 12, &d);
        pos.x += d.x;
        pos.y += d.y;
        pos.z += d.z;
        *(struct vec4 *)(*(uint8_t **)(gobj + 12) + 64) = pos;
    }
}
