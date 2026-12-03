#include "sf/recovered.h"

/* ObjectSoundBlockStart: SYPHON.MAP name. Stores the block's two song parameters, advances its cyclic index and starts
 * the indexed song for the owning object's type/subtype. */
void ObjectSoundBlockStart(int *block, int a, int b, short *object)
{
    extern void ObjectPlaySong(int, int, int, int, int, short *, int);
    uint8_t *info;
    block[14] = a;
    block[15] = b;
    if (block[1] < block[0] - 1)
        block[1]++;
    else
        block[1] = 0;
    info = (uint8_t *)(object[1] * 76 + (int)gameObjectsInfo);
    ObjectPlaySong(info[0x2a], *(short *)(info + 0x4a), 1, a, b + block[1], object, 0);
}
