#include "sf/recovered.h"

/* EGSQuatSlerpInfoResetStartAndEnd: SYPHON.MAP name. Loads a new start/end quaternion pair into a slerp record
 * (q0 +0, q1 +16, angle +32, sin(angle) +36, flags +40, reference quaternion +44; 12-bit fixed point). The end is
 * negated to take the short way round - by the sign of q0.q1, or, when flag bit 1 is set, when q0 and q1 lie on
 * opposite sides of the reference quaternion. Flag bit 0 (true slerp) is set when the angle is not tiny
 * (dot < 4056) and its sine is non-zero. */
void EGSQuatSlerpInfoResetStartAndEnd(void *r_, void *q0_, void *q1_)
{
    typedef struct { int32_t v[4]; } SfQuat;
    typedef struct { SfQuat qa; SfQuat qb; int32_t ang; int32_t sn; int32_t flags; SfQuat ref; int32_t t; } SfSlerpInfo;
    extern int32_t EGSMathArccos(int32_t c);
#define r ((SfSlerpInfo *)r_)
#define q0 ((SfQuat *)q0_)
#define q1 ((SfQuat *)q1_)
    int32_t dot;
    int32_t d0;
    int32_t d1;
    uint8_t neg = 0;

    r->qa = *q0;
    r->qb = *q1;
    dot = (q0->v[0] * q1->v[0] + q0->v[1] * q1->v[1] + q0->v[2] * q1->v[2] + q0->v[3] * q1->v[3]) / 4096;
    if (r->flags & 2) {
        d0 = (q0->v[0] * r->ref.v[0] + q0->v[1] * r->ref.v[1] + q0->v[2] * r->ref.v[2] + q0->v[3] * r->ref.v[3]) / 4096;
        d1 = (q1->v[0] * r->ref.v[0] + q1->v[1] * r->ref.v[1] + q1->v[2] * r->ref.v[2] + q1->v[3] * r->ref.v[3]) / 4096;
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0))
            neg = 1;
    } else if (dot < 0) {
        neg = 1;
    }
    if (neg) {
        dot = -dot;
        r->qb.v[0] = -r->qb.v[0];
        r->qb.v[1] = -r->qb.v[1];
        r->qb.v[2] = -r->qb.v[2];
        r->qb.v[3] = -r->qb.v[3];
    }
    if (dot < 4056) {
        r->ang = EGSMathArccos(dot);
        r->sn = rsin(r->ang);
        if (r->sn != 0) {
            r->flags |= 1;
            return;
        }
    }
    r->flags &= ~1;
#undef r
#undef q0
#undef q1
}