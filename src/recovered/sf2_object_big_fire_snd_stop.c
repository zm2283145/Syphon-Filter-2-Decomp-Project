#include "sf/recovered.h"

void ObjectBigFireSndStop(void)
{
    extern unsigned char gUsingSndBigFire;
    extern void SysStopSong(int, int);
    if (gUsingSndBigFire) {
        gUsingSndBigFire = 0;
        SysStopSong(0, 41);
    }
}
