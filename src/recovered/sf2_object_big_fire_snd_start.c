#include "sf/recovered.h"

void ObjectBigFireSndStart(void)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern char mMedFireSndData[];
    extern void iObjectSoundBlockLoopStopAll(char *);
    extern void SysPlaySong(int, int, int, int);
    if (!gUsingSndBigFire) {
        iObjectSoundBlockLoopStopAll(mSmallFireSndData);
        iObjectSoundBlockLoopStopAll(mMedFireSndData);
        gUsingSndBigFire = 1;
        SysPlaySong(0, 41, 0, 0);
    }
}
