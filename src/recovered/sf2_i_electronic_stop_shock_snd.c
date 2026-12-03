#include "sf/recovered.h"

uint32_t iElectronicStopShockSnd(uint32_t channel)
{
    extern uint32_t SysStopSong(uint32_t song, uint32_t channel);
    return SysStopSong(1u, channel);
}
