#include "sf/recovered.h"

extern uint8_t sf_damage_zero_byte;
extern uint8_t sf_damage_sixteen_byte;

void DamageInit(void)
{
    sf_damage_damaged_callback_word = 0;
    sf_damage_destroyed_callback_word = 0;
    sf_damage_zero_byte = 0;
    sf_damage_sixteen_byte = 16;
}
