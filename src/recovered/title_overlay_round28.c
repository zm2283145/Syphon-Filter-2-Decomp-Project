#include "sf/recovered.h"

void iOperationPush(int32_t operation)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        uint16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    TitleOperationState *state = (TitleOperationState *)mData;
    int16_t *current = (int16_t *)((uint8_t *)state + 0x9A50);

    ++state->end;
    if ((int16_t)state->end >= 10)
        state->end = 0;
    ((int32_t *)(current + 2))[(int16_t)state->end] = operation;
}
