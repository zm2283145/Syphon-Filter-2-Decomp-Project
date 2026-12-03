#include "sf/recovered.h"

int NPCProcessLos(int self, int target, int stopOnOther)
{
    typedef struct {
        uint8_t pad0[8];
        int32_t type;
        uint8_t pad1[60];
        uint8_t *object;
    } LOSHit;
    extern uint32_t losSortedCount;
    extern LOSHit *losHitsSorted[];
    uint32_t i;
    int result = 0;

    for (i = 0; i < losSortedCount; i++) {
        LOSHit *hit = losHitsSorted[i];
        int id = (hit != 0 && (uint32_t)(hit->type - 1) < 2) ? (*(uint16_t *)(hit->object + 20) & 0x3FF) : -1;

        if (id == target) {
            result = 1;
            break;
        }
        if (hit->type != 2 && id != self) {
            if (stopOnOther) {
                break;
            }
            if (id < 0) {
                return result;
            }
        }
    }
    return result;
}
