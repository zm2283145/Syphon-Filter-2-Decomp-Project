#include "sf/recovered.h"

void SpriteGetMulti(int first, int count, uint8_t *sprites)
{
    extern void SpriteGet(int id, uint8_t *sprite);
    int x = *(short *)(sprites + 4);
    int y = *(short *)(sprites + 6);
    int i;
    for (i = 0; i < count;) {
        SpriteGet(first + i, sprites);
        i++;
        *(short *)(sprites + 4) = x;
        *(short *)(sprites + 6) = y;
        x += *(unsigned short *)(sprites + 8);
        sprites += 44;
    }
}
