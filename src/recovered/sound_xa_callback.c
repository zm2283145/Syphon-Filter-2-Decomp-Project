#include "sf/recovered.h"

extern uint32_t sf_xa_callback_word;
extern uint32_t sf_xa_callback_argument_word;
extern uint32_t sf_xa_callback_context_word;

void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context)
{
    sf_xa_callback_word = callback;
    sf_xa_callback_argument_word = argument;
    sf_xa_callback_context_word = context;
}
