#include "sf/recovered.h"

int iCameraUpdateMoveInfoList(uint8_t *cam)
{
    typedef struct { int32_t v[8]; } Block32;
    extern void updateBasicMoveInfo(uint8_t *info, int32_t *value, int active);
    extern void iCameraSeekToTarget(uint8_t *move);
    extern void EGSMiscMemcpy_l(void *dst, void *src, int size) __asm__("EGSMiscMemcpy");
    uint8_t result = 1;
    int i;

    for (i = 0; i < *(int32_t *)(cam + 160); i++) {
        uint8_t *m = *(uint8_t **)(cam + 164) + i * 324;
#define val ((int32_t *)(m + 60))
        int active;
        if (m == 0 || m[0] != 1) {
            continue;
        }
        active = *(int32_t *)(m + 4) != 0;
        updateBasicMoveInfo(m + 92, (int32_t *)(m + 60), active);
        iCameraSeekToTarget(m);
        if (!active) {
            if (val[20] == 0) {
                val[0] = val[4];
            } else {
                val[20] = 0;
            }
        } else {
            if (val[20] == 0) {
                val[0] = val[4];
            } else {
                val[20] = 0;
            }
            if (val[21] == 0) {
                val[1] = val[5];
            } else {
                val[21] = 0;
            }
            if (val[22] == 0) {
                val[2] = val[6];
            } else {
                val[22] = 0;
            }
        }
        *(Block32 *)(m + 156) = *(Block32 *)(m + 188);
        EGSMiscMemcpy_l(m + 220, m + 268, 12);
    }
    return result;
}
