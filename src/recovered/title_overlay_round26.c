#include "sf/recovered.h"

int32_t iOperationNext(void)
{
    extern uint8_t *mData;
    uint8_t *state = mData;
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;
    int32_t next;

    if (*current < operation_state->end) {
        next = *current + 1;
        if (next >= 10)
            next = 0;
        return ((int32_t *)(current + 2))[next];
    }
    return 8;
}
