#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                                uint8_t enabled)
{
    light[1] = enabled != 0;
    light[2] = frame;
}

SfAddress GameCameraGetPrimaryGobj(const uint8_t *camera)
{
    return *(const SfAddress *)(camera + 0xdc);
}

void GameCameraRequestCut(uint8_t *camera)
{
    camera[0x129a] = 1;
}

int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block)
{
    int32_t result;
    *(SfAddress *)(state + 0x84) = block;
    __asm__ volatile ("" : : : "memory");
    result = -7;
    if (block) {
        result = 0;
    }
    return result;
}

/* R3000 variable shifts mask the count; host C needs an explicit mask. */
void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) |= 1u << channel;
}

void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) &= ~(1u << channel);
}
