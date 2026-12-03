#include "sf/recovered.h"

int SpriteDisposeTemporary(uint8_t *sprite)
{
    struct sprite44 { int w[11]; };
    extern struct sprite44 mSpareSprite[];
    extern int mSpareUsed[];
    int index;
    int count;
    int result = 0;
    index = (struct sprite44 *)sprite - mSpareSprite;
    if ((unsigned int)index >= 42u)
        return 2;
    if (mSpareUsed[index] <= 0)
        return 3;
    count = 1;
    if (count < mSpareUsed[index]) {
        do {
            if (mSpareUsed[count + index] != 0)
                goto invalid;
            mSpareUsed[count + index] = -1;
            ++count;
        } while (count < mSpareUsed[index]);
    }
    if (mSpareUsed[count + index] == 0)
        goto released;
invalid:
    result = 3;
released:
    mSpareUsed[index] = -1;
    return result;
}
