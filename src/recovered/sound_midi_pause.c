#include "sf/recovered.h"

extern uint32_t gPauseMIDIPlayback;

void snd_PauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 1;
}

void snd_UnpauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 0;
}
