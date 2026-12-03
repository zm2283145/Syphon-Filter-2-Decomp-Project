#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), voice completion. Names from SYPHON.MAP. */

void snd_VoiceIsDone(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x24];
        uint32_t word_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    extern uint32_t gKeyedOffVoices;
    if (gChannelStatus[voice].word_28 != 127)
        gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 2);
    gKeyedOffVoices &= ~(1 << voice);
}

void snd_CheckStop(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t word_04;
        int32_t countdown_08;
        uint8_t opaque_0c[0x34];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOff;
    uint32_t stopped = 0;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        if (channels[voice].status_00 == 1 && channels[voice].countdown_08) {
            if (--channels[voice].countdown_08 == 0) {
                stopped |= 1 << voice;
                if (channels[voice].owner_proc_44)
                    ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)channels[voice].owner_proc_44)(voice, channels[voice].owner_40, 3);
            }
        }
    }
    gAwaitingKeyOff |= stopped;
}

void snd_KeyOffVoices(uint32_t voices)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 key_off_channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gAwaitingKeyOff;
    uint32_t mask;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        mask = 1 << voice;
        if ((voices & mask) && key_off_channels[voice].status_00 == 1) {
            if (key_off_channels[voice].owner_proc_44)
                ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)key_off_channels[voice].owner_proc_44)(voice, key_off_channels[voice].owner_40, 3);
            if (gAwaitingKeyOn & mask)
                gAwaitingKeyOn &= ~mask;
        }
    }
    gAwaitingKeyOff |= voices;
}

void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        uint8_t opaque_10[0x20];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 volume_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (volume_channels[voice].status_00 == 1 && volume_channels[voice].group_30 == group) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(volume_channels[voice].left_0c, volume_channels[voice].group_30),
                snd_AdjustVolToGroup(volume_channels[voice].right_0e, volume_channels[voice].group_30));
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_UnpauseAllSFX(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x0c];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 snd_unpauseallsfx_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if ((snd_unpauseallsfx_channels[voice].flags_20 & 2) && snd_unpauseallsfx_channels[voice].half_10 >= 16) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(snd_unpauseallsfx_channels[voice].left_0c, snd_unpauseallsfx_channels[voice].group_30),
                snd_AdjustVolToGroup(snd_unpauseallsfx_channels[voice].right_0e, snd_unpauseallsfx_channels[voice].group_30));
            snd_unpauseallsfx_channels[voice].flags_20 &= ~2;
        }
    }
    snd_UnlockVoiceAllocator();
    snd_UnpauseAllSoundEvents();
}

void snd_UnpauseAllMIDIVoices(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x0c];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 snd_unpauseallmidivoices_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if ((snd_unpauseallmidivoices_channels[voice].flags_20 & 2) && snd_unpauseallmidivoices_channels[voice].half_10 < 16) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].left_0c, snd_unpauseallmidivoices_channels[voice].group_30),
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].right_0e, snd_unpauseallmidivoices_channels[voice].group_30));
            snd_unpauseallmidivoices_channels[voice].flags_20 &= ~2;
        }
    }
    snd_UnlockVoiceAllocator();
}
