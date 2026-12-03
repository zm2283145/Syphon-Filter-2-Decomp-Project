#include "sf/recovered.h"

int EGSTextureGetSpriteXY(unsigned short *sprite, unsigned short *xy)
{
    extern unsigned short POSITION[];
    if (!sprite)
        return 22;
    xy[0] = sprite[2] + POSITION[0];
    xy[1] = sprite[3] + POSITION[1];
    return 0;
}
