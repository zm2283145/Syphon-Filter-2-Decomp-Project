#include "sf/recovered.h"

int32_t MenuFunction_03FB0(void)
{
    extern uint8_t menuReference_8014B0E0[];
    extern uint8_t menuCandidates_8014B0EC;
    uint32_t record = 0;
    int32_t width = 9;
    uint8_t *candidate = &menuCandidates_8014B0EC;
    uint8_t *position;
    int32_t i;
    while (record < 2) {
        i = 0;
        position = candidate;
        while (i < 9) {
            if (menuReference_8014B0E0[i] != *position) {
                break;
            }
            i++;
            position++;
        }
        if (i == width) {
            return record;
        }
        record++;
        candidate += 9;
    }
    return record;
}
