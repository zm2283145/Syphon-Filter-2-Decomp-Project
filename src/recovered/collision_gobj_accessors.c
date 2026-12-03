#include "sf/recovered.h"

void CollisionGobjAllowSlidingFlag(uint8_t *gobj, int32_t flag)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    *(uint32_t *)(p + 4) = (*(uint32_t *)(p + 4) & ~2) | ((flag & 1) << 1);
}

void *CollisionGobjGetFaceBelow(uint8_t *gobj)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    void *r = p + 0x138;
    if (*(int32_t *)(p + 0x14C) == 0)
        r = 0;
    return r;
}

void CollisionGobjSetLowCeilingBox(uint8_t *gobj, void *box)
{
    typedef struct { int32_t v[18]; } SfBox72;
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    *(SfBox72 *)(p + 0x160) = *(SfBox72 *)box;
}

int32_t CollisionAnimFaceGetTextureClass(uint8_t *face)
{
    uint32_t bits;
    uint32_t tag, mask;
    int32_t idx, word;
    uint8_t *p;
    if ((int32_t)((((uint32_t)*(uint16_t *)(face + 0x12) << 18) >> 22) - 1) < 0 || *(int32_t *)face != 0) {
        bits = (uint32_t)(face + 0x12);
        tag = bits & 3;
        idx = 15;
        if (tag) {
            idx = tag * 8 + 15;
            bits &= ~3u;
        }
        word = idx >> 5;
        mask = 1u << (idx & 0x1f);
        if (((uint32_t *)bits)[word] & mask)
            return 0;
        p = *(uint8_t **)(face + 4);
        return *(*(int32_t *)(face + 0x14) == 4 ? p - 2 : p - 13) & 0x1F;
    }
    return 0;
}
