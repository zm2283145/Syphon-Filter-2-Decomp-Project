#include "sf/recovered.h"

void iTitleCheat(int32_t mode)
{
    extern uint8_t gDifficultyHard;
    extern volatile uint8_t gCheatAvailableFlag;
    extern uint32_t gCheatModeFlags;
    extern void EGSMenuSetItem(int32_t menu, int32_t item, int32_t a, int32_t b);
    extern void TitleScreenDone(void);
    extern void iTitlePushMode(int32_t mode);

    switch (mode) {
    case 0:
        gDifficultyHard = 1;
        EGSMenuSetItem(5, 6, 0, 0);
        break;
    case 1:
        if (gCheatAvailableFlag) {
            gCheatModeFlags |= 0x18;
            TitleScreenDone();
            iTitlePushMode(9);
        }
        break;
    default:
        break;
    }
}
