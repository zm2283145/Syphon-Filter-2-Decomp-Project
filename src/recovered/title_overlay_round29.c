#include "sf/recovered.h"

void iModifyMpController(int32_t player, int32_t choice)
{
    extern int32_t mCurItem[2];
    extern void iProgramMpController(int32_t player, int32_t mask);

    if (mCurItem[player] == 8) {
        if (choice == 1) {
            choice = 0x2000;
        } else {
            choice = 0x8000;
        }
        iProgramMpController(player, choice);
    }
}
