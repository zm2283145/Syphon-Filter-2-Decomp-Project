#include "sf/recovered.h"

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
