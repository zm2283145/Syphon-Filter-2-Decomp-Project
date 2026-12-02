#include "sf/recovered.h"

extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

void snd_UnlockEventProcessing(void)
{
    gLockoutEventProcessing = 0;
}

void snd_PauseAllSoundEvents(void)
{
    gSEventsPaused = 1;
}

void snd_UnpauseAllSoundEvents(void)
{
    gSEventsPaused = 0;
}
