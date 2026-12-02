#include "sf/recovered.h"

extern uint8_t sf_xa_process_tick_entry[];
extern SfAddress sf_xa_tick_handler_word;

void snd_XAFunctionsNeeded(void)
{
    sf_xa_tick_handler_word = (SfAddress)(uintptr_t)sf_xa_process_tick_entry;
}
