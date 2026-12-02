#include "sf/recovered.h"

int32_t iOperationPop(void)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    uint8_t *state = mData;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;

    if (*current == operation_state->end)
        return 8;
    ++*current;
    if (*current >= 10)
        *current = 0;
    return ((int32_t *)(current + 2))[*current];
}
