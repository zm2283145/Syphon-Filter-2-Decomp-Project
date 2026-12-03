#include "sf/recovered.h"

void iParachuteRevertPlayerCollisionRadiusAfterDetached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e), *(short *)(gLevData + 0x50));
    ((void (*)(int))EGSDisplaySetCollideY)(gLevDataCollideY);
}
