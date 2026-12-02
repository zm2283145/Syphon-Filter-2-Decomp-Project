#include "sf/recovered.h"

void iLeaveMp(void)
{
    extern void iLeaveMpMain(int);
    extern void iLeaveMpPlayer(int);
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    extern uint8_t *mData;

    iLeaveMpMain(0);
    iLeaveMpPlayer(0);
    iLeaveMpPlayer(1);
    FlushAllStreamRequests();
    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x19CBC) = 0xFEB;
    EGSFileClose((SfAddress *)(mData + 0x1ACC0));
}
