#include "sf/recovered.h"

void SpriteCreateMulti(int16_t *multi, int count, struct spr { uint8_t d[44]; } *sprites)
{
    extern struct { int16_t x; int16_t y; } POSITION;
    extern void EGSTextureGetSpriteXY(struct spr *, int16_t *);
    int16_t xy[2];
    int i;

    multi[0] = multi[1] = 0;
    *(struct spr **)(multi + 4) = sprites;
    *(int *)(multi + 2) = count;
    if (count > 0) {
        i = count;
        while (i--) {
            EGSTextureGetSpriteXY(sprites++, xy);
            multi[0] += xy[0] - POSITION.x;
            multi[1] += xy[1] - POSITION.y;
        }
        multi[0] /= count;
        multi[1] /= count;
    }
}
