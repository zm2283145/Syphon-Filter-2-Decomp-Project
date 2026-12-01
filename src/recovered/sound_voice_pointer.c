#include "sf/recovered.h"

SfAddress snd_GetVoiceStatusPtr(uint32_t voice)
{
    extern uint8_t gChannelStatus[];
    return (SfAddress)(uintptr_t)gChannelStatus + voice * 72u;
}
