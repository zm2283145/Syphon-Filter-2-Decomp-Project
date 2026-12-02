#include "sf/recovered.h"

extern uint32_t sf_registered_level_word;

void EGSDisplayRegisterLevel(uint32_t value)
{
    sf_registered_level_word = value;
}
