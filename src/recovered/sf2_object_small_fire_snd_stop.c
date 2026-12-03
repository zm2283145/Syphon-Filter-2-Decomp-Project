#include "sf/recovered.h"

void ObjectSmallFireSndStop(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern char mMedFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    extern void ObjectSoundBlockLoopStop(char *, int);
    extern void iObjectSoundBlockLoopStopAll(char *);
    extern void SysPlaySong(int, int, int, int);
    extern void SysStopSong(int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mSmallFireSndData, object);
}
