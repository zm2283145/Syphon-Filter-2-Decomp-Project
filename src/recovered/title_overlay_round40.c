#include "sf/recovered.h"

void iTitleStop(void)
{
    extern void MemCardStop(void);
    extern uint8_t mCursorPoly[2][32];
    extern uint8_t *mData;
    extern void iRemoveWindows(void);

    MemCardStop();
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[0]);
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[1]);
    EGSFileClose((SfAddress *)(mData + 0x1ACC0));
    InterfaceForceOff(0, 1);
    iRemoveWindows();
    EGSDisplayPacketAreaFree();
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
}
