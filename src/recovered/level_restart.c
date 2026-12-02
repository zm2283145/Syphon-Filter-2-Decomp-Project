#include "sf/recovered.h"

void sf_level_restart_first_call_view(void);
void sf_level_restart_second_call_view(void);
void sf_level_restart_fourth_call_view(uint32_t value);

void LevelDoRestart(void)
{
    sf_level_restart_first_call_view();
    sf_level_restart_second_call_view();
    InterfaceForceOff(0, 0);
    sf_level_restart_fourth_call_view(0);
    SysHalt(3);
}
