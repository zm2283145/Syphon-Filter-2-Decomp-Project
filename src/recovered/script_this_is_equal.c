#include "sf/recovered.h"

int32_t ssTHISIsEqual(uint32_t identity)
{
    return sf_script_this_identity_word == (identity & 0xFFFFU);
}
