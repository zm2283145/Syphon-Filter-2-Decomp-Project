#include "sf/recovered.h"

void iParachuteIncreasePlayerCollisionRadiusWhileAttached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e) * 2, *(short *)(gLevData + 0x50) * 2);
    ((void (*)(int))EGSDisplaySetCollideY)((short)(gLevDataCollideY * 2));
}
