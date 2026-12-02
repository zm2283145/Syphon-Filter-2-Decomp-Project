#include "sf/recovered.h"

void iChangeMpOptions(int player, int option)
{
    extern uint8_t mpOptionIndex_8012A544;
    extern uint8_t gSplitVertical;
    extern void iChangeMpGeneric(int, int, int);
    switch (option) {
    case 0:
        iChangeMpGeneric(player, 0, (mpOptionIndex_8012A544 & 1) + 1);
        break;
    case 1:
        iChangeMpGeneric(player, 1, gSplitVertical != 0);
        break;
    case 5:
        iChangeMpGeneric(player, 5, (uint8_t)SysSoundGetStereoFlag());
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}
