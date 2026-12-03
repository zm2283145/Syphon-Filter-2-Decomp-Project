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

void snd_StartPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gReverbVoices;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    extern uint32_t gAwaitingReverbChange;
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    void SpuSetKey(int32_t on, uint32_t voices);
    void SpuSetReverbVoice(int32_t on, uint32_t voices);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    uint32_t voices;
    if (gAwaitingKeyOn) {
        SpuSetReverbVoice(8, gReverbVoices);
        SpuSetKey(1, gAwaitingKeyOn);
        voices = gAwaitingKeyOn;
        gAwaitingKeyOn = 0;
        gKeyedOffVoices &= ~voices;
        gKeyedOnVoices |= voices;
        if (gAwaitingReverbChange) {
            SpuSetReverbModeDepth(gReverbDepthL, gReverbDepthR);
            gAwaitingReverbChange = 0;
        }
    }
}

void snd_KeyOffVoice(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    /* gChannelStatus through a per-function view type */
    extern SfChannelStatus72 key_off_channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gAwaitingKeyOff;
    uint32_t mask;
    if (key_off_channels[voice].status_00 == 1) {
        if (key_off_channels[voice].owner_proc_44)
            ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)key_off_channels[voice].owner_proc_44)(voice, key_off_channels[voice].owner_40, 3);
    }
    mask = 1 << voice;
    if (gAwaitingKeyOn & mask)
        gAwaitingKeyOn &= ~mask;
    gAwaitingKeyOff |= mask;
}

void snd_PauseAllMIDIVoices(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x0c];
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x24];
    } SfChannelStatus72;
    extern SfChannelStatus72 pause_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (pause_channels[voice].status_00 == 1 && pause_channels[voice].half_10 < 16) {
            SpuSetVoiceVolume(voice, 0, 0);
            pause_channels[voice].flags_20 |= 2;
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_PauseAllSFX(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x0c];
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x24];
    } SfChannelStatus72;
    extern SfChannelStatus72 sfx_pause_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_PauseAllSoundEvents();
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (sfx_pause_channels[voice].status_00 == 1 && sfx_pause_channels[voice].half_10 >= 16) {
            SpuSetVoiceVolume(voice, 0, 0);
            sfx_pause_channels[voice].flags_20 |= 2;
        }
    }
    snd_UnlockVoiceAllocator();
}
