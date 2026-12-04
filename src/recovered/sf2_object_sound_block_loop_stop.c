#include "sf/recovered.h"

void ObjectSoundBlockLoopStop(int *block, unsigned char *sound)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count;
    int i;
    int j;

    block[1]--;
    if (block[1] < 0)
        block[1] = 0;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == ((short *)sound)[1])
            break;
    }
    j = i + 1;
    if (i < count) {
        for (; i < count; i++, j++)
            block[i + 2] = block[j + 2];
    }
    block[count + 2] = -1;
    if (sound[1] & 0x7f)
        ObjectSndGenStop(block[14], sound);
}
