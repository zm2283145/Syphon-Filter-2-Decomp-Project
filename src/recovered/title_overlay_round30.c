#include "sf/recovered.h"

void iTitleRestart(void)
{
    extern uint8_t mUsesMemCard[];
    extern int32_t mTitleMode;
    extern uint32_t mCardSuccessCallback;
    extern uint32_t mCardFailedCallback;
    extern void iOperationFlush(void);
    extern void iTitlePopMode(void);
    int32_t bit;
    uint32_t address;
    uint32_t alignment;
    uint32_t mask;
    uint32_t align_mask;
    uint32_t word;
    uint32_t bit_index;
    int32_t word_index;

    iOperationFlush();
    align_mask = ~3u;
    mask = 1;
    while (1) {
        address = (uint32_t)mUsesMemCard;
        bit = mTitleMode;
        alignment = address & 3;
        if (alignment != 0) {
            bit += alignment * 8;
            address &= align_mask;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        word = ((uint32_t *)address)[word_index];
        if (!(word & (mask << bit_index)))
            break;
        iTitlePopMode();
    }
    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
}
