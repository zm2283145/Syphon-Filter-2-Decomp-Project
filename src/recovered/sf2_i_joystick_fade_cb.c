#include "sf/recovered.h"

void iJoystickFadeCB(void)
{
    SysStatePop();
    SysHalt(5);
}
