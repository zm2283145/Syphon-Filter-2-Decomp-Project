#include "sf/recovered.h"

extern uint8_t sf3_player_no_fall_flag;

void PlayerClearNoFallFlag(void)
{
    sf3_player_no_fall_flag = 0;
}
