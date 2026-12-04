#include "sf/recovered.h"

/* seekToXYZTarget: SYPHON.MAP name (ported from the SF3 main-a match). Spring-seeks a 3-D value (+0) toward its target (+48): velocity
 * +16, acceleration +32 (vectors of 4 words), max velocity / max acceleration / spring at +96/+100/+104. The offset is
 * normalised, the motion is projected onto that direction and run through seekToTarget, and the resulting velocity
 * is applied. Field names are guesses. */
void seekToXYZTarget(void *seek_)
{
    typedef struct { int32_t vx, vy, vz, pad; } SeekVec;
    typedef struct { SeekVec pos; SeekVec vel; SeekVec acc; SeekVec tgt; int32_t pad[8]; int32_t maxVel, maxAcc, spring; } SeekXYZ;
    SeekXYZ *seek = seek_;
    extern void seekToTarget(int32_t *seek);
    SeekVec d;
    SeekVec n;
    SeekVec out;
    int32_t rec[10];
    int32_t x;
    int32_t y;
    int32_t z;

    if (seek->pos.vx == seek->tgt.vx && seek->vel.vx == 0 && seek->acc.vx == 0 && seek->pos.vy == seek->tgt.vy && seek->vel.vy == 0 && seek->acc.vy == 0 && seek->pos.vz == seek->tgt.vz && seek->vel.vz == 0 && seek->acc.vz == 0)
        return;
    d.vx = seek->tgt.vx - seek->pos.vx;
    d.vy = seek->tgt.vy - seek->pos.vy;
    d.vz = seek->tgt.vz - seek->pos.vz;
    if (d.vx != 0 || d.vy != 0 || d.vz != 0) {
        GTEMath_VectorNormal((const uint32_t *)&d, (uint32_t *)&n);
        rec[0] = 0;
        rec[3] = EGSMathFIXMul(d.vx, n.vx) + EGSMathFIXMul(d.vy, n.vy) + EGSMathFIXMul(d.vz, n.vz);
        rec[1] = EGSMathFIXMul(seek->vel.vx, n.vx) + EGSMathFIXMul(seek->vel.vy, n.vy) + EGSMathFIXMul(seek->vel.vz, n.vz);
        rec[2] = EGSMathFIXMul(seek->acc.vx, n.vx) + EGSMathFIXMul(seek->acc.vy, n.vy) + EGSMathFIXMul(seek->acc.vz, n.vz);
        rec[6] = seek->maxVel;
        rec[7] = seek->maxAcc;
        rec[8] = seek->spring;
        seekToTarget(rec);
        out.vx = EGSMathFIXMul(n.vx, rec[1]);
        out.vy = EGSMathFIXMul(n.vy, rec[1]);
        out.vz = EGSMathFIXMul(n.vz, rec[1]);
    } else {
        out.vx = 0;
        out.vy = 0;
        out.vz = 0;
    }
    seek->acc.vx = out.vx - seek->vel.vx;
    seek->acc.vy = out.vy - seek->vel.vy;
    seek->acc.vz = out.vz - seek->vel.vz;
    seek->vel = out;
    x = out.vx;
    if (x >= 0)
        x += 4095;
    else
        x -= 4095;
    out.vx = x / 4096;
    y = out.vy;
    if (y >= 0)
        y += 4095;
    else
        y -= 4095;
    out.vy = y / 4096;
    z = out.vz;
    if (z >= 0)
        z += 4095;
    else
        z -= 4095;
    out.vz = z / 4096;
    seek->pos.vx += out.vx;
    seek->pos.vy += out.vy;
    seek->pos.vz += out.vz;
}