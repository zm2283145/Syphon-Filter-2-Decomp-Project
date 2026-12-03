#include "sf/recovered.h"

void ObjectMedFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mMedFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mMedFireSndData, 0, 37, object);
}
