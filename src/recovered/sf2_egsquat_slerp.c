#include "sf/recovered.h"

/* EGSQuatSlerp: SYPHON.MAP name (ported from the SF3 main-a match) (516 bytes in both games). Interpolates between the two quaternions
 * of a slerp record (q0 at +0, q1 at +16, angle +32, sin(angle) +36, flags +40, t +60; 12-bit fixed point): a true
 * slerp when flag bit 0 is set, otherwise a linear blend. Writes the result to 'out'. */
void EGSQuatSlerp(void *r_, int32_t *out)
{
    typedef struct { int32_t q0[4]; int32_t q1[4]; int32_t ang; int32_t sn; int32_t flags; int32_t pad[4]; int32_t t; } SlerpRec;
    SlerpRec *r = r_;
    int32_t *s = r->q0;
    int32_t *q1 = r->q1;
    int32_t ang = r->ang;
    int32_t sn = r->sn;
    int32_t t = r->t;
    int32_t a;
    int32_t b;

    if (r->flags & 1) {
        a = (rsin((4096 - t) * ang / 4096) << 12) / sn;
        b = (rsin(t * ang / 4096) << 12) / sn;
    } else {
        a = 4096 - t;
        b = t;
    }
    out[0] = (a * s[0] + b * q1[0]) / 4096;
    out[1] = (a * s[1] + b * q1[1]) / 4096;
    out[2] = (a * s[2] + b * q1[2]) / 4096;
    out[3] = (a * s[3] + b * q1[3]) / 4096;
}