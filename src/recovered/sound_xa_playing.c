#include "sf/recovered.h"

int32_t SysSoundIsXAPlaying(void)
{
    return (uint8_t)snd_PlayingXA();
}
