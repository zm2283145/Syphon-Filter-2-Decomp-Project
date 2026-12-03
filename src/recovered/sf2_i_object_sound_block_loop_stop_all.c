#include "sf/recovered.h"

void iObjectSoundBlockLoopStopAll(int *block)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count = block[1];
    int i;
    for (i = 0; i < count; i++) {
        unsigned char *gobj = (unsigned char *)gGobjArray[block[i + 2]];
        if (gobj[1] & 0x7f) {
            ObjectSndGenStop(block[14], gobj);
            block[i + 2] = -1;
        }
    }
    block[1] = 0;
}
