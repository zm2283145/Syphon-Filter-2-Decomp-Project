#include "sf/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: RotTrans of the gobj position with Y negated, returns the transformed Z. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetViewZ(uint8_t *unused, uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;

    typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
    extern int32_t RotTrans(SfSVector *v0, SfVector *v1, int32_t *flag);
    SfVector pos;
    SfVector out;
    SfSVector sv;
    int32_t flag;
    pos = *(SfVector *)*(uint8_t **)(gobj + 0x0c);
    pos.vy = -pos.vy;
    sv.vx = pos.vx;
    sv.vy = pos.vy;
    sv.vz = *(int16_t *)&pos.vz;
    RotTrans(&sv, &out, &flag);
    return out.vz;
}