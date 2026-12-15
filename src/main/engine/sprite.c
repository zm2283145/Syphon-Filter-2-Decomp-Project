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

void SpriteDestroyMulti(SfSpriteMulti *multi)
{
    multi->count = 0;
}

void SpriteSetMultiXY(SfSpriteMulti *multi,int32_t x,int32_t y)
{
    SfMultiDelta delta_x=(SfMultiDelta)x-(SfMultiDelta)SF_MULTI_ACCESS(multi)->x;
    SfMultiDelta delta_y=(SfMultiDelta)y-(SfMultiDelta)SF_MULTI_ACCESS(multi)->y;
    int32_t i;
    for (i=0;i<SF_MULTI_ACCESS(multi)->count;++i) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_ACCESS(multi)->sprites+i;
        SF_MULTI_SPRITE(sprite)->field.x=(int16_t)(SF_MULTI_SPRITE(sprite)->field.x+delta_x);
        SF_MULTI_SPRITE(sprite)->field.y=(int16_t)(SF_MULTI_SPRITE(sprite)->field.y+delta_y);
    }
    SF_MULTI_ACCESS(multi)->x=(int16_t)x;
    SF_MULTI_ACCESS(multi)->y=(int16_t)y;
}

void SpriteShowMulti(char *camera, char *multi)
{
    int i;
    for (i = 0; i < *(int *)(multi + 4); i++) {
        char *sprite = *(char **)(multi + 8) + i * 44;
        *(SfAddress *)(sprite + 0x28) = EGSListAdd((SfAddress *)(camera + 0x90), (uint32_t)sprite);
    }
}

void SpriteHideMulti(uint8_t *camera, char *multi)
{
    int i;
    for (i = 0; i < *(int *)(multi + 4); i++)
        EGSDisplayDeleteSprite(camera, *(uint8_t **)(multi + 8) + i * 44);
}

/* SpriteRecenterMulti: Recenters a multi-sprite: averages the member sprite positions and shifts every member so the group is centred on the multi-sprite origin. */
void SpriteRecenterMulti(void *arg)
{
    typedef struct { uint8_t pad[4]; int16_t x; int16_t y; uint8_t pad8[36]; } SfMultiRecord44;
    typedef struct { int16_t x; int16_t y; int32_t count; SfMultiRecord44 *sprites; } SfSpriteMulti;
    typedef struct { int32_t x; int32_t y; } SfMultiXY;
    auto inline void getXY(SfMultiRecord44 *s, int32_t *px, int32_t *py) { *px = s->x; *py = s->y; }
    SfSpriteMulti *multi = arg;
    SfMultiXY position;
    int32_t sx, sy;
    int32_t i;

    if (multi->count > 0) {
        sx = 0;
        sy = 0;
        for (i = 0; i < multi->count; i++) {
            getXY(&multi->sprites[i], &position.x, &position.y);
            sx += position.x;
            sy += position.y;
        }
        multi->x = sx / multi->count;
        multi->y = sy / multi->count;
    }
}

/* Initializes the observed 44-byte retail sprite records. */
void SpriteInit(uint8_t *sprite, int32_t count)
{
    while (count-- > 0) {
        *(uint32_t *)(sprite + 0) = 0;
        *(uint16_t *)(sprite + 6) = 400;
        *(uint16_t *)(sprite + 4) = 400;
        *(uint16_t *)(sprite + 10) = 0;
        *(uint16_t *)(sprite + 8) = 0;
        *(uint16_t *)(sprite + 12) = 0;
        sprite[15] = 0;
        sprite[14] = 0;
        *(uint16_t *)(sprite + 18) = 0;
        *(uint16_t *)(sprite + 16) = 0;
        sprite[22] = 255;
        sprite[21] = 255;
        sprite[20] = 255;
        *(uint16_t *)(sprite + 26) = 0;
        *(uint16_t *)(sprite + 24) = 0;
        *(uint16_t *)(sprite + 30) = 4096;
        *(uint16_t *)(sprite + 28) = 4096;
        *(uint32_t *)(sprite + 32) = 0;
        *(uint32_t *)(sprite + 36) = 0;
        *(uint32_t *)(sprite + 40) = 0;
        sprite += 44;
    }
}

char *SpriteGet(unsigned int id, char *sprite)
{
    struct map { int image; unsigned short a; unsigned char b, c; unsigned short w, h, d, e; };
    extern struct map gMapList[];
    struct map *entry;
    if (sprite && id < 67) {
        entry = &gMapList[id];
        *(int *)sprite = entry->image;
        *(unsigned short *)(sprite + 12) = entry->a;
        sprite[14] = entry->b;
        sprite[15] = entry->c;
        *(unsigned short *)(sprite + 8) = entry->w;
        *(unsigned short *)(sprite + 10) = entry->h;
        *(unsigned short *)(sprite + 16) = entry->d;
        *(unsigned short *)(sprite + 18) = entry->e;
        *(unsigned short *)(sprite + 24) = entry->w >> 1;
        *(unsigned short *)(sprite + 26) = entry->h >> 1;
        return sprite;
    }
    return 0;
}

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

void *BulletTextureGet(unsigned int type)
{
    extern int gBulletTypeLookup[];
    extern struct { int w[11]; } gBulletTextureList[];
    int index;
    if (type < 26)
        index = gBulletTypeLookup[type];
    else
        index = 2;
    if (index)
        return &gBulletTextureList[index];
    return 0;
}

uint8_t *SpriteFootFxTextureGet(int index)
{
    extern uint8_t sf_sprite_foot_fx_texture_table_8012ebe4[];
    return sf_sprite_foot_fx_texture_table_8012ebe4 + index * 44;
}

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
