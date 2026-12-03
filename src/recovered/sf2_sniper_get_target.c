#include "sf/recovered.h"

uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *out)
{
#define LOS_HIT_VALID(h) ({ int _v = 0; if ((h) != 0 && (uint32_t)((h)->type - 1) < 2) _v = 1; _v; })
    typedef struct { uint8_t pad0[8]; int32_t type; uint8_t pad1[60]; uint8_t *object; } LOSHit;
    extern int32_t gLevelGameObjCount;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gMultiPlayerFlag;
    uint8_t *data = *(uint8_t **)(sniper + 20);
    int32_t result = -1;

    if (out != 0) {
        LOSHit *hit = (LOSHit *)(data + 140);
        if (LOS_HIT_VALID(hit)) {
            int id = ({ int _id = -1; if (hit != 0 && (uint32_t)(hit->type - 1) < 2) _id = *(uint16_t *)(hit->object + 20) & 0x3FF; _id; });
            if (id >= 0 && id < gLevelGameObjCount
                && (gGobjArray_l[id][38] == 2 || gMultiPlayerFlag)
                && *(int32_t *)(*(uint8_t **)(sniper + 32) + 524) != 0) {
                result = id;
            }
        }
    }
    if (out != 0) {
        *out = result;
    }
    return data + 76;
}
