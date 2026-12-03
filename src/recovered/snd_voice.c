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

void snd_FinishVoiceAllocation(int32_t voice, uint8_t *info, int32_t key_on)
{
    typedef struct SfVoiceInfo52 {
        int16_t left_00;
        int16_t right_02;
        int16_t pan_04;
        uint8_t opaque_06[6];
        uint16_t note_0c;
        uint16_t fine_0e;
        uint32_t addr_10;
        uint32_t flags_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        uint8_t opaque_1c[4];
        uint32_t owner_20;
        int32_t group_24;
        uint8_t opaque_28[12];
    } SfVoiceInfo52;
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint32_t owner_08;
        SfVoiceInfo52 info_0c;
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    typedef struct SfSpuVoiceAttr {
        uint32_t voice;
        uint32_t mask;
        int16_t volume_left;
        int16_t volume_right;
        int16_t volmode_left;
        int16_t volmode_right;
        int16_t volumex_left;
        int16_t volumex_right;
        uint16_t pitch;
        uint16_t note;
        uint16_t sample_note;
        int16_t envx;
        uint32_t addr;
        uint32_t loop_addr;
        int32_t a_mode;
        int32_t s_mode;
        int32_t r_mode;
        uint16_t ar;
        uint16_t dr;
        uint16_t sr;
        uint16_t rr;
        uint16_t sl;
        uint16_t adsr1;
        uint16_t adsr2;
    } SfSpuVoiceAttr;
    extern SfChannelStatus72 finish_channels[] __asm__("gChannelStatus");
    extern uint32_t gReverbVoices;
    extern uint32_t gAwaitingKeyOn;
    uint32_t snd_GetTick(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceAttr(SfSpuVoiceAttr *attr);
    SfSpuVoiceAttr attr;
    uint32_t mask;
    finish_channels[voice].status_00 = 1;
    finish_channels[voice].tick_04 = snd_GetTick();
    finish_channels[voice].owner_08 = ((SfVoiceInfo52 *)info)->owner_20;
    finish_channels[voice].info_0c = *(SfVoiceInfo52 *)info;
    if (((SfVoiceInfo52 *)info)->pan_04 < 17) {
        mask = 1 << voice;
        attr.voice = mask;
        attr.mask = 0x600ef;
        attr.volume_left = snd_AdjustVolToGroup(finish_channels[voice].info_0c.left_00, finish_channels[voice].info_0c.group_24);
        attr.volume_right = snd_AdjustVolToGroup(finish_channels[voice].info_0c.right_02, finish_channels[voice].info_0c.group_24);
        attr.volmode_left = 0;
        attr.volmode_right = 0;
        attr.note = finish_channels[voice].info_0c.note_0c;
        attr.sample_note = finish_channels[voice].info_0c.fine_0e;
        attr.addr = finish_channels[voice].info_0c.addr_10;
        attr.adsr1 = finish_channels[voice].info_0c.adsr1_18;
        attr.adsr2 = finish_channels[voice].info_0c.adsr2_1a;
        SpuSetVoiceAttr(&attr);
        if (finish_channels[voice].info_0c.flags_14 & 1)
            gReverbVoices |= mask;
        else
            gReverbVoices &= ~mask;
        if (key_on)
            gAwaitingKeyOn |= 1 << voice;
    }
}
