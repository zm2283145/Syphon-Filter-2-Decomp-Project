#include "sf/recovered.h"

/* seekToTarget: SYPHON.MAP name (ported from the SF3 main-a match) (364 bytes in both games). One step of a 1-D spring seek: value +0,
 * velocity +4 (12-bit fraction), acceleration +8, target +12, max velocity +24, max acceleration +28 (negative: no
 * limit), spring +32. The wanted velocity (target - value) * spring is approached within the acceleration limit,
 * without overshooting it or reversing toward it, then clamped to the velocity limit; the value moves by the velocity
 * rounded away from zero. Field names are guesses. */
void seekToTarget(int32_t *seek)
{
    SfOffset4 t;
    int32_t want;
    int32_t lim;
    int32_t lim2;
    int32_t w;
    int32_t v;

    if (seek[0] == seek[3] && seek[1] == 0 && seek[2] == 0)
        return;
    want = (seek[3] - seek[0]) * seek[8];
    lim = seek[7];
    t.word[0] = want - seek[1];
    if (lim >= 0) {
        if (lim < (int32_t)t.word[0])
            t.word[0] = lim;
        else if ((int32_t)t.word[0] < -lim)
            t.word[0] = -lim;
    }
    t.word[1] = seek[1] + t.word[0];
    if (((int32_t)t.word[1] > 0 && want <= 0) || ((int32_t)t.word[1] < 0 && want >= 0)) {
        t.word[1] = 0;
    } else if (((int32_t)t.word[1] > 0 && (int32_t)t.word[1] >= want) || ((int32_t)t.word[1] < 0 && want >= (int32_t)t.word[1])) {
        t.word[1] = want;
    }
    lim2 = seek[6];
    w = t.word[1];
    if (lim2 >= 0) {
        if (lim2 < w)
            t.word[1] = lim2;
        else if (w < -lim2)
            t.word[1] = -lim2;
        else
            t.word[1] = w;
    } else {
        t.word[1] = w;
    }
    v = t.word[1];
    seek[2] = v - seek[1];
    seek[1] = v;
    if (v >= 0)
        v += 4095;
    else
        v -= 4095;
    seek[0] += v / 4096;
}