#include "sf/recovered.h"

void ObjectNightVisionSetState(unsigned char on)
{
    extern short gNightVisionGobjID;
    short id = gNightVisionGobjID;
    if (id != -1)
        SysPostMessage(on ? 16 : 17, 5, id, id, 0, 0, 0, 0);
}
