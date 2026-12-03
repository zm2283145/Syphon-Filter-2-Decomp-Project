#include "sf/recovered.h"

void CollisionGobjSetPushDetector(uint8_t *gobj, int32_t which)
{
    uint8_t *info;
    uint8_t *det;
    int32_t best;
    int32_t n;
    if (gobj == 0) return;
    gobj = *(uint8_t **)(gobj + 0xC);
    if (gobj == 0) return;
    info = *(uint8_t **)(gobj + 0x160);
    if (info == 0) return;
    if (which < 0) {
        best = 0x7FFFFFFF;
        for (det = *(uint8_t **)(info + 0x134); det != 0; det = *(uint8_t **)(det + 0x16C)) {
            int32_t d = *(int32_t *)(det + 0x34) - *(int16_t *)(det + 0x14);
            if (d < best) {
                best = d;
                *(uint8_t **)(info + 0x124) = det;
            }
        }
    } else if (which == 0) {
        *(uint8_t **)(info + 0x124) = 0;
    } else {
        n = 1;
        det = *(uint8_t **)(info + 0x134);
        if (which != 1) {
        loop:
            if (det != 0) {
                n++;
                det = *(uint8_t **)(det + 0x16C);
                if (n != which) goto loop;
            }
        }
        *(uint8_t **)(info + 0x124) = det;
    }
}
