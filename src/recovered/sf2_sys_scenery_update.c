#include "sf/recovered.h"

void SysSceneryUpdate(uint32_t scenery)
{
    SysPostMessage(9, 5, scenery & 0xffff, scenery & 0xffff, 0, 0, 0, 0);
    EGSDisplayQueueInterrupt((SfAddress)SysSceneryUpdate, 1, scenery);
}
