#include "sf/recovered.h"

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
