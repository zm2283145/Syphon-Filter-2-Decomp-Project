#include "sf/recovered.h"

void ObjectSmallFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mSmallFireSndData, 2, 29, object);
}
