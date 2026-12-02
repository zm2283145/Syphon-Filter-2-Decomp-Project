#include "sf/recovered.h"

extern uint8_t sf_shooting_excite_byte;
extern uint8_t sf_shooting_excite_clear_entry[];

void SysSoundSetShootingExciteLevel(void)
{
    sf_shooting_excite_byte = 1;
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf_shooting_excite_clear_entry, 10, 0);
}
