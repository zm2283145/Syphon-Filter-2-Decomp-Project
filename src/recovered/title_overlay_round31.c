#include "sf/recovered.h"

uint8_t AnimateTitleMode(uint8_t phase)
{
    extern int32_t mTitleMode;
    extern uint8_t AnimateTwoPlayerScreen(uint8_t phase);
    extern uint8_t AnimateLevel(uint8_t phase);
    extern uint8_t AnimateMemCardScreen(uint8_t phase);
    extern uint8_t AnimateTallyScreen(uint8_t phase);

    if (mTitleMode == 8)
        return AnimateTwoPlayerScreen(phase);
    if (mTitleMode == 9)
        return AnimateLevel(phase);
    if (mTitleMode == 13)
        return AnimateTallyScreen(phase);
    return AnimateMemCardScreen(phase);
}
