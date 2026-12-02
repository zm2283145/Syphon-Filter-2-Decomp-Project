#include "sf/recovered.h"

extern uint32_t sf_damage_damaged_callback_word;
extern uint32_t sf_damage_destroyed_callback_word;

uint32_t DamageSetDamagedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_damaged_callback_word;
    sf_damage_damaged_callback_word = callback_word;
    return previous;
}

uint32_t DamageSetDestroyedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_destroyed_callback_word;
    sf_damage_destroyed_callback_word = callback_word;
    return previous;
}
