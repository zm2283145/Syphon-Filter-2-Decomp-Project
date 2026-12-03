#include "sf/recovered.h"

void SpriteInitTemporary(void)
{
    extern struct { char pad[0x28]; int used; } mSpareSprite[];
    extern int mSpareUsed[];
    int i;
    for (i = 0; i < 42; i++) {
        mSpareSprite[i].used = 0;
        mSpareUsed[i] = -1;
    }
}
