#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), voice allocator. Names from SYPHON.MAP. */

int32_t snd_LockVoiceAllocator(int32_t needs)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern int32_t gNeedsAllocator;
    if (gVoiceAllocatorInUse) {
        if (needs)
            gNeedsAllocator = needs;
        return 0;
    }
    gVoiceAllocatorInUse = 1;
    return 1;
}

void snd_PauseAllSound(void)
{
    extern SfAddress g_sndproc_PauseAllMIDIStreams;
    void snd_PauseAllMIDIVoices(void);
    void snd_PauseAllSFX(void);
    if (g_sndproc_PauseAllMIDIStreams)
        ((void (*)(void))(uintptr_t)g_sndproc_PauseAllMIDIStreams)();
    snd_PauseAllMIDIVoices();
    snd_PauseAllSFX();
}

void snd_UnpauseAllSound(void)
{
    extern SfAddress g_sndproc_UnpauseAllMIDIStreams;
    void snd_UnpauseAllMIDIVoices(void);
    void snd_UnpauseAllSFX(void);
    if (g_sndproc_UnpauseAllMIDIStreams)
        ((void (*)(void))(uintptr_t)g_sndproc_UnpauseAllMIDIStreams)();
    snd_UnpauseAllMIDIVoices();
    snd_UnpauseAllSFX();
}
