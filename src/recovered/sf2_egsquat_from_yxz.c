#include "sf/recovered.h"

/* EGSQuatFromYXZ: SYPHON.MAP name (ported from the SF3 main-a match) (544 bytes in both games). Builds a quaternion (12-bit fixed
 * point, q[0..3]) from Y/X/Z Euler angles (ang[0..2], 4096 = full turn) using the half-angle sines and cosines. */
void EGSQuatFromYXZ(int32_t *ang, int32_t *q)
{
    int32_t h0, h1, h2;
    int32_t c0, c1, c2;
    int32_t s0, s1, s2;
    int32_t t1, t2, t3, t4;

    h0 = ang[0] / 2;
    h1 = ang[1] / 2;
    h2 = ang[2] / 2;
    c0 = rcos(h0);
    c1 = rcos(h1);
    c2 = rcos(h2);
    s0 = rsin(h0);
    s1 = rsin(h1);
    s2 = rsin(h2);
    t1 = c1 * c2;
    t2 = s1 * s2;
    t3 = s1 * c2;
    t4 = c1 * s2;
    t1 /= 4096;
    t2 /= 4096;
    t3 /= 4096;
    t4 /= 4096;
    q[0] = c0 * t1 + s0 * t2;
    q[1] = s0 * t1 + c0 * t2;
    q[2] = c0 * t3 - s0 * t4;
    q[3] = c0 * t4 - s0 * t3;
    q[0] /= 4096;
    q[1] /= 4096;
    q[2] /= 4096;
    q[3] /= 4096;
}