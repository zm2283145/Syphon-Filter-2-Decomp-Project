#include "sf/recovered.h"

int EGSTextureLoad(uint8_t *texture)
{
    struct rect { short x, y, w, h; };
    struct texinfo { unsigned int flags; struct rect image; uint32_t *pixels; struct rect clut; uint32_t *palette; };
    extern void LoadImage(struct rect *, uint32_t *);
    struct rect image;
    struct rect clut;
    struct texinfo *info;
    DrawSync(0);
    info = (struct texinfo *)(texture + 12);
    if (!info)
        return 19;
    image.x = info->image.x;
    image.y = info->image.y;
    image.w = info->image.w;
    image.h = info->image.h;
    LoadImage(&image, info->pixels);
    if ((info->flags >> 3) & 1) {
        clut.x = info->clut.x;
        clut.y = info->clut.y;
        clut.w = info->clut.w;
        clut.h = info->clut.h;
        LoadImage(&clut, info->palette);
    }
    texture[9] = 1;
    return 0;
}
