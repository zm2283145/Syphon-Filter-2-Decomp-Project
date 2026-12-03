#include "sf/recovered.h"

void EGSDisplayRunTextureAnimations(void)
{
    struct rect { short x, y, w, h; };
    struct texanim { int a; unsigned char count; unsigned char width; unsigned char height; char pad; short frame; short pad2; int last; short *dest; short *frames; unsigned char *delays; };
    extern uint8_t *gTextureAnimationList;
    extern int dTicks;
    extern void MoveImage(struct rect *, int, int);
    uint8_t *node;
    struct texanim *anim;
    struct rect r;
    int frame;
    short *pos;
    for (node = gTextureAnimationList; node; node = *(uint8_t **)(node + 8)) {
        anim = *(struct texanim **)node;
        frame = anim->frame;
        r.w = anim->width >> 1;
        r.h = anim->height;
        if (!anim->delays)
            return;
        if (dTicks < anim->last + anim->delays[frame])
            return;
        anim->last = dTicks;
        pos = &anim->frames[frame * 2];
        r.x = pos[0];
        r.y = pos[1];
        MoveImage(&r, anim->dest[0], anim->dest[1]);
        if (++anim->frame == anim->count)
            anim->frame = 0;
    }
}
