#include "sf/recovered.h"

uint8_t *SpriteGetTemporary(int count)
{
    struct sprite44 { int w[11]; };
    extern struct sprite44 mSpareSprite[];
    extern int mSpareUsed[];
    uint8_t *sprite;
    int i, j;
    for (i = 0; i + count < 42; i += mSpareUsed[i]) {
        if (mSpareUsed[i] <= 0) {
            for (j = i; mSpareUsed[j] < 0 && j < i + count; ++j)
                ;
            if (j == i + count)
                break;
            i = j;
        }
    }
    if (i + count > 42)
        return 0;
    mSpareUsed[i] = count;
    for (j = i + 1; j < i + count; ++j)
        mSpareUsed[j] = 0;
    sprite = (uint8_t *)&mSpareSprite[i];
    SpriteInit(sprite, count);
    return sprite;
}
