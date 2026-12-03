#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), voice allocator. Names from SYPHON.MAP. */

int32_t snd_LockVoiceAllocator(int32_t needs)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern SfAddress gNeedsAllocator;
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

void snd_StopPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOff;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    void SpuSetKey(int32_t on, uint32_t voices);
    uint32_t voices;
    if (gAwaitingKeyOff) {
        SpuSetKey(0, gAwaitingKeyOff);
        voices = gAwaitingKeyOff;
        gAwaitingKeyOff = 0;
        gKeyedOnVoices &= ~voices;
        gKeyedOffVoices |= voices;
    }
}

void snd_UnlockVoiceAllocator(void)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern SfAddress gNeedsAllocator;
    extern uint32_t gTickAttentionNeeded;
    void snd_SoundTickHandler(void);
    SfAddress needs = gNeedsAllocator;
    gVoiceAllocatorInUse = 0;
    if (needs) {
        gNeedsAllocator = 0;
        ((void (*)(void))(uintptr_t)needs)();
    }
    if (gTickAttentionNeeded) {
        snd_SoundTickHandler();
        gTickAttentionNeeded = 0;
    }
}
