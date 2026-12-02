#include "sf/recovered.h"

/* Provisional name: gate a pending menu state on the current active flag. */
void MenuSetPendingStateIfActive(void)
{
    extern uint32_t menuActive;
    extern uint32_t menuPendingState;
    if (menuActive)
        menuPendingState = 10;
}
