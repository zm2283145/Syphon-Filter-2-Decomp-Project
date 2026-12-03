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

void snd_StopAndFreeVoice(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    void SpuSetKey(int32_t on, uint32_t voices);
    SpuSetKey(0, 1 << voice);
    gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 4);
}
