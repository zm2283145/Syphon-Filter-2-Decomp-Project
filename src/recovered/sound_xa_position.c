#include "sf/recovered.h"

uint32_t snd_GetXAPos(void)
{
    extern uint32_t sf_xa_position_word;
    return sf_xa_position_word;
}
