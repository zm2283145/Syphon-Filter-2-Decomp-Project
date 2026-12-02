#include "sf/recovered.h"

void AckVram(void)
{
    extern uint8_t vramLoaded;
    vramLoaded = 1;
}
