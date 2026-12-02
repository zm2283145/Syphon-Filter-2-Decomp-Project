#include "sf/recovered.h"

extern uint32_t sf3_sound_excite_constant_word;

void SysSoundSetExciteConstant(uint32_t value)
{
    sf3_sound_excite_constant_word = value;
}
