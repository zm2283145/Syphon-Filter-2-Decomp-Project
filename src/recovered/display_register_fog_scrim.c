#include "sf/recovered.h"

void EGSDisplayRegisterFogScrim(uint32_t value)
{
    sf_fog_scrim_info_word = value;
    sf_fog_scrim_registered_byte = 1;
}
