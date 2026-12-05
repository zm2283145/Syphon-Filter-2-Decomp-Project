#include "sf/recovered.h"

/* EFFECTSObjInit: January SYPHON.MAP name. Retail keeps the map order DOORObjInit (0x14C bytes), EFFECTSObjInit (188 bytes),
 * EFFECTS2ObjInit. Sets mode byte 0x10, runs the init callee, sets flag bit 3 of the attached record, then for action 0x4E
 * copies the object gameObjectsInfo count (+0x4A, default 1) into byte +1, or for 0x4F runs PathSetupEX. */
void EFFECTSObjInit(uint8_t *object, int32_t action)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void PathSetupEX(uint8_t *object, int32_t one);
    int16_t value;
    int8_t count;

    object[0x26] = 0x10;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[8] |= 8;
    if (action == 0x4E) {
        value = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x4A);
        count = 1;
        if (value)
            count = value;
        object[1] = count;
    } else if (action == 0x4F) {
        PathSetupEX(object, 1);
    }
}

/* MovieWaitTillFinishDrawFrame: January SYPHON.MAP name (128 bytes, directly before MoviePause in the map and in retail).
 * Returns 28 when no movie is open; otherwise spins a bounded busy-wait for the end-of-frame flag and then forces it set. */
int32_t MovieWaitTillFinishDrawFrame(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t movieFlag1A;
    uint32_t count = 0;
    uint32_t limit;
    int32_t done;

    if (movieOpenFlag == 0)
        return 28;
    if (movieFlag1A == 0) {
        limit = 1000000;
        done = 0;
        while (!done) {
            if (count++ > limit)
                break;
        }
        if (movieFlag1A == 0)
            movieFlag1A = 1;
    }
    return 0;
}
