#include "sf/recovered.h"

void snd_InitVoiceAllocator(void)
{
    extern uint8_t gChannelStatus[];
    extern uint32_t gNeedsAllocator, gVoiceAllocationBlocked, gTickAttentionNeeded;
    extern uint32_t gAwaitingKeyOn, gAwaitingKeyOff;
    extern uint32_t gKeyedOnVoices, gKeyedOffVoices, gReverbVoices;
    int32_t voice;
    gNeedsAllocator = 0;
    gVoiceAllocationBlocked = 0;
    gTickAttentionNeeded = 0;
    for (voice = 23; voice >= 0; --voice)
        *(uint32_t *)(gChannelStatus + voice * 72) = 0;
    gAwaitingKeyOn = 0;
    gAwaitingKeyOff = 0;
    gKeyedOnVoices = 0;
    gKeyedOffVoices = 0;
    gReverbVoices = 0;
}
