#include "sf/recovered.h"

uint8_t *SpriteFootFxTextureGet(int index)
{
    extern uint8_t sf_sprite_foot_fx_texture_table_8012ebe4[];
    return sf_sprite_foot_fx_texture_table_8012ebe4 + index * 44;
}
