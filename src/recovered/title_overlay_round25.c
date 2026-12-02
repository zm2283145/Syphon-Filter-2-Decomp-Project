#include "sf/recovered.h"

void iOperationFlush(void)
{
    typedef struct TitleGameState {
        uint8_t previous[0x9A50];
        int16_t operation_a;
        int16_t operation_b;
    } TitleGameState;
    extern uint8_t *mData;
    extern uint32_t mCardSuccessCallback;
    extern uint32_t mCardFailedCallback;

    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
    ((TitleGameState *)mData)->operation_a = -1;
    ((TitleGameState *)mData)->operation_b = -1;
}
