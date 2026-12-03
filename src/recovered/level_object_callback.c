#include "sf/recovered.h"

extern uint32_t sf_use_object_interaction_callback_word;

uint32_t UseSetLevSpecObjCallback(uint32_t callback_word)
{
    uint32_t previous = sf_use_object_interaction_callback_word;
    sf_use_object_interaction_callback_word = callback_word;
    return previous;
}
