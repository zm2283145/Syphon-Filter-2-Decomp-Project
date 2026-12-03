#include "sf/recovered.h"

void BillboardAnimate(uint8_t *billboard)
{
    struct banim { unsigned char count; unsigned char delay; short frame; int last; short *uv; };
    extern int dTicks;
    struct banim *anim = *(struct banim **)(billboard + 24);
    uint8_t *poly;
    short *uv;
    int u;
    int v;
    if (!anim->delay)
        return;
    if (dTicks < anim->last + anim->delay)
        return;
    anim->last = dTicks;
    poly = *(uint8_t **)(*(uint8_t **)(billboard + 16) + 32);
    uv = &anim->uv[anim->frame++ * 2];
    u = uv[0] << 1;
    v = uv[1];
    *(int *)(poly + 40) = ((v + 31) << 8) + u + 31;
    *(int *)(poly + 68) = (v << 8) + u;
    *(int *)(poly + 32) = (*(short *)(poly + 34) << 16) + ((v + 31) << 8) + u;
    *(int *)(poly + 36) = (*(short *)(poly + 38) << 16) + (v << 8) + u;
    *(int *)(poly + 60) = (*(short *)(poly + 62) << 16) + (v << 8) + u + 31;
    *(int *)(poly + 64) = (*(short *)(poly + 66) << 16) + ((v + 31) << 8) + u + 31;
    if (anim->frame == anim->count)
        anim->frame = 0;
}
