#include "sf/recovered.h"

uint8_t *SniperGetTargetHighVelocity(uint8_t *sniper, int id)
{
    extern uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *hit);
    int32_t hit;
    uint8_t *target = SniperGetTarget(sniper, &hit);

    if (hit >= 0 && hit != id) {
        uint8_t *obj = *(uint8_t **)(sniper + 32);
        int i;
        for (i = 0; i < 4; i++) {
            int16_t v = ((int16_t *)(obj + 528))[i];
            if (v < 0) break;
            if (v == id) {
                target = obj + 540 + i * 16;
                break;
            }
        }
    }
    return target;
}
