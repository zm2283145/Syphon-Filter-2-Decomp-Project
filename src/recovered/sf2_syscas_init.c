#include "sf/recovered.h"

void SYSCasInit(void)
{
    extern int mCASRtBuf[];
    extern int mCASGobjList;
    extern short mCASDelayGobjID;
    extern int mCASDelayTime;
    extern int mCASDelayStartTime;
    mCASRtBuf[1] = 0;
    mCASGobjList = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
}
