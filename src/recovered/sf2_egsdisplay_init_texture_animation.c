#include "sf/recovered.h"

void *EGSDisplayInitTextureAnimation(void *textures, void *target, int type, int32_t user, int frame)
{
    typedef struct EGSTextureAnimation {
        struct EGSTextureAnimation *node;
        uint8_t type;
        uint8_t speed;
        uint8_t count;
        uint8_t pad;
        short frame;
        short pad2;
        int32_t timer;
        void *textures;
        void *target;
        int32_t user;
    } EGSTextureAnimation;
    extern EGSTextureAnimation *gTextureAnimationList;
    extern void *EGSMemMalloc_l(int size) __asm__("EGSMemMalloc");
    extern EGSTextureAnimation *EGSListAdd_l(EGSTextureAnimation **list, EGSTextureAnimation *node) __asm__("EGSListAdd");
    EGSTextureAnimation *anim = EGSMemMalloc_l(sizeof(EGSTextureAnimation));

    anim->speed = 16;
    anim->textures = textures;
    anim->target = target;
    anim->type = type;
    anim->count = 64;
    if (frame >= 0) {
        anim->frame = frame;
    } else {
        anim->frame = 0;
    }
    anim->user = user;
    anim->timer = 0;
    anim->node = EGSListAdd_l(&gTextureAnimationList, anim);
    return anim;
}
